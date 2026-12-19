/*
 * Native macOS M-VAVE FM-1 Hardware Simulator & Real-Time BoC Polysynth Prototype
 * Uses: Cocoa + AudioToolbox (AudioQueue/AudioUnit) + CoreMIDI
 * Zero external dependencies — compiles cleanly with Apple Clang.
 */

#import <Cocoa/Cocoa.h>
#import <AudioToolbox/AudioToolbox.h>
#import <CoreMIDI/CoreMIDI.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#include "../dsp/boc_synth.h"
#include "../ui/fm1_lcd.h"

/* Global synth & lock */
static boc_synth_t     g_synth;
static fm1_lcd_t       g_lcd;
static pthread_mutex_t g_lock = PTHREAD_MUTEX_INITIALIZER;
static AudioUnit       g_audio_unit = NULL;
static int             g_demo_jam_on = 0;
static int             g_demo_tick = 0;
static int             g_demo_last_notes[4] = {-1, -1, -1, -1};

/* Optional WAV live recorder */
static FILE           *g_rec_file = NULL;
static uint32_t        g_rec_frames = 0;

/* Track pressed keys for visual LED glow */
static int             g_key_pressed[27] = {0};

static void write_wav_header(FILE *f, uint32_t num_frames) {
    uint32_t data_bytes = num_frames * 4; /* 16-bit stereo */
    uint32_t riff_size  = 36 + data_bytes;
    uint32_t sr         = (uint32_t)BOC_SAMPLE_RATE;
    uint32_t byte_rate  = sr * 4;
    uint16_t audio_fmt  = 1, channels = 2, block_align = 4, bits = 16;

    fseek(f, 0, SEEK_SET);
    fwrite("RIFF", 1, 4, f); fwrite(&riff_size, 4, 1, f);
    fwrite("WAVEfmt ", 1, 8, f);
    uint32_t fmt_sz = 16; fwrite(&fmt_sz, 4, 1, f);
    fwrite(&audio_fmt, 2, 1, f); fwrite(&channels, 2, 1, f);
    fwrite(&sr, 4, 1, f); fwrite(&byte_rate, 4, 1, f);
    fwrite(&block_align, 2, 1, f); fwrite(&bits, 2, 1, f);
    fwrite("data", 1, 4, f); fwrite(&data_bytes, 4, 1, f);
}

/* Built-in Boards of Canada nostalgic chord progression for instant hands-free knob tweaking */
static void demo_jam_step(void) {
    if (!g_demo_jam_on) return;
    /* Classic melancholic BoC progression: Fmaj7 -> Dm9 -> Bbmaj7 -> Am7/Cadd9 */
    static const int k_chords[4][4] = {
        {53, 57, 60, 64}, /* Fmaj7 */
        {50, 53, 57, 64}, /* Dm9   */
        {46, 50, 53, 57}, /* Bbmaj7 */
        {48, 52, 55, 62}  /* Cadd9 */
    };
    int chord_idx = (g_demo_tick / 12) % 4;
    int step_in_bar = g_demo_tick % 12;

    if (step_in_bar == 0) {
        for (int i = 0; i < 4; ++i) {
            if (g_demo_last_notes[i] >= 0) {
                boc_synth_note_off(&g_synth, g_demo_last_notes[i]);
                g_demo_last_notes[i] = -1;
            }
        }
        int vmode = (int)(g_synth.params[P_VOICE_MODE] + 0.5f);
        if (vmode == BOC_VMODE_UNISON_MONO || vmode >= BOC_VMODE_CHORD_MAJ7) {
            int root = k_chords[chord_idx][0];
            boc_synth_note_on(&g_synth, root, 0.85f);
            g_demo_last_notes[0] = root;
        } else {
            for (int i = 0; i < 4; ++i) {
                int n = k_chords[chord_idx][i];
                boc_synth_note_on(&g_synth, n, 0.78f);
                g_demo_last_notes[i] = n;
            }
        }
    } else if (step_in_bar == 10) {
        for (int i = 0; i < 4; ++i) {
            if (g_demo_last_notes[i] >= 0) {
                boc_synth_note_off(&g_synth, g_demo_last_notes[i]);
                g_demo_last_notes[i] = -1;
            }
        }
    }
    g_demo_tick++;
}

/* CoreAudio Render Callback (real-time thread) */
static OSStatus audio_render_cb(void *inRefCon,
                                AudioUnitRenderActionFlags *ioActionFlags,
                                const AudioTimeStamp *inTimeStamp,
                                UInt32 inBusNumber,
                                UInt32 inNumberFrames,
                                AudioBufferList *ioData) {
    (void)inRefCon; (void)ioActionFlags; (void)inTimeStamp; (void)inBusNumber;

    float *out_l = (float *)ioData->mBuffers[0].mData;
    float *out_r = (ioData->mNumberBuffers > 1) ? (float *)ioData->mBuffers[1].mData : out_l;

    pthread_mutex_lock(&g_lock);
    boc_synth_process(&g_synth, out_l, out_r, (int)inNumberFrames);

    if (g_rec_file) {
        int16_t pcm[1024];
        UInt32 done = 0;
        while (done < inNumberFrames) {
            UInt32 chunk = inNumberFrames - done;
            if (chunk > 512) chunk = 512;
            for (UInt32 i = 0; i < chunk; ++i) {
                pcm[i * 2 + 0] = (int16_t)(boc_clampf(out_l[done + i], -1.0f, 1.0f) * 32767.0f);
                pcm[i * 2 + 1] = (int16_t)(boc_clampf(out_r[done + i], -1.0f, 1.0f) * 32767.0f);
            }
            fwrite(pcm, 4, chunk, g_rec_file);
            g_rec_frames += chunk;
            done += chunk;
        }
    }
    pthread_mutex_unlock(&g_lock);
    return noErr;
}

static void start_coreaudio(void) {
    AudioComponentDescription desc = {0};
    desc.componentType = kAudioUnitType_Output;
    desc.componentSubType = kAudioUnitSubType_DefaultOutput;
    desc.componentManufacturer = kAudioUnitManufacturer_Apple;

    AudioComponent comp = AudioComponentFindNext(NULL, &desc);
    if (!comp) return;
    AudioComponentInstanceNew(comp, &g_audio_unit);

    AudioStreamBasicDescription fmt = {0};
    fmt.mSampleRate       = BOC_SAMPLE_RATE;
    fmt.mFormatID         = kAudioFormatLinearPCM;
    fmt.mFormatFlags      = kAudioFormatFlagIsFloat | kAudioFormatFlagIsNonInterleaved;
    fmt.mBytesPerPacket   = sizeof(float);
    fmt.mFramesPerPacket  = 1;
    fmt.mBytesPerFrame    = sizeof(float);
    fmt.mChannelsPerFrame = 2;
    fmt.mBitsPerChannel   = 32;

    AudioUnitSetProperty(g_audio_unit, kAudioUnitProperty_StreamFormat,
                         kAudioUnitScope_Input, 0, &fmt, sizeof(fmt));

    AURenderCallbackStruct cb = { audio_render_cb, NULL };
    AudioUnitSetProperty(g_audio_unit, kAudioUnitProperty_SetRenderCallback,
                         kAudioUnitScope_Input, 0, &cb, sizeof(cb));

    AudioUnitInitialize(g_audio_unit);
    AudioOutputUnitStart(g_audio_unit);
}

/* CoreMIDI Input Callback */
static void midi_read_cb(const MIDIPacketList *pktlist, void *readProcRefCon, void *srcConnRefCon) {
    (void)readProcRefCon; (void)srcConnRefCon;
    const MIDIPacket *pkt = &pktlist->packet[0];
    pthread_mutex_lock(&g_lock);
    for (UInt32 i = 0; i < pktlist->numPackets; ++i) {
        if (pkt->length >= 2) {
            uint8_t status = pkt->data[0] & 0xF0;
            uint8_t d1 = pkt->data[1];
            uint8_t d2 = (pkt->length >= 3) ? pkt->data[2] : 0;
            if (status == 0x90 && d2 > 0) {
                boc_synth_note_on(&g_synth, d1, (float)d2 / 127.0f);
            } else if (status == 0x80 || (status == 0x90 && d2 == 0)) {
                boc_synth_note_off(&g_synth, d1);
            } else if (status == 0xB0) {
                boc_synth_cc(&g_synth, d1, d2);
            } else if (status == 0xE0) {
                int bend14 = ((int)d2 << 7) | (int)d1;
                boc_synth_pitch_bend(&g_synth, ((float)bend14 - 8192.0f) / 8192.0f);
            } else if (status == 0xC0) {
                boc_synth_load_preset(&g_synth, d1 % BOC_NUM_PRESETS);
            }
        }
        pkt = MIDIPacketNext(pkt);
    }
    pthread_mutex_unlock(&g_lock);
}

static void start_coremidi(void) {
    MIDIClientRef client = 0;
    MIDIPortRef   inPort = 0;
    if (MIDIClientCreate(CFSTR("BoC-FM1-Sim"), NULL, NULL, &client) != noErr) return;
    if (MIDIInputPortCreate(client, CFSTR("BoC-FM1-In"), midi_read_cb, NULL, &inPort) != noErr) return;
    ItemCount nSrc = MIDIGetNumberOfSources();
    for (ItemCount i = 0; i < nSrc; ++i) {
        MIDIEndpointRef src = MIDIGetSource(i);
        MIDIPortConnectSource(inPort, src, NULL);
    }
}

/* ===== Custom FM-1 Hardware Panel View ===== */
@interface FM1PanelView : NSView {
    uint32_t _rgba[FM1_LCD_W * FM1_LCD_H];
    int      _dragEncoder;
    NSPoint  _lastDragPt;
    int      _mouseKey;
    int      _qwertyHeld[256];
}
- (void)tickUI;
@end

@implementation FM1PanelView

- (instancetype)initWithFrame:(NSRect)frame {
    self = [super initWithFrame:frame];
    if (self) {
        _dragEncoder = -1;
        _mouseKey = -1;
        memset(_qwertyHeld, 0, sizeof(_qwertyHeld));
    }
    return self;
}

- (BOOL)acceptsFirstResponder { return YES; }

- (NSRect)lcdRect {
    return NSMakeRect(280, 290, 320, 320);
}

- (NSRect)encoderRect:(int)idx {
    /* 4 centered KNOB 1..4 encoders matching physical FM-1 hardware! */
    CGFloat x = 196 + idx * 142;
    return NSMakeRect(x, 180, 92, 74);
}

- (NSRect)pageButtonRect:(int)idx {
    /* 8 physical FM-1 section buttons (HOME, EDIT, ENV, LFO, FX, SCL, ARP, GLO) */
    CGFloat x = 68 + idx * 98;
    return NSMakeRect(x, 258, 88, 22);
}

- (NSRect)keyRect:(int)idx {
    /* 27 FM-1 keys arranged cleanly as a 2+ octave row */
    CGFloat w = 29.0;
    CGFloat x = 48 + idx * (w + 1.5);
    return NSMakeRect(x, 26, w, 128);
}

- (void)tickUI {
    pthread_mutex_lock(&g_lock);
    fm1_lcd_render(&g_lcd, &g_synth, 1.0f / 30.0f);
    fm1_lcd_to_rgba8888(&g_lcd, _rgba);
    pthread_mutex_unlock(&g_lock);
    [self setNeedsDisplay:YES];
}

- (void)drawRect:(NSRect)dirtyRect {
    (void)dirtyRect;
    /* Hardware chassis: warm matte retro dark olive/charcoal */
    [[NSColor colorWithCalibratedRed:0.13 green:0.12 blue:0.11 alpha:1.0] setFill];
    NSRectFill(self.bounds);

    /* Subtle orange/turquoise NFB racing stripe across chassis */
    [[NSColor colorWithCalibratedRed:0.88 green:0.42 blue:0.16 alpha:0.9] setFill];
    NSRectFill(NSMakeRect(0, self.bounds.size.height - 6, self.bounds.size.width, 6));
    [[NSColor colorWithCalibratedRed:0.30 green:0.65 blue:0.62 alpha:0.9] setFill];
    NSRectFill(NSMakeRect(0, self.bounds.size.height - 10, self.bounds.size.width, 4));

    /* Title silkscreen */
    NSDictionary *titleAttr = @{
        NSFontAttributeName: [NSFont fontWithName:@"Menlo-Bold" size:13] ?: [NSFont boldSystemFontOfSize:13],
        NSForegroundColorAttributeName: [NSColor colorWithCalibratedRed:0.92 green:0.88 blue:0.78 alpha:1.0]
    };
    [@"M-VAVE FM-1  //  BOARDS OF CANADA POLYSYNTH (HEXAGON-78)" drawAtPoint:NSMakePoint(48, 616) withAttributes:titleAttr];

    /* Draw FM-1 RGB565 LCD Screen */
    NSRect lr = [self lcdRect];
    [[NSColor blackColor] setFill];
    NSRectFill(NSInsetRect(lr, -8, -8));

    CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
    CGContextRef bmp = CGBitmapContextCreate(_rgba, FM1_LCD_W, FM1_LCD_H, 8, FM1_LCD_W * 4, cs,
                                             kCGImageAlphaPremultipliedLast | kCGBitmapByteOrder32Big);
    CGImageRef img = CGBitmapContextCreateImage(bmp);
    CGContextRef ctx = [[NSGraphicsContext currentContext] CGContext];
    CGContextSetInterpolationQuality(ctx, kCGInterpolationNone);
    CGContextDrawImage(ctx, lr, img);
    CGImageRelease(img);
    CGContextRelease(bmp);
    CGColorSpaceRelease(cs);

    /* Draw 8 Physical FM-1 Section Buttons (tap again to cycle sub-pages!) */
    pthread_mutex_lock(&g_lock);
    int curPage = g_synth.current_page;
    const boc_ui_page_t *pg = &g_boc_ui_pages[curPage];

    static const char *k_sec_names[8] = {"1 HOME","2 EDIT","3 ENV","4 LFO","5 FX","6 SCL","7 ARP","8 GLO"};
    static const int k_sec_lo[8]      = {0, 2, 7, 9,  11, 16, 17, 18};
    static const int k_sec_hi[8]      = {1, 6, 8, 10, 15, 16, 17, 19};

    NSDictionary *btnAttr = @{
        NSFontAttributeName: [NSFont fontWithName:@"Menlo-Bold" size:10] ?: [NSFont boldSystemFontOfSize:10],
        NSForegroundColorAttributeName: [NSColor colorWithCalibratedRed:0.95 green:0.91 blue:0.82 alpha:1.0]
    };
    for (int s = 0; s < 8; ++s) {
        NSRect br = [self pageButtonRect:s];
        BOOL active = (curPage >= k_sec_lo[s] && curPage <= k_sec_hi[s]);
        [(active ? [NSColor colorWithCalibratedRed:0.86 green:0.42 blue:0.17 alpha:1.0]
                 : [NSColor colorWithCalibratedRed:0.22 green:0.20 blue:0.18 alpha:1.0]) setFill];
        NSBezierPath *bp = [NSBezierPath bezierPathWithRoundedRect:br xRadius:4 yRadius:4];
        [bp fill];
        NSString *lbl = [NSString stringWithUTF8String:k_sec_names[s]];
        [lbl drawAtPoint:NSMakePoint(br.origin.x + 12, br.origin.y + 4) withAttributes:btnAttr];
    }

    /* Draw 7 Interactive Rotary Encoders */
    NSDictionary *lblAttr = @{
        NSFontAttributeName: [NSFont fontWithName:@"Menlo-Bold" size:10] ?: [NSFont boldSystemFontOfSize:10],
        NSForegroundColorAttributeName: [NSColor colorWithCalibratedRed:0.86 green:0.65 blue:0.26 alpha:1.0]
    };
    NSDictionary *valAttr = @{
        NSFontAttributeName: [NSFont fontWithName:@"Menlo" size:10] ?: [NSFont systemFontOfSize:10],
        NSForegroundColorAttributeName: [NSColor colorWithCalibratedRed:0.92 green:0.88 blue:0.78 alpha:1.0]
    };

    for (int e = 0; e < BOC_ENCODERS_PAGE; ++e) {
        NSRect er = [self encoderRect:e];
        boc_param_id_t pid = pg->encoders[e];
        const boc_param_meta_t *m = &g_boc_param_meta[pid];
        float val = g_synth.params[pid];
        float norm = boc_clampf((val - m->min_val) / (m->max_val - m->min_val), 0.0f, 1.0f);

        /* Knob body */
        NSRect knobBox = NSMakeRect(er.origin.x + 13, er.origin.y + 20, 48, 48);
        [[NSColor colorWithCalibratedRed:0.24 green:0.22 blue:0.20 alpha:1.0] setFill];
        [[NSBezierPath bezierPathWithOvalInRect:knobBox] fill];
        [(pid == P_TAPE_AGE ? [NSColor colorWithCalibratedRed:0.88 green:0.42 blue:0.16 alpha:1.0]
                            : [NSColor colorWithCalibratedRed:0.30 green:0.65 blue:0.62 alpha:1.0]) setStroke];
        NSBezierPath *ring = [NSBezierPath bezierPathWithOvalInRect:NSInsetRect(knobBox, 2, 2)];
        [ring setLineWidth:2.0];
        [ring stroke];

        /* Dial pointer (-135 deg to +135 deg) */
        float deg = 225.0f - norm * 270.0f;
        float rad = deg * BOC_PI / 180.0f;
        NSPoint c = NSMakePoint(NSMidX(knobBox), NSMidY(knobBox));
        NSPoint tip = NSMakePoint(c.x + cosf(rad) * 19.0f, c.y + sinf(rad) * 19.0f);
        NSBezierPath *ptr = [NSBezierPath bezierPath];
        [ptr moveToPoint:c];
        [ptr lineToPoint:tip];
        [ptr setLineWidth:3.0];
        [[NSColor colorWithCalibratedRed:0.95 green:0.90 blue:0.80 alpha:1.0] setStroke];
        [ptr stroke];

        char vbuf[12];
        boc_format_param_value(pid, val, vbuf, sizeof(vbuf));
        [[NSString stringWithUTF8String:m->short_name] drawAtPoint:NSMakePoint(er.origin.x + 16, er.origin.y + 4) withAttributes:lblAttr];
        [[NSString stringWithUTF8String:vbuf] drawAtPoint:NSMakePoint(er.origin.x + 48, er.origin.y + 4) withAttributes:valAttr];
    }

    /* Draw 27 FM-1 Touch Keys with center LEDs */
    for (int k = 0; k < 27; ++k) {
        NSRect kr = [self keyRect:k];
        int note = boc_synth_map_key_to_midi(&g_synth, k);
        int pc = note % 12;
        BOOL isBlack = (pc == 1 || pc == 3 || pc == 6 || pc == 8 || pc == 10);
        BOOL pressed = (g_key_pressed[k] != 0);

        if (pressed) {
            [[NSColor colorWithCalibratedRed:0.88 green:0.42 blue:0.16 alpha:1.0] setFill];
        } else if (isBlack) {
            [[NSColor colorWithCalibratedRed:0.20 green:0.19 blue:0.17 alpha:1.0] setFill];
        } else {
            [[NSColor colorWithCalibratedRed:0.86 green:0.82 blue:0.73 alpha:1.0] setFill];
        }
        [[NSBezierPath bezierPathWithRoundedRect:kr xRadius:3 yRadius:3] fill];

        /* Individual FM-1 center key LED */
        NSRect led = NSMakeRect(NSMidX(kr) - 3, kr.origin.y + 12, 6, 6);
        [(pressed ? [NSColor colorWithCalibratedRed:1.0 green:0.85 blue:0.45 alpha:1.0]
                  : [NSColor colorWithCalibratedRed:0.30 green:0.65 blue:0.62 alpha:0.35]) setFill];
        [[NSBezierPath bezierPathWithOvalInRect:led] fill];
    }
    pthread_mutex_unlock(&g_lock);

    /* Keyboard hint footer */
    NSDictionary *hintAttr = @{
        NSFontAttributeName: [NSFont fontWithName:@"Menlo" size:10] ?: [NSFont systemFontOfSize:10],
        NSForegroundColorAttributeName: [NSColor colorWithCalibratedRed:0.62 green:0.58 blue:0.50 alpha:1.0]
    };
    [@"PLAY: Mac Keys (Z-M / Q-I) | Drag K1-K4 | [ / ] 128 Presets | P: Random Patch | Space: Brake | 1-8 Sections"
        drawAtPoint:NSMakePoint(48, 6) withAttributes:hintAttr];
}

- (void)mouseDown:(NSEvent *)event {
    [[self window] makeFirstResponder:self];
    NSPoint p = [self convertPoint:[event locationInWindow] fromView:nil];

    /* Check 8 FM-1 section buttons (tap again cycles sub-pages!) */
    static const int k_sec_lo[8] = {0, 2, 7, 9,  11, 16, 17, 18};
    static const int k_sec_hi[8] = {1, 6, 8, 10, 15, 16, 17, 19};
    for (int i = 0; i < 8; ++i) {
        if (NSPointInRect(p, [self pageButtonRect:i])) {
            pthread_mutex_lock(&g_lock);
            int cp = g_synth.current_page;
            int np = (cp >= k_sec_lo[i] && cp < k_sec_hi[i]) ? (cp + 1) : k_sec_lo[i];
            boc_synth_set_page(&g_synth, np);
            pthread_mutex_unlock(&g_lock);
            return;
        }
    }

    /* Check rotary encoders */
    for (int e = 0; e < BOC_ENCODERS_PAGE; ++e) {
        if (NSPointInRect(p, [self encoderRect:e])) {
            _dragEncoder = e;
            _lastDragPt = p;
            pthread_mutex_lock(&g_lock);
            fm1_lcd_notify_encoder(&g_lcd, e);
            pthread_mutex_unlock(&g_lock);
            return;
        }
    }

    /* Check 27 touch keys */
    for (int k = 0; k < 27; ++k) {
        if (NSPointInRect(p, [self keyRect:k])) {
            _mouseKey = k;
            g_key_pressed[k] = 1;
            pthread_mutex_lock(&g_lock);
            int note = boc_synth_map_key_to_midi(&g_synth, k);
            boc_synth_note_on(&g_synth, note, 0.85f);
            pthread_mutex_unlock(&g_lock);
            return;
        }
    }
}

- (void)mouseDragged:(NSEvent *)event {
    NSPoint p = [self convertPoint:[event locationInWindow] fromView:nil];
    if (_dragEncoder >= 0) {
        CGFloat dy = p.y - _lastDragPt.y;
        if (fabs(dy) >= 2.0) {
            int delta = (dy > 0) ? 1 : -1;
            pthread_mutex_lock(&g_lock);
            boc_synth_encoder_turn(&g_synth, _dragEncoder, delta);
            fm1_lcd_notify_encoder(&g_lcd, _dragEncoder);
            pthread_mutex_unlock(&g_lock);
            _lastDragPt = p;
        }
    }
}

- (void)mouseUp:(NSEvent *)event {
    (void)event;
    _dragEncoder = -1;
    if (_mouseKey >= 0) {
        g_key_pressed[_mouseKey] = 0;
        pthread_mutex_lock(&g_lock);
        int note = boc_synth_map_key_to_midi(&g_synth, _mouseKey);
        boc_synth_note_off(&g_synth, note);
        pthread_mutex_unlock(&g_lock);
        _mouseKey = -1;
    }
}

- (void)scrollWheel:(NSEvent *)event {
    NSPoint p = [self convertPoint:[event locationInWindow] fromView:nil];
    for (int e = 0; e < BOC_ENCODERS_PAGE; ++e) {
        if (NSPointInRect(p, [self encoderRect:e])) {
            CGFloat dy = [event scrollingDeltaY];
            if (fabs(dy) > 0.2) {
                int delta = (dy > 0) ? 1 : -1;
                pthread_mutex_lock(&g_lock);
                boc_synth_encoder_turn(&g_synth, e, delta);
                fm1_lcd_notify_encoder(&g_lcd, e);
                pthread_mutex_unlock(&g_lock);
            }
            return;
        }
    }
}

- (int)qwertyCharToKeyIndex:(unichar)ch {
    /* Lower octave Z..M + Upper octave Q..I */
    const char *map = "zsxdcvgbhnjm,q2w3er5t6y7ui";
    for (int i = 0; map[i]; ++i) {
        if (ch == (unichar)map[i]) return i;
    }
    return -1;
}

- (void)keyDown:(NSEvent *)event {
    if ([event isARepeat]) return;
    NSString *chars = [[event charactersIgnoringModifiers] lowercaseString];
    if (chars.length == 0) return;
    unichar ch = [chars characterAtIndex:0];

    if (ch >= '1' && ch <= '8') {
        static const int k_sec_lo[8] = {0, 2, 7, 9,  11, 16, 17, 18};
        static const int k_sec_hi[8] = {1, 6, 8, 10, 15, 16, 17, 19};
        int idx = (int)(ch - '1');
        pthread_mutex_lock(&g_lock);
        int cp = g_synth.current_page;
        int np = (cp >= k_sec_lo[idx] && cp < k_sec_hi[idx]) ? (cp + 1) : k_sec_lo[idx];
        boc_synth_set_page(&g_synth, np);
        pthread_mutex_unlock(&g_lock);
        return;
    }
    if (ch == '[') {
        pthread_mutex_lock(&g_lock);
        boc_synth_load_preset(&g_synth, g_synth.current_preset - 1);
        pthread_mutex_unlock(&g_lock);
        return;
    }
    if (ch == ']') {
        pthread_mutex_lock(&g_lock);
        boc_synth_load_preset(&g_synth, g_synth.current_preset + 1);
        pthread_mutex_unlock(&g_lock);
        return;
    }
    if (ch == '-') {
        pthread_mutex_lock(&g_lock);
        if (g_synth.octave_shift > -2) g_synth.octave_shift--;
        pthread_mutex_unlock(&g_lock);
        return;
    }
    if (ch == '=' || ch == '+') {
        pthread_mutex_lock(&g_lock);
        if (g_synth.octave_shift < 2) g_synth.octave_shift++;
        pthread_mutex_unlock(&g_lock);
        return;
    }
    if (ch == ' ') {
        pthread_mutex_lock(&g_lock);
        g_synth.tape_brake_held = 1;
        pthread_mutex_unlock(&g_lock);
        return;
    }
    if (ch == 'p') {
        pthread_mutex_lock(&g_lock);
        const char *lbl = boc_synth_randomize_musical(&g_synth, (uint32_t)clock());
        fm1_lcd_toast(&g_lcd, lbl);
        pthread_mutex_unlock(&g_lock);
        return;
    }

    int kidx = [self qwertyCharToKeyIndex:ch];
    if (kidx >= 0 && kidx < 27 && ch < 256 && !_qwertyHeld[ch]) {
        _qwertyHeld[ch] = 1;
        g_key_pressed[kidx] = 1;
        pthread_mutex_lock(&g_lock);
        int note = boc_synth_map_key_to_midi(&g_synth, kidx);
        boc_synth_note_on(&g_synth, note, 0.85f);
        pthread_mutex_unlock(&g_lock);
    }
}

- (void)keyUp:(NSEvent *)event {
    NSString *chars = [[event charactersIgnoringModifiers] lowercaseString];
    if (chars.length == 0) return;
    unichar ch = [chars characterAtIndex:0];
    if (ch == ' ') {
        pthread_mutex_lock(&g_lock);
        g_synth.tape_brake_held = 0;
        pthread_mutex_unlock(&g_lock);
        return;
    }
    int kidx = [self qwertyCharToKeyIndex:ch];
    if (kidx >= 0 && kidx < 27 && ch < 256 && _qwertyHeld[ch]) {
        _qwertyHeld[ch] = 0;
        g_key_pressed[kidx] = 0;
        pthread_mutex_lock(&g_lock);
        int note = boc_synth_map_key_to_midi(&g_synth, kidx);
        boc_synth_note_off(&g_synth, note);
        pthread_mutex_unlock(&g_lock);
    }
}

@end

/* ===== App Delegate with Toolbar Buttons ===== */
@interface AppDelegate : NSObject <NSApplicationDelegate> {
    NSWindow      *_win;
    FM1PanelView  *_panel;
    NSPopUpButton *_presetMenu;
    NSButton      *_jamBtn;
    NSButton      *_recBtn;
    NSButton      *_brakeBtn;
}
@end

@implementation AppDelegate

- (void)applicationDidFinishLaunching:(NSNotification *)note {
    (void)note;
    boc_synth_init(&g_synth);
    fm1_lcd_init(&g_lcd);
    start_coreaudio();
    start_coremidi();

    NSRect frame = NSMakeRect(120, 120, 910, 650);
    _win = [[NSWindow alloc] initWithContentRect:frame
                                       styleMask:(NSWindowStyleMaskTitled | NSWindowStyleMaskClosable | NSWindowStyleMaskMiniaturizable)
                                         backing:NSBackingStoreBuffered
                                           defer:NO];
    [_win setTitle:@"M-VAVE FM-1 — Boards of Canada Polysynth (Hexagon-78 Prototype)"];

    _panel = [[FM1PanelView alloc] initWithFrame:NSMakeRect(0, 0, 910, 650)];
    [_win setContentView:_panel];

    /* Left side hardware utility buttons beside LCD */
    _presetMenu = [[NSPopUpButton alloc] initWithFrame:NSMakeRect(16, 558, 132, 26) pullsDown:NO];
    for (int i = 0; i < BOC_NUM_PRESETS; ++i) {
        [_presetMenu addItemWithTitle:[NSString stringWithUTF8String:g_boc_presets[i].name]];
    }
    [_presetMenu setTarget:self];
    [_presetMenu setAction:@selector(onPresetChanged:)];
    [_panel addSubview:_presetMenu];

    NSButton *prevBtn = [[NSButton alloc] initWithFrame:NSMakeRect(16, 524, 62, 26)];
    [prevBtn setTitle:@"< PREV"];
    [prevBtn setBezelStyle:NSBezelStyleRounded];
    [prevBtn setTarget:self]; [prevBtn setAction:@selector(onPrevPreset:)];
    [_panel addSubview:prevBtn];

    NSButton *nextBtn = [[NSButton alloc] initWithFrame:NSMakeRect(86, 524, 62, 26)];
    [nextBtn setTitle:@"NEXT >"];
    [nextBtn setBezelStyle:NSBezelStyleRounded];
    [nextBtn setTarget:self]; [nextBtn setAction:@selector(onNextPreset:)];
    [_panel addSubview:nextBtn];

    _jamBtn = [[NSButton alloc] initWithFrame:NSMakeRect(16, 474, 132, 32)];
    [_jamBtn setTitle:@"▶ BoC DEMO JAM"];
    [_jamBtn setBezelStyle:NSBezelStyleRounded];
    [_jamBtn setTarget:self]; [_jamBtn setAction:@selector(onToggleJam:)];
    [_panel addSubview:_jamBtn];

    _recBtn = [[NSButton alloc] initWithFrame:NSMakeRect(16, 434, 132, 28)];
    [_recBtn setTitle:@"● REC WAV"];
    [_recBtn setBezelStyle:NSBezelStyleRounded];
    [_recBtn setTarget:self]; [_recBtn setAction:@selector(onToggleRec:)];
    [_panel addSubview:_recBtn];

    NSButton *octDn = [[NSButton alloc] initWithFrame:NSMakeRect(16, 394, 62, 26)];
    [octDn setTitle:@"OCT -"]; [octDn setBezelStyle:NSBezelStyleRounded];
    [octDn setTarget:self]; [octDn setAction:@selector(onOctDn:)];
    [_panel addSubview:octDn];

    NSButton *octUp = [[NSButton alloc] initWithFrame:NSMakeRect(86, 394, 62, 26)];
    [octUp setTitle:@"OCT +"]; [octUp setBezelStyle:NSBezelStyleRounded];
    [octUp setTarget:self]; [octUp setAction:@selector(onOctUp:)];
    [_panel addSubview:octUp];

    NSButton *panicBtn = [[NSButton alloc] initWithFrame:NSMakeRect(16, 354, 132, 26)];
    [panicBtn setTitle:@"PANIC / ALL OFF"];
    [panicBtn setBezelStyle:NSBezelStyleRounded];
    [panicBtn setTarget:self]; [panicBtn setAction:@selector(onPanic:)];
    [_panel addSubview:panicBtn];

    /* Right side quick Scale / Tape Order controls */
    NSPopUpButton *scaleMenu = [[NSPopUpButton alloc] initWithFrame:NSMakeRect(742, 558, 148, 26) pullsDown:NO];
    [scaleMenu addItemsWithTitles:@[@"Scale: Chromatic", @"Scale: Minor", @"Scale: Dorian",
                                    @"Scale: Mixolydian", @"Scale: Major", @"Scale: Pentatonic"]];
    [scaleMenu setTarget:self]; [scaleMenu setAction:@selector(onScaleChanged:)];
    [_panel addSubview:scaleMenu];

    NSButton *tapeOrderBtn = [[NSButton alloc] initWithFrame:NSMakeRect(742, 514, 148, 28)];
    [tapeOrderBtn setTitle:@"TAPE: POST-REVERB"];
    [tapeOrderBtn setBezelStyle:NSBezelStyleRounded];
    [tapeOrderBtn setTarget:self]; [tapeOrderBtn setAction:@selector(onToggleTapeOrder:)];
    [_panel addSubview:tapeOrderBtn];

    /* 8 Bank Quick-Jump Buttons (A..H = 128 Presets in 2x4 compact grid!) */
    const char *bankLabels[8] = {
        "A:MHTR", "B:GEOG", "C:CAMP", "D:HARV",
        "E:EPS",  "F:ANLG", "G:ACOU", "H:VHS"
    };
    for (int b = 0; b < BOC_NUM_BANKS; ++b) {
        int col = b & 1;
        int row = b >> 1;
        NSButton *bb = [[NSButton alloc] initWithFrame:NSMakeRect(742 + col * 76, 474 - row * 30, 72, 24)];
        [bb setTitle:[NSString stringWithUTF8String:bankLabels[b]]];
        [bb setBezelStyle:NSBezelStyleRounded];
        [bb setTag:b];
        [bb setTarget:self]; [bb setAction:@selector(onBankJump:)];
        [_panel addSubview:bb];
    }

    NSButton *rndBtn = [[NSButton alloc] initWithFrame:NSMakeRect(742, 316, 148, 28)];
    [rndBtn setTitle:@"✦ RANDOM PATCH (P)"];
    [rndBtn setBezelStyle:NSBezelStyleRounded];
    [rndBtn setTarget:self]; [rndBtn setAction:@selector(onRandomPatch:)];
    [_panel addSubview:rndBtn];

    _brakeBtn = [[NSButton alloc] initWithFrame:NSMakeRect(742, 348, 148, 28)];
    [_brakeBtn setTitle:@"▼ TAPE MOTOR BRAKE"];
    [_brakeBtn setBezelStyle:NSBezelStyleRounded];
    [_brakeBtn setTarget:self]; [_brakeBtn setAction:@selector(onToggleTapeBrake:)];
    [_panel addSubview:_brakeBtn];

    /* 30 FPS UI Refresh Timer */
    [NSTimer scheduledTimerWithTimeInterval:(1.0 / 30.0)
                                     target:self
                                   selector:@selector(onUITick:)
                                   userInfo:nil
                                    repeats:YES];

    /* Demo Jam Chord Sequencer Timer (~86 BPM quarter-note subdivisions) */
    [NSTimer scheduledTimerWithTimeInterval:0.35
                                     target:self
                                   selector:@selector(onJamTick:)
                                   userInfo:nil
                                    repeats:YES];

    [_win makeKeyAndOrderFront:nil];
    [_win makeFirstResponder:_panel];
    [NSApp activateIgnoringOtherApps:YES];
}

- (void)onUITick:(NSTimer *)t {
    (void)t;
    [_panel tickUI];
    if ([_presetMenu indexOfSelectedItem] != g_synth.current_preset) {
        [_presetMenu selectItemAtIndex:g_synth.current_preset];
    }
}

- (void)onJamTick:(NSTimer *)t {
    (void)t;
    if (g_demo_jam_on) {
        pthread_mutex_lock(&g_lock);
        demo_jam_step();
        pthread_mutex_unlock(&g_lock);
    }
}

- (void)onPresetChanged:(NSPopUpButton *)sender {
    pthread_mutex_lock(&g_lock);
    boc_synth_load_preset(&g_synth, (int)[sender indexOfSelectedItem]);
    pthread_mutex_unlock(&g_lock);
    [_win makeFirstResponder:_panel];
}

- (void)onPrevPreset:(id)sender {
    (void)sender;
    pthread_mutex_lock(&g_lock);
    boc_synth_load_preset(&g_synth, g_synth.current_preset - 1);
    pthread_mutex_unlock(&g_lock);
    [_win makeFirstResponder:_panel];
}

- (void)onNextPreset:(id)sender {
    (void)sender;
    pthread_mutex_lock(&g_lock);
    boc_synth_load_preset(&g_synth, g_synth.current_preset + 1);
    pthread_mutex_unlock(&g_lock);
    [_win makeFirstResponder:_panel];
}

- (void)onToggleJam:(id)sender {
    (void)sender;
    pthread_mutex_lock(&g_lock);
    g_demo_jam_on = !g_demo_jam_on;
    g_demo_tick = 0;
    if (!g_demo_jam_on) {
        boc_synth_all_notes_off(&g_synth);
        for (int i = 0; i < 4; ++i) g_demo_last_notes[i] = -1;
    }
    pthread_mutex_unlock(&g_lock);
    [_jamBtn setTitle:(g_demo_jam_on ? @"■ STOP DEMO JAM" : @"▶ BoC DEMO JAM")];
    [_win makeFirstResponder:_panel];
}

- (void)onToggleRec:(id)sender {
    (void)sender;
    pthread_mutex_lock(&g_lock);
    if (!g_rec_file) {
        g_rec_file = fopen("demos/live_recording.wav", "wb");
        if (g_rec_file) {
            g_rec_frames = 0;
            write_wav_header(g_rec_file, 0);
            [_recBtn setTitle:@"■ STOP REC"];
        }
    } else {
        write_wav_header(g_rec_file, g_rec_frames);
        fclose(g_rec_file);
        g_rec_file = NULL;
        [_recBtn setTitle:@"● REC WAV"];
    }
    pthread_mutex_unlock(&g_lock);
    [_win makeFirstResponder:_panel];
}

- (void)onOctDn:(id)s { (void)s; pthread_mutex_lock(&g_lock); if (g_synth.octave_shift > -2) g_synth.octave_shift--; pthread_mutex_unlock(&g_lock); [_win makeFirstResponder:_panel]; }
- (void)onOctUp:(id)s { (void)s; pthread_mutex_lock(&g_lock); if (g_synth.octave_shift < 2) g_synth.octave_shift++; pthread_mutex_unlock(&g_lock); [_win makeFirstResponder:_panel]; }
- (void)onPanic:(id)s { (void)s; pthread_mutex_lock(&g_lock); boc_synth_all_notes_off(&g_synth); pthread_mutex_unlock(&g_lock); [_win makeFirstResponder:_panel]; }

- (void)onScaleChanged:(NSPopUpButton *)sender {
    pthread_mutex_lock(&g_lock);
    g_synth.scale_mode = (boc_scale_t)[sender indexOfSelectedItem];
    pthread_mutex_unlock(&g_lock);
    [_win makeFirstResponder:_panel];
}

- (void)onToggleTapeOrder:(NSButton *)sender {
    pthread_mutex_lock(&g_lock);
    float nv = (g_synth.params[P_TAPE_POST_REV] >= 0.5f) ? 0.0f : 1.0f;
    boc_synth_set_param(&g_synth, P_TAPE_POST_REV, nv);
    pthread_mutex_unlock(&g_lock);
    [sender setTitle:(nv >= 0.5f ? @"TAPE: POST-REVERB" : @"TAPE: PRE-REVERB")];
    [_win makeFirstResponder:_panel];
}

- (void)onBankJump:(NSButton *)sender {
    pthread_mutex_lock(&g_lock);
    boc_synth_select_bank(&g_synth, (int)[sender tag]);
    pthread_mutex_unlock(&g_lock);
    [_win makeFirstResponder:_panel];
}

- (void)onRandomPatch:(id)sender {
    (void)sender;
    pthread_mutex_lock(&g_lock);
    const char *lbl = boc_synth_randomize_musical(&g_synth, (uint32_t)clock());
    fm1_lcd_toast(&g_lcd, lbl);
    pthread_mutex_unlock(&g_lock);
    [_win makeFirstResponder:_panel];
}

- (void)onToggleTapeBrake:(id)sender {
    (void)sender;
    pthread_mutex_lock(&g_lock);
    g_synth.tape_brake_held = !g_synth.tape_brake_held;
    int held = g_synth.tape_brake_held;
    pthread_mutex_unlock(&g_lock);
    [_brakeBtn setTitle:(held ? @"■ RELEASE BRAKE" : @"▼ TAPE MOTOR BRAKE")];
    [_win makeFirstResponder:_panel];
}

- (BOOL)applicationShouldTerminateAfterLastWindowClosed:(NSApplication *)sender {
    (void)sender;
    return YES;
}

- (void)applicationWillTerminate:(NSNotification *)note {
    (void)note;
    if (g_audio_unit) {
        AudioOutputUnitStop(g_audio_unit);
        AudioUnitUninitialize(g_audio_unit);
    }
    if (g_rec_file) {
        write_wav_header(g_rec_file, g_rec_frames);
        fclose(g_rec_file);
    }
}

@end

int main(int argc, const char *argv[]) {
    (void)argc; (void)argv;
    @autoreleasepool {
        NSApplication *app = [NSApplication sharedApplication];
        [app setActivationPolicy:NSApplicationActivationPolicyRegular];
        AppDelegate *del = [[AppDelegate alloc] init];
        [app setDelegate:del];
        [app run];
    }
    return 0;
}
