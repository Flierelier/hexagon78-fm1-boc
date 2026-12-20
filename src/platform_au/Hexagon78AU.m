/* SPDX-License-Identifier: MPL-2.0
 * Hexagon-78 Audio Unit Instrument (aumu / Hx78 / Flrl) for Logic Pro & macOS DAWs
 * Zero external SDK dependencies — pure Apple AudioToolbox + Cocoa + Hexagon-78 C99 DSP.
 *
 * Features:
 *   - 8-voice Dual-Layer Boards of Canada Polysynth (10x10 engines, 128 Factory Presets)
 *   - Sample-rate independent rendering (44.1 / 48 / 88.2 / 96 kHz concert-pitch accurate!)
 *   - Full Logic Pro Automation (all parameters + named enum strings)
 *   - Full Logic Pro Preset & Song State Save/Restore (ClassInfo + 128 FactoryPresets)
 *   - Full MIDI (Note On/Off, Velocity, Pitch Bend, Sustain, Mod Wheel, CC 20-23, Program Change)
 *   - Custom Retro NFB Cocoa UI with live 240x240 LCD, K1-K4 knobs, 8 sections, 8 banks,
 *     Musical Randomizer (SEQ), Live Tape Motor Brake (PLAY), and clickable preview keyboard!
 */

#import <Cocoa/Cocoa.h>
#import <AudioToolbox/AudioToolbox.h>
#import <AudioUnit/AUCocoaUIView.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#include "../dsp/boc_synth.h"
#include "../ui/fm1_lcd.h"

#define HEX78_VERSION           0x00010000u
#define HEX78_PROP_INSTANCE_PTR 64000u
#define HEX78_MAX_LISTENERS     16

typedef struct {
    AudioUnitPropertyID           prop_id;
    AudioUnitPropertyListenerProc proc;
    void                         *user_data;
} hex78_listener_t;

typedef struct {
    AURenderCallback proc;
    void            *user_data;
} hex78_render_notify_t;

typedef struct {
    AudioComponentPlugInInterface iface; /* MUST be first member! */
    AudioComponentInstance        comp_inst;

    boc_synth_t     synth;
    fm1_lcd_t       lcd;
    pthread_mutex_t lock;

    int             initialized;
    Float64         sample_rate;
    UInt32          max_frames;
    AudioStreamBasicDescription out_fmt;
    UInt32          render_notify_count;

    /* Scratch render buffers (for null mData & resampling) */
    float          *out_l;
    float          *out_r;
    UInt32          out_cap;

    /* Internal 44.1 kHz -> host SR resampler state */
    float           src_buf_l[BOC_BLOCK_SIZE];
    float           src_buf_r[BOC_BLOCK_SIZE];
    int             src_avail;
    double          src_pos;
    float           src_prev_l, src_prev_r;

    /* Property listeners & Render notify callbacks */
    hex78_listener_t      listeners[HEX78_MAX_LISTENERS];
    int                   num_listeners;
    hex78_render_notify_t render_notifies[HEX78_MAX_LISTENERS];
    int                   num_render_notifies;
} Hexagon78AU;

static void notify_property(Hexagon78AU *au, AudioUnitPropertyID prop, AudioUnitScope scope, AudioUnitElement elem) {
    for (int i = 0; i < au->num_listeners; ++i) {
        if (au->listeners[i].prop_id == prop && au->listeners[i].proc) {
            au->listeners[i].proc(au->listeners[i].user_data, au->comp_inst, prop, scope, elem);
        }
    }
}

static void ensure_out_buffers(Hexagon78AU *au, UInt32 frames) {
    if (frames <= au->out_cap) return;
    UInt32 cap = frames < 1024 ? 1024 : frames;
    au->out_l = (float *)realloc(au->out_l, (size_t)cap * sizeof(float));
    au->out_r = (float *)realloc(au->out_r, (size_t)cap * sizeof(float));
    au->out_cap = cap;
}

/* Render exactly num_frames at au->sample_rate (resampling cleanly from 44100 Hz if needed) */
static void render_at_host_sr(Hexagon78AU *au, float *dst_l, float *dst_r, UInt32 num_frames) {
    double ratio = (double)BOC_SAMPLE_RATE / (au->sample_rate > 8000.0 ? au->sample_rate : 44100.0);
    if (fabs(ratio - 1.0) < 0.0005) {
        boc_synth_process(&au->synth, dst_l, dst_r, (int)num_frames);
        return;
    }

    for (UInt32 i = 0; i < num_frames; ++i) {
        while (au->src_pos >= (double)au->src_avail) {
            if (au->src_avail > 0) {
                au->src_prev_l = au->src_buf_l[au->src_avail - 1];
                au->src_prev_r = au->src_buf_r[au->src_avail - 1];
                au->src_pos -= (double)au->src_avail;
            }
            boc_synth_process(&au->synth, au->src_buf_l, au->src_buf_r, BOC_BLOCK_SIZE);
            au->src_avail = BOC_BLOCK_SIZE;
        }
        int idx = (int)floor(au->src_pos);
        float frac = (float)(au->src_pos - (double)idx);
        float l0 = (idx < 0) ? au->src_prev_l : au->src_buf_l[idx];
        float r0 = (idx < 0) ? au->src_prev_r : au->src_buf_r[idx];
        int idx1 = idx + 1;
        float l1, r1;
        if (idx1 < au->src_avail) {
            l1 = au->src_buf_l[idx1];
            r1 = au->src_buf_r[idx1];
        } else {
            l1 = l0;
            r1 = r0;
        }
        dst_l[i] = l0 + (l1 - l0) * frac;
        dst_r[i] = r0 + (r1 - r0) * frac;
        au->src_pos += ratio;
    }
}

/* ==================== AUv2 Selector Methods ==================== */

static OSStatus hex78_Initialize(void *self) {
    Hexagon78AU *au = (Hexagon78AU *)self;
    pthread_mutex_lock(&au->lock);
    ensure_out_buffers(au, au->max_frames);
    au->src_avail = 0;
    au->src_pos = 0.0;
    au->src_prev_l = 0.0f;
    au->src_prev_r = 0.0f;
    au->initialized = 1;
    pthread_mutex_unlock(&au->lock);
    return noErr;
}

static OSStatus hex78_Uninitialize(void *self) {
    Hexagon78AU *au = (Hexagon78AU *)self;
    pthread_mutex_lock(&au->lock);
    au->initialized = 0;
    boc_synth_all_notes_off(&au->synth);
    pthread_mutex_unlock(&au->lock);
    return noErr;
}

static OSStatus hex78_Reset(void *self, AudioUnitScope inScope, AudioUnitElement inElement) {
    (void)inScope; (void)inElement;
    Hexagon78AU *au = (Hexagon78AU *)self;
    pthread_mutex_lock(&au->lock);
    boc_synth_all_notes_off(&au->synth);
    boc_fx_init(&au->synth.fx);
    au->src_avail = 0;
    au->src_pos = 0.0;
    au->src_prev_l = 0.0f;
    au->src_prev_r = 0.0f;
    pthread_mutex_unlock(&au->lock);
    return noErr;
}

static OSStatus hex78_GetPropertyInfo(void *self,
                                      AudioUnitPropertyID inID,
                                      AudioUnitScope inScope,
                                      AudioUnitElement inElement,
                                      UInt32 *outDataSize,
                                      Boolean *outWritable) {
    (void)self;
    UInt32 size = 0;
    Boolean writable = false;

    switch (inID) {
        case kAudioUnitProperty_ElementCount:
            if (inScope != kAudioUnitScope_Input && inScope != kAudioUnitScope_Output && inScope != kAudioUnitScope_Global)
                return kAudioUnitErr_InvalidScope;
            size = sizeof(UInt32);
            break;

        case kAudioUnitProperty_StreamFormat:
            if (inScope != kAudioUnitScope_Output) return kAudioUnitErr_InvalidScope;
            if (inElement != 0) return kAudioUnitErr_InvalidElement;
            size = sizeof(AudioStreamBasicDescription);
            writable = true;
            break;

        case kAudioUnitProperty_SampleRate:
            if (inScope != kAudioUnitScope_Output && inScope != kAudioUnitScope_Global)
                return kAudioUnitErr_InvalidScope;
            if (inElement != 0) return kAudioUnitErr_InvalidElement;
            size = sizeof(Float64);
            writable = true;
            break;

        case kAudioUnitProperty_MaximumFramesPerSlice:
            if (inScope != kAudioUnitScope_Global) return kAudioUnitErr_InvalidScope;
            size = sizeof(UInt32);
            writable = true;
            break;

        case kAudioUnitProperty_SupportedNumChannels:
            if (inScope != kAudioUnitScope_Global) return kAudioUnitErr_InvalidScope;
            size = sizeof(AUChannelInfo);
            break;

        case kAudioUnitProperty_ParameterList:
            if (inScope == kAudioUnitScope_Global) {
                size = (UInt32)(P_COUNT * sizeof(AudioUnitParameterID));
            } else {
                size = 0;
            }
            break;

        case kAudioUnitProperty_ParameterInfo:
            if (inScope != kAudioUnitScope_Global) return kAudioUnitErr_InvalidScope;
            if (inElement >= P_COUNT) return kAudioUnitErr_InvalidParameter;
            size = sizeof(AudioUnitParameterInfo);
            break;

        case kAudioUnitProperty_ParameterValueStrings:
            if (inScope != kAudioUnitScope_Global) return kAudioUnitErr_InvalidScope;
            if (inElement >= P_COUNT) return kAudioUnitErr_InvalidParameter;
            if (!g_boc_param_meta[inElement].is_discrete) return kAudioUnitErr_InvalidPropertyValue;
            size = sizeof(CFArrayRef);
            break;

        case kAudioUnitProperty_FactoryPresets:
            if (inScope != kAudioUnitScope_Global) return kAudioUnitErr_InvalidScope;
            size = sizeof(CFArrayRef);
            break;

        case kAudioUnitProperty_PresentPreset:
            if (inScope != kAudioUnitScope_Global) return kAudioUnitErr_InvalidScope;
            size = sizeof(AUPreset);
            writable = true;
            break;

        case kAudioUnitProperty_ClassInfo:
            if (inScope != kAudioUnitScope_Global) return kAudioUnitErr_InvalidScope;
            size = sizeof(CFPropertyListRef);
            writable = true;
            break;

        case kAudioUnitProperty_Latency:
        case kAudioUnitProperty_TailTime:
            if (inScope != kAudioUnitScope_Global) return kAudioUnitErr_InvalidScope;
            if (inElement != 0) return kAudioUnitErr_InvalidElement;
            size = sizeof(Float64);
            break;

        case kAudioUnitProperty_CPULoad:
            if (inScope != kAudioUnitScope_Global) return kAudioUnitErr_InvalidScope;
            if (inElement != 0) return kAudioUnitErr_InvalidElement;
            size = sizeof(Float64);
            break;

        case kAudioUnitProperty_CocoaUI:
            if (inScope != kAudioUnitScope_Global) return kAudioUnitErr_InvalidScope;
            size = sizeof(AudioUnitCocoaViewInfo);
            break;

        case HEX78_PROP_INSTANCE_PTR:
            if (inScope != kAudioUnitScope_Global) return kAudioUnitErr_InvalidScope;
            size = sizeof(void *);
            break;

        default:
            return kAudioUnitErr_InvalidProperty;
    }

    if (outDataSize) *outDataSize = size;
    if (outWritable) *outWritable = writable;
    return noErr;
}

static OSStatus hex78_GetProperty(void *self,
                                  AudioUnitPropertyID inID,
                                  AudioUnitScope inScope,
                                  AudioUnitElement inElement,
                                  void *outData,
                                  UInt32 *ioDataSize) {
    Hexagon78AU *au = (Hexagon78AU *)self;
    if (!outData || !ioDataSize) return kAudioUnitErr_InvalidParameter;

    switch (inID) {
        case kAudioUnitProperty_ElementCount: {
            UInt32 cnt = (inScope == kAudioUnitScope_Input) ? 0u : 1u;
            if (inScope != kAudioUnitScope_Input && inScope != kAudioUnitScope_Output && inScope != kAudioUnitScope_Global)
                return kAudioUnitErr_InvalidScope;
            *(UInt32 *)outData = cnt;
            *ioDataSize = sizeof(UInt32);
            return noErr;
        }

        case kAudioUnitProperty_StreamFormat:
            if (inScope != kAudioUnitScope_Output) return kAudioUnitErr_InvalidScope;
            if (inElement != 0) return kAudioUnitErr_InvalidElement;
            memcpy(outData, &au->out_fmt, sizeof(AudioStreamBasicDescription));
            *ioDataSize = sizeof(AudioStreamBasicDescription);
            return noErr;

        case kAudioUnitProperty_SampleRate:
            if (inScope != kAudioUnitScope_Output && inScope != kAudioUnitScope_Global)
                return kAudioUnitErr_InvalidScope;
            if (inElement != 0) return kAudioUnitErr_InvalidElement;
            *(Float64 *)outData = au->sample_rate;
            *ioDataSize = sizeof(Float64);
            return noErr;

        case kAudioUnitProperty_MaximumFramesPerSlice:
            if (inScope != kAudioUnitScope_Global) return kAudioUnitErr_InvalidScope;
            *(UInt32 *)outData = au->max_frames;
            *ioDataSize = sizeof(UInt32);
            return noErr;

        case kAudioUnitProperty_SupportedNumChannels: {
            if (inScope != kAudioUnitScope_Global) return kAudioUnitErr_InvalidScope;
            AUChannelInfo info = { 0, 2 }; /* 0 inputs, 2 stereo outputs */
            *(AUChannelInfo *)outData = info;
            *ioDataSize = sizeof(AUChannelInfo);
            return noErr;
        }

        case kAudioUnitProperty_ParameterList: {
            if (inScope != kAudioUnitScope_Global) {
                *ioDataSize = 0;
                return noErr;
            }
            AudioUnitParameterID *list = (AudioUnitParameterID *)outData;
            UInt32 max_n = *ioDataSize / sizeof(AudioUnitParameterID);
            UInt32 n = (max_n < P_COUNT) ? max_n : P_COUNT;
            for (UInt32 i = 0; i < n; ++i) list[i] = i;
            *ioDataSize = n * sizeof(AudioUnitParameterID);
            return noErr;
        }

        case kAudioUnitProperty_ParameterInfo: {
            if (inScope != kAudioUnitScope_Global) return kAudioUnitErr_InvalidScope;
            if (inElement >= P_COUNT) return kAudioUnitErr_InvalidParameter;
            const boc_param_meta_t *m = &g_boc_param_meta[inElement];
            AudioUnitParameterInfo *info = (AudioUnitParameterInfo *)outData;
            memset(info, 0, sizeof(*info));
            strncpy(info->name, m->name, sizeof(info->name) - 1);
            info->cfNameString = CFStringCreateWithCString(kCFAllocatorDefault, m->name, kCFStringEncodingUTF8);
            info->minValue     = m->min_val;
            info->maxValue     = m->max_val;
            info->defaultValue = m->default_val;
            info->unit         = m->is_discrete ? kAudioUnitParameterUnit_Indexed : kAudioUnitParameterUnit_Generic;
            info->flags        = kAudioUnitParameterFlag_IsWritable
                               | kAudioUnitParameterFlag_IsReadable
                               | kAudioUnitParameterFlag_HasCFNameString
                               | kAudioUnitParameterFlag_CFNameRelease;
            *ioDataSize = sizeof(AudioUnitParameterInfo);
            return noErr;
        }

        case kAudioUnitProperty_ParameterValueStrings: {
            if (inScope != kAudioUnitScope_Global) return kAudioUnitErr_InvalidScope;
            if (inElement >= P_COUNT) return kAudioUnitErr_InvalidParameter;
            const boc_param_meta_t *m = &g_boc_param_meta[inElement];
            if (!m->is_discrete) return kAudioUnitErr_InvalidPropertyValue;
            int lo = (int)m->min_val;
            int hi = (int)m->max_val;
            CFMutableArrayRef arr = CFArrayCreateMutable(kCFAllocatorDefault, hi - lo + 1, &kCFTypeArrayCallBacks);
            for (int v = lo; v <= hi; ++v) {
                char buf[16];
                boc_format_param_value((boc_param_id_t)inElement, (float)v, buf, sizeof(buf));
                CFStringRef s = CFStringCreateWithCString(kCFAllocatorDefault, buf, kCFStringEncodingUTF8);
                CFArrayAppendValue(arr, s);
                CFRelease(s);
            }
            *(CFArrayRef *)outData = arr;
            *ioDataSize = sizeof(CFArrayRef);
            return noErr;
        }

        case kAudioUnitProperty_FactoryPresets: {
            if (inScope != kAudioUnitScope_Global) return kAudioUnitErr_InvalidScope;
            CFMutableArrayRef arr = CFArrayCreateMutable(kCFAllocatorDefault, BOC_NUM_PRESETS, NULL);
            static AUPreset s_presets[BOC_NUM_PRESETS];
            static int s_init = 0;
            if (!s_init) {
                for (int i = 0; i < BOC_NUM_PRESETS; ++i) {
                    s_presets[i].presetNumber = i;
                    s_presets[i].presetName = CFStringCreateWithCString(kCFAllocatorDefault,
                                                                        g_boc_presets[i].name,
                                                                        kCFStringEncodingUTF8);
                }
                s_init = 1;
            }
            for (int i = 0; i < BOC_NUM_PRESETS; ++i) {
                CFArrayAppendValue(arr, &s_presets[i]);
            }
            *(CFArrayRef *)outData = arr;
            *ioDataSize = sizeof(CFArrayRef);
            return noErr;
        }

        case kAudioUnitProperty_PresentPreset: {
            if (inScope != kAudioUnitScope_Global) return kAudioUnitErr_InvalidScope;
            pthread_mutex_lock(&au->lock);
            AUPreset *pr = (AUPreset *)outData;
            if (au->synth.is_random_patch) {
                pr->presetNumber = -1;
                pr->presetName = CFStringCreateWithCString(kCFAllocatorDefault, au->synth.random_label, kCFStringEncodingUTF8);
            } else {
                int idx = au->synth.current_preset;
                pr->presetNumber = idx;
                pr->presetName = CFStringCreateWithCString(kCFAllocatorDefault, g_boc_presets[idx].name, kCFStringEncodingUTF8);
            }
            pthread_mutex_unlock(&au->lock);
            *ioDataSize = sizeof(AUPreset);
            return noErr;
        }

        case kAudioUnitProperty_ClassInfo: {
            if (inScope != kAudioUnitScope_Global) return kAudioUnitErr_InvalidScope;
            pthread_mutex_lock(&au->lock);
            NSMutableDictionary *dict = [NSMutableDictionary dictionary];
            dict[@kAUPresetTypeKey]         = @((uint32_t)kAudioUnitType_MusicDevice);
            dict[@kAUPresetSubtypeKey]      = @((uint32_t)'Hx78');
            dict[@kAUPresetManufacturerKey] = @((uint32_t)'Flrl');
            dict[@kAUPresetVersionKey]      = @(HEX78_VERSION);
            dict[@kAUPresetNameKey]         = [NSString stringWithUTF8String:
                au->synth.is_random_patch ? au->synth.random_label : g_boc_presets[au->synth.current_preset].name];
            dict[@"presetIndex"]            = @(au->synth.current_preset);
            dict[@"pageIndex"]              = @(au->synth.current_page);
            dict[@"octaveShift"]            = @(au->synth.octave_shift);
            dict[@"isRandom"]               = @(au->synth.is_random_patch);
            dict[@"randomLabel"]            = [NSString stringWithUTF8String:au->synth.random_label];
            NSMutableArray *pvals = [NSMutableArray arrayWithCapacity:P_COUNT];
            for (int i = 0; i < P_COUNT; ++i) [pvals addObject:@(au->synth.params[i])];
            dict[@"params"] = pvals;
            pthread_mutex_unlock(&au->lock);
            *(CFPropertyListRef *)outData = CFBridgingRetain(dict);
            *ioDataSize = sizeof(CFPropertyListRef);
            return noErr;
        }

        case kAudioUnitProperty_Latency:
            if (inScope != kAudioUnitScope_Global) return kAudioUnitErr_InvalidScope;
            if (inElement != 0) return kAudioUnitErr_InvalidElement;
            *(Float64 *)outData = 0.0;
            *ioDataSize = sizeof(Float64);
            return noErr;

        case kAudioUnitProperty_TailTime:
            if (inScope != kAudioUnitScope_Global) return kAudioUnitErr_InvalidScope;
            if (inElement != 0) return kAudioUnitErr_InvalidElement;
            *(Float64 *)outData = 2.5;
            *ioDataSize = sizeof(Float64);
            return noErr;

        case kAudioUnitProperty_CPULoad:
            if (inScope != kAudioUnitScope_Global) return kAudioUnitErr_InvalidScope;
            if (inElement != 0) return kAudioUnitErr_InvalidElement;
            *(Float64 *)outData = 0.04;
            *ioDataSize = sizeof(Float64);
            return noErr;

        case kAudioUnitProperty_CocoaUI: {
            if (inScope != kAudioUnitScope_Global) return kAudioUnitErr_InvalidScope;
            NSBundle *bundle = [NSBundle bundleWithIdentifier:@"com.flierelier.audiounit.Hexagon78"];
            if (!bundle) return kAudioUnitErr_InvalidPropertyValue;
            AudioUnitCocoaViewInfo *vi = (AudioUnitCocoaViewInfo *)outData;
            vi->mCocoaAUViewBundleLocation = CFBridgingRetain([bundle bundleURL]);
            vi->mCocoaAUViewClass[0]       = CFBridgingRetain(@"Hexagon78CocoaViewFactory");
            *ioDataSize = sizeof(AudioUnitCocoaViewInfo);
            return noErr;
        }

        case HEX78_PROP_INSTANCE_PTR:
            *(void **)outData = (void *)au;
            *ioDataSize = sizeof(void *);
            return noErr;

        default:
            return kAudioUnitErr_InvalidProperty;
    }
}

static OSStatus hex78_SetProperty(void *self,
                                  AudioUnitPropertyID inID,
                                  AudioUnitScope inScope,
                                  AudioUnitElement inElement,
                                  const void *inData,
                                  UInt32 inDataSize) {
    Hexagon78AU *au = (Hexagon78AU *)self;
    if (!inData) return kAudioUnitErr_InvalidParameter;

    switch (inID) {
        case kAudioUnitProperty_StreamFormat: {
            if (inScope != kAudioUnitScope_Output) return kAudioUnitErr_InvalidScope;
            if (inElement != 0) return kAudioUnitErr_InvalidElement;
            if (inDataSize < sizeof(AudioStreamBasicDescription)) return kAudioUnitErr_InvalidPropertyValue;
            if (au->initialized) return kAudioUnitErr_Initialized;
            const AudioStreamBasicDescription *f = (const AudioStreamBasicDescription *)inData;
            if (f->mFormatID != kAudioFormatLinearPCM || f->mChannelsPerFrame != 2) {
                return kAudioUnitErr_FormatNotSupported;
            }
            if (!(f->mFormatFlags & kAudioFormatFlagIsFloat) || !(f->mFormatFlags & kAudioFormatFlagIsNonInterleaved)) {
                return kAudioUnitErr_FormatNotSupported;
            }
            au->out_fmt = *f;
            au->sample_rate = f->mSampleRate > 0 ? f->mSampleRate : 44100.0;
            return noErr;
        }

        case kAudioUnitProperty_SampleRate: {
            if (inScope != kAudioUnitScope_Output && inScope != kAudioUnitScope_Global)
                return kAudioUnitErr_InvalidScope;
            if (au->initialized) return kAudioUnitErr_Initialized;
            Float64 sr = *(const Float64 *)inData;
            if (sr < 8000.0 || sr > 384000.0) return kAudioUnitErr_InvalidPropertyValue;
            au->sample_rate = sr;
            au->out_fmt.mSampleRate = sr;
            return noErr;
        }

        case kAudioUnitProperty_MaximumFramesPerSlice: {
            if (inScope != kAudioUnitScope_Global) return kAudioUnitErr_InvalidScope;
            if (au->initialized) return kAudioUnitErr_Initialized;
            UInt32 mf = *(const UInt32 *)inData;
            if (mf == 0 || mf > 65536) return kAudioUnitErr_InvalidPropertyValue;
            au->max_frames = mf;
            notify_property(au, kAudioUnitProperty_MaximumFramesPerSlice, kAudioUnitScope_Global, 0);
            return noErr;
        }

        case kAudioUnitProperty_PresentPreset: {
            if (inScope != kAudioUnitScope_Global) return kAudioUnitErr_InvalidScope;
            if (inDataSize < sizeof(AUPreset)) return kAudioUnitErr_InvalidPropertyValue;
            const AUPreset *pr = (const AUPreset *)inData;
            if (pr->presetNumber >= 0 && pr->presetNumber < BOC_NUM_PRESETS) {
                pthread_mutex_lock(&au->lock);
                boc_synth_load_preset(&au->synth, (int)pr->presetNumber);
                pthread_mutex_unlock(&au->lock);
                notify_property(au, kAudioUnitProperty_PresentPreset, kAudioUnitScope_Global, 0);
            }
            return noErr;
        }

        case kAudioUnitProperty_ClassInfo: {
            if (inScope != kAudioUnitScope_Global) return kAudioUnitErr_InvalidScope;
            if (inDataSize < sizeof(CFPropertyListRef)) return kAudioUnitErr_InvalidPropertyValue;
            CFPropertyListRef plist = *(const CFPropertyListRef *)inData;
            if (!plist || CFGetTypeID(plist) != CFDictionaryGetTypeID()) return kAudioUnitErr_InvalidPropertyValue;
            NSDictionary *dict = (__bridge NSDictionary *)plist;
            pthread_mutex_lock(&au->lock);
            NSNumber *pIdx = dict[@"presetIndex"];
            if (pIdx) boc_synth_load_preset(&au->synth, [pIdx intValue]);
            NSNumber *pgIdx = dict[@"pageIndex"];
            if (pgIdx) boc_synth_set_page(&au->synth, [pgIdx intValue]);
            NSNumber *oct = dict[@"octaveShift"];
            if (oct) au->synth.octave_shift = [oct intValue];
            NSArray *pvals = dict[@"params"];
            if ([pvals isKindOfClass:[NSArray class]]) {
                NSUInteger cnt = [pvals count];
                if (cnt > P_COUNT) cnt = P_COUNT;
                for (NSUInteger i = 0; i < cnt; ++i) {
                    boc_synth_set_param(&au->synth, (boc_param_id_t)i, [pvals[i] floatValue]);
                }
            }
            NSNumber *isRnd = dict[@"isRandom"];
            NSString *rLbl  = dict[@"randomLabel"];
            if (isRnd && [isRnd intValue]) {
                au->synth.is_random_patch = 1;
                if ([rLbl isKindOfClass:[NSString class]]) {
                    strncpy(au->synth.random_label, [rLbl UTF8String], sizeof(au->synth.random_label) - 1);
                }
            }
            pthread_mutex_unlock(&au->lock);
            notify_property(au, kAudioUnitProperty_PresentPreset, kAudioUnitScope_Global, 0);
            return noErr;
        }

        default:
            return kAudioUnitErr_InvalidProperty;
    }
}

static OSStatus hex78_AddPropertyListener(void *self, AudioUnitPropertyID prop,
                                          AudioUnitPropertyListenerProc proc, void *userData) {
    Hexagon78AU *au = (Hexagon78AU *)self;
    if (au->num_listeners < HEX78_MAX_LISTENERS) {
        au->listeners[au->num_listeners].prop_id = prop;
        au->listeners[au->num_listeners].proc = proc;
        au->listeners[au->num_listeners].user_data = userData;
        au->num_listeners++;
    }
    return noErr;
}

static OSStatus hex78_RemovePropertyListenerWithUserData(void *self, AudioUnitPropertyID prop,
                                                         AudioUnitPropertyListenerProc proc, void *userData) {
    Hexagon78AU *au = (Hexagon78AU *)self;
    for (int i = 0; i < au->num_listeners; ++i) {
        if (au->listeners[i].prop_id == prop && au->listeners[i].proc == proc &&
            (userData == NULL || au->listeners[i].user_data == userData)) {
            au->listeners[i] = au->listeners[au->num_listeners - 1];
            au->num_listeners--;
            i--;
        }
    }
    return noErr;
}

static OSStatus hex78_RemovePropertyListener(void *self, AudioUnitPropertyID prop,
                                             AudioUnitPropertyListenerProc proc) {
    return hex78_RemovePropertyListenerWithUserData(self, prop, proc, NULL);
}

static OSStatus hex78_AddRenderNotify(void *self, AURenderCallback inProc, void *inProcUserData) {
    Hexagon78AU *au = (Hexagon78AU *)self;
    if (!inProc) return kAudioUnitErr_InvalidParameter;
    if (au->num_render_notifies < HEX78_MAX_LISTENERS) {
        au->render_notifies[au->num_render_notifies].proc = inProc;
        au->render_notifies[au->num_render_notifies].user_data = inProcUserData;
        au->num_render_notifies++;
    }
    return noErr;
}

static OSStatus hex78_RemoveRenderNotify(void *self, AURenderCallback inProc, void *inProcUserData) {
    Hexagon78AU *au = (Hexagon78AU *)self;
    for (int i = 0; i < au->num_render_notifies; ++i) {
        if (au->render_notifies[i].proc == inProc &&
            (inProcUserData == NULL || au->render_notifies[i].user_data == inProcUserData)) {
            au->render_notifies[i] = au->render_notifies[au->num_render_notifies - 1];
            au->num_render_notifies--;
            i--;
        }
    }
    return noErr;
}

static OSStatus hex78_GetParameter(void *self, AudioUnitParameterID inID, AudioUnitScope inScope,
                                   AudioUnitElement inElement, AudioUnitParameterValue *outValue) {
    if (inScope != kAudioUnitScope_Global) return kAudioUnitErr_InvalidScope;
    if (inElement != 0) return kAudioUnitErr_InvalidElement;
    if (inID >= P_COUNT || !outValue) return kAudioUnitErr_InvalidParameter;
    Hexagon78AU *au = (Hexagon78AU *)self;
    *outValue = au->synth.params[inID];
    return noErr;
}

static OSStatus hex78_SetParameter(void *self, AudioUnitParameterID inID, AudioUnitScope inScope,
                                   AudioUnitElement inElement, AudioUnitParameterValue inValue,
                                   UInt32 inBufferOffsetInFrames) {
    (void)inBufferOffsetInFrames;
    if (inScope != kAudioUnitScope_Global) return kAudioUnitErr_InvalidScope;
    if (inElement != 0) return kAudioUnitErr_InvalidElement;
    if (inID >= P_COUNT) return kAudioUnitErr_InvalidParameter;
    Hexagon78AU *au = (Hexagon78AU *)self;
    pthread_mutex_lock(&au->lock);
    boc_synth_set_param(&au->synth, (boc_param_id_t)inID, inValue);
    pthread_mutex_unlock(&au->lock);
    return noErr;
}

static OSStatus hex78_ScheduleParameters(void *self, const AudioUnitParameterEvent *inParameterEvent, UInt32 inNumParamEvents) {
    for (UInt32 i = 0; i < inNumParamEvents; ++i) {
        if (inParameterEvent[i].eventType == kParameterEvent_Immediate) {
            hex78_SetParameter(self, inParameterEvent[i].parameter, inParameterEvent[i].scope,
                               inParameterEvent[i].element, inParameterEvent[i].eventValues.immediate.value, 0);
        }
    }
    return noErr;
}

static OSStatus hex78_MIDIEvent(void *self, UInt32 inStatus, UInt32 inData1, UInt32 inData2, UInt32 inOffsetSampleFrame) {
    (void)inOffsetSampleFrame;
    Hexagon78AU *au = (Hexagon78AU *)self;
    UInt32 st = inStatus & 0xF0u;
    pthread_mutex_lock(&au->lock);
    if (st == 0x90u && inData2 > 0u) {
        boc_synth_note_on(&au->synth, (int)(inData1 & 0x7Fu), (float)(inData2 & 0x7Fu) * (1.0f / 127.0f));
    } else if (st == 0x80u || (st == 0x90u && inData2 == 0u)) {
        boc_synth_note_off(&au->synth, (int)(inData1 & 0x7Fu));
    } else if (st == 0xB0u) {
        boc_synth_cc(&au->synth, (int)(inData1 & 0x7Fu), (int)(inData2 & 0x7Fu));
    } else if (st == 0xE0u) {
        int bend14 = ((int)(inData2 & 0x7Fu) << 7) | (int)(inData1 & 0x7Fu);
        boc_synth_pitch_bend(&au->synth, ((float)bend14 - 8192.0f) * (1.0f / 8192.0f));
    } else if (st == 0xC0u) {
        boc_synth_load_preset(&au->synth, (int)(inData1 % BOC_NUM_PRESETS));
    }
    pthread_mutex_unlock(&au->lock);
    return noErr;
}

static OSStatus hex78_SysEx(void *self, const UInt8 *inData, UInt32 inLength) {
    (void)self; (void)inData; (void)inLength;
    return noErr;
}

static OSStatus hex78_StartNote(void *self, MusicDeviceInstrumentID inInstrument, MusicDeviceGroupID inGroupID,
                                NoteInstanceID *outNoteInstanceID, UInt32 inOffsetSampleFrame,
                                const MusicDeviceNoteParams *inParams) {
    (void)inInstrument; (void)inGroupID; (void)inOffsetSampleFrame;
    if (!inParams) return kAudioUnitErr_InvalidParameter;
    int note = (int)floorf(inParams->mPitch + 0.5f);
    if (outNoteInstanceID) *outNoteInstanceID = (NoteInstanceID)note;
    Hexagon78AU *au = (Hexagon78AU *)self;
    pthread_mutex_lock(&au->lock);
    boc_synth_note_on(&au->synth, note, inParams->mVelocity * (1.0f / 127.0f));
    pthread_mutex_unlock(&au->lock);
    return noErr;
}

static OSStatus hex78_StopNote(void *self, MusicDeviceGroupID inGroupID, NoteInstanceID inNoteInstanceID,
                               UInt32 inOffsetSampleFrame) {
    (void)inGroupID; (void)inOffsetSampleFrame;
    Hexagon78AU *au = (Hexagon78AU *)self;
    pthread_mutex_lock(&au->lock);
    boc_synth_note_off(&au->synth, (int)inNoteInstanceID);
    pthread_mutex_unlock(&au->lock);
    return noErr;
}

static OSStatus hex78_Render(void *self, AudioUnitRenderActionFlags *ioActionFlags,
                             const AudioTimeStamp *inTimeStamp, UInt32 inOutputBusNumber,
                             UInt32 inNumberFrames, AudioBufferList *ioData) {
    (void)ioActionFlags; (void)inTimeStamp;
    Hexagon78AU *au = (Hexagon78AU *)self;
    if (!au->initialized) return kAudioUnitErr_Uninitialized;
    if (inOutputBusNumber != 0) return kAudioUnitErr_InvalidElement;
    if (inNumberFrames > au->max_frames) return kAudioUnitErr_TooManyFramesToProcess;
    if (!ioData || ioData->mNumberBuffers < 2) return kAudioUnitErr_InvalidParameter;

    float *bl = (float *)ioData->mBuffers[0].mData;
    float *br = (float *)ioData->mBuffers[1].mData;
    if (!bl || !br) {
        ensure_out_buffers(au, inNumberFrames);
        bl = au->out_l;
        br = au->out_r;
        ioData->mBuffers[0].mData = bl;
        ioData->mBuffers[1].mData = br;
    }
    ioData->mBuffers[0].mDataByteSize = inNumberFrames * sizeof(float);
    ioData->mBuffers[1].mDataByteSize = inNumberFrames * sizeof(float);

    AudioUnitRenderActionFlags flags = ioActionFlags ? *ioActionFlags : 0;
    if (au->num_render_notifies > 0) {
        AudioUnitRenderActionFlags preFlags = flags | kAudioUnitRenderAction_PreRender;
        for (int i = 0; i < au->num_render_notifies; ++i) {
            au->render_notifies[i].proc(au->render_notifies[i].user_data, &preFlags,
                                        inTimeStamp, inOutputBusNumber, inNumberFrames, ioData);
        }
    }

    pthread_mutex_lock(&au->lock);
    render_at_host_sr(au, bl, br, inNumberFrames);
    pthread_mutex_unlock(&au->lock);

    if (au->num_render_notifies > 0) {
        AudioUnitRenderActionFlags postFlags = flags | kAudioUnitRenderAction_PostRender;
        for (int i = 0; i < au->num_render_notifies; ++i) {
            au->render_notifies[i].proc(au->render_notifies[i].user_data, &postFlags,
                                        inTimeStamp, inOutputBusNumber, inNumberFrames, ioData);
        }
    }
    return noErr;
}

static AudioComponentMethod hex78_Lookup(SInt16 selector) {
    switch (selector) {
        case kAudioUnitInitializeSelect:             return (AudioComponentMethod)hex78_Initialize;
        case kAudioUnitUninitializeSelect:           return (AudioComponentMethod)hex78_Uninitialize;
        case kAudioUnitGetPropertyInfoSelect:        return (AudioComponentMethod)hex78_GetPropertyInfo;
        case kAudioUnitGetPropertySelect:            return (AudioComponentMethod)hex78_GetProperty;
        case kAudioUnitSetPropertySelect:            return (AudioComponentMethod)hex78_SetProperty;
        case kAudioUnitAddPropertyListenerSelect:    return (AudioComponentMethod)hex78_AddPropertyListener;
        case kAudioUnitRemovePropertyListenerSelect: return (AudioComponentMethod)hex78_RemovePropertyListener;
        case kAudioUnitRemovePropertyListenerWithUserDataSelect:
                                                     return (AudioComponentMethod)hex78_RemovePropertyListenerWithUserData;
        case kAudioUnitAddRenderNotifySelect:        return (AudioComponentMethod)hex78_AddRenderNotify;
        case kAudioUnitRemoveRenderNotifySelect:     return (AudioComponentMethod)hex78_RemoveRenderNotify;
        case kAudioUnitGetParameterSelect:           return (AudioComponentMethod)hex78_GetParameter;
        case kAudioUnitSetParameterSelect:           return (AudioComponentMethod)hex78_SetParameter;
        case kAudioUnitScheduleParametersSelect:     return (AudioComponentMethod)hex78_ScheduleParameters;
        case kAudioUnitRenderSelect:                 return (AudioComponentMethod)hex78_Render;
        case kAudioUnitResetSelect:                  return (AudioComponentMethod)hex78_Reset;
        case kMusicDeviceMIDIEventSelect:            return (AudioComponentMethod)hex78_MIDIEvent;
        case kMusicDeviceSysExSelect:                return (AudioComponentMethod)hex78_SysEx;
        case kMusicDeviceStartNoteSelect:            return (AudioComponentMethod)hex78_StartNote;
        case kMusicDeviceStopNoteSelect:             return (AudioComponentMethod)hex78_StopNote;
        default: return NULL;
    }
}

static OSStatus hex78_Open(void *self, AudioComponentInstance inInstance) {
    Hexagon78AU *au = (Hexagon78AU *)self;
    au->comp_inst = inInstance;
    return noErr;
}

static OSStatus hex78_Close(void *self) {
    Hexagon78AU *au = (Hexagon78AU *)self;
    if (au) {
        free(au->out_l);
        free(au->out_r);
        pthread_mutex_destroy(&au->lock);
        free(au);
    }
    return noErr;
}

__attribute__((visibility("default")))
void *Hexagon78AUFactory(const AudioComponentDescription *inDesc) {
    (void)inDesc;
    Hexagon78AU *au = (Hexagon78AU *)calloc(1, sizeof(Hexagon78AU));
    if (!au) return NULL;

    au->iface.Open   = hex78_Open;
    au->iface.Close  = hex78_Close;
    au->iface.Lookup = hex78_Lookup;

    pthread_mutex_init(&au->lock, NULL);
    boc_synth_init(&au->synth);
    fm1_lcd_init(&au->lcd);

    au->sample_rate = 44100.0;
    au->max_frames  = 4096;
    au->out_fmt.mSampleRate       = 44100.0;
    au->out_fmt.mFormatID         = kAudioFormatLinearPCM;
    au->out_fmt.mFormatFlags      = kAudioFormatFlagIsFloat | kAudioFormatFlagIsPacked | kAudioFormatFlagIsNonInterleaved;
    au->out_fmt.mBytesPerPacket   = sizeof(float);
    au->out_fmt.mFramesPerPacket  = 1;
    au->out_fmt.mBytesPerFrame    = sizeof(float);
    au->out_fmt.mChannelsPerFrame = 2;
    au->out_fmt.mBitsPerChannel   = 32;

    return &au->iface;
}

/* ==================== Native Retro NFB Cocoa UI for Logic Pro ==================== */

@interface Hexagon78AUView : NSView {
    Hexagon78AU  *_au;
    AudioUnit     _unit;
    uint32_t      _rgba[FM1_LCD_W * FM1_LCD_H];
    NSTimer      *_timer;
    NSPopUpButton *_presetMenu;
    int           _dragEnc;
    NSPoint       _lastPt;
    int           _mouseKey;
    int           _keyPressed[27];
    int           _brakeDown;
}
- (instancetype)initWithAudioUnit:(AudioUnit)unit instance:(Hexagon78AU *)au;
@end

@implementation Hexagon78AUView

- (instancetype)initWithAudioUnit:(AudioUnit)unit instance:(Hexagon78AU *)au {
    self = [super initWithFrame:NSMakeRect(0, 0, 820, 560)];
    if (self) {
        _unit = unit;
        _au   = au;
        _dragEnc  = -1;
        _mouseKey = -1;
        memset(_keyPressed, 0, sizeof(_keyPressed));

        /* Preset dropdown */
        _presetMenu = [[NSPopUpButton alloc] initWithFrame:NSMakeRect(16, 488, 186, 26) pullsDown:NO];
        for (int i = 0; i < BOC_NUM_PRESETS; ++i) {
            [_presetMenu addItemWithTitle:[NSString stringWithUTF8String:g_boc_presets[i].name]];
        }
        [_presetMenu setTarget:self]; [_presetMenu setAction:@selector(onPresetSelect:)];
        [self addSubview:_presetMenu];

        NSButton *prevP = [[NSButton alloc] initWithFrame:NSMakeRect(16, 456, 90, 24)];
        [prevP setTitle:@"◀ PREV"]; [prevP setBezelStyle:NSBezelStyleRounded];
        [prevP setTarget:self]; [prevP setAction:@selector(onPrevPreset:)];
        [self addSubview:prevP];

        NSButton *nextP = [[NSButton alloc] initWithFrame:NSMakeRect(112, 456, 90, 24)];
        [nextP setTitle:@"NEXT ▶"]; [nextP setBezelStyle:NSBezelStyleRounded];
        [nextP setTarget:self]; [nextP setAction:@selector(onNextPreset:)];
        [self addSubview:nextP];

        NSButton *rndB = [[NSButton alloc] initWithFrame:NSMakeRect(16, 412, 186, 30)];
        [rndB setTitle:@"✦ SEQ: MUSICAL RANDOM"]; [rndB setBezelStyle:NSBezelStyleRounded];
        [rndB setTarget:self]; [rndB setAction:@selector(onRandom:)];
        [self addSubview:rndB];

        NSButton *rstB = [[NSButton alloc] initWithFrame:NSMakeRect(16, 376, 90, 24)];
        [rstB setTitle:@"↺ RESET"]; [rstB setBezelStyle:NSBezelStyleRounded];
        [rstB setTarget:self]; [rstB setAction:@selector(onReload:)];
        [self addSubview:rstB];

        NSButton *postB = [[NSButton alloc] initWithFrame:NSMakeRect(112, 376, 90, 24)];
        [postB setTitle:@"POST/PRE"]; [postB setBezelStyle:NSBezelStyleRounded];
        [postB setTarget:self]; [postB setAction:@selector(onTogglePost:)];
        [self addSubview:postB];

        NSButton *octDn = [[NSButton alloc] initWithFrame:NSMakeRect(16, 342, 90, 24)];
        [octDn setTitle:@"OCT -"]; [octDn setBezelStyle:NSBezelStyleRounded];
        [octDn setTarget:self]; [octDn setAction:@selector(onOctDn:)];
        [self addSubview:octDn];

        NSButton *octUp = [[NSButton alloc] initWithFrame:NSMakeRect(112, 342, 90, 24)];
        [octUp setTitle:@"OCT +"]; [octUp setBezelStyle:NSBezelStyleRounded];
        [octUp setTarget:self]; [octUp setAction:@selector(onOctUp:)];
        [self addSubview:octUp];

        /* Right side: 8 Bank Quick-Jump Buttons + Tape Brake */
        const char *bLbls[8] = {"A:MHTR","B:GEOG","C:CAMP","D:HARV","E:EPS","F:ANLG","G:ACOU","H:VHS"};
        for (int b = 0; b < 8; ++b) {
            int col = b & 1, row = b >> 1;
            NSButton *bb = [[NSButton alloc] initWithFrame:NSMakeRect(618 + col * 95, 488 - row * 30, 90, 24)];
            [bb setTitle:[NSString stringWithUTF8String:bLbls[b]]];
            [bb setBezelStyle:NSBezelStyleRounded];
            [bb setTag:b]; [bb setTarget:self]; [bb setAction:@selector(onBank:)];
            [self addSubview:bb];
        }

        NSButton *brakeB = [[NSButton alloc] initWithFrame:NSMakeRect(618, 354, 185, 30)];
        [brakeB setTitle:@"▼ TAPE MOTOR BRAKE"]; [brakeB setBezelStyle:NSBezelStyleRounded];
        [brakeB setTarget:self]; [brakeB setAction:@selector(onToggleBrake:)];
        [self addSubview:brakeB];

        _timer = [NSTimer scheduledTimerWithTimeInterval:(1.0 / 25.0)
                                                  target:self
                                                selector:@selector(onTick:)
                                                userInfo:nil
                                                 repeats:YES];
    }
    return self;
}

- (void)dealloc {
    [_timer invalidate];
    _timer = nil;
}

- (void)removeFromSuperview {
    [_timer invalidate];
    _timer = nil;
    [super removeFromSuperview];
}

- (NSRect)lcdRect { return NSMakeRect(270, 274, 280, 280); }
- (NSRect)secRect:(int)i { return NSMakeRect(26 + i * 97, 236, 90, 24); }
- (NSRect)encRect:(int)i { return NSMakeRect(130 + i * 150, 148, 108, 76); }
- (NSRect)keyRect:(int)i { return NSMakeRect(20 + i * 28.8, 22, 27.0, 110); }

- (void)onTick:(NSTimer *)t {
    (void)t;
    if (!_au) return;
    pthread_mutex_lock(&_au->lock);
    fm1_lcd_render(&_au->lcd, &_au->synth, 1.0f / 25.0f);
    fm1_lcd_to_rgba8888(&_au->lcd, _rgba);
    int cur = _au->synth.current_preset;
    pthread_mutex_unlock(&_au->lock);
    if ([_presetMenu indexOfSelectedItem] != cur) [_presetMenu selectItemAtIndex:cur];
    [self setNeedsDisplay:YES];
}

- (void)drawRect:(NSRect)dirtyRect {
    (void)dirtyRect;
    [[NSColor colorWithCalibratedRed:0.12 green:0.11 blue:0.10 alpha:1.0] setFill];
    NSRectFill(self.bounds);

    /* NFB Orange & Turquoise top stripe */
    [[NSColor colorWithCalibratedRed:0.93 green:0.45 blue:0.17 alpha:1.0] setFill];
    NSRectFill(NSMakeRect(0, self.bounds.size.height - 6, self.bounds.size.width, 6));
    [[NSColor colorWithCalibratedRed:0.32 green:0.70 blue:0.67 alpha:1.0] setFill];
    NSRectFill(NSMakeRect(0, self.bounds.size.height - 10, self.bounds.size.width, 4));

    NSDictionary *tAttr = @{
        NSFontAttributeName: [NSFont fontWithName:@"Menlo-Bold" size:12] ?: [NSFont boldSystemFontOfSize:12],
        NSForegroundColorAttributeName: [NSColor colorWithCalibratedRed:0.95 green:0.91 blue:0.82 alpha:1.0]
    };
    [@"HEXAGON-78  //  BOARDS OF CANADA AU INSTRUMENT" drawAtPoint:NSMakePoint(16, 526) withAttributes:tAttr];

    /* 240x240 LCD Canvas */
    NSRect lr = [self lcdRect];
    [[NSColor blackColor] setFill];
    NSRectFill(NSInsetRect(lr, -6, -6));
    CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
    CGContextRef bmp = CGBitmapContextCreate(_rgba, FM1_LCD_W, FM1_LCD_H, 8, FM1_LCD_W * 4, cs,
                                             kCGImageAlphaPremultipliedLast | kCGBitmapByteOrder32Big);
    CGImageRef img = CGBitmapContextCreateImage(bmp);
    CGContextRef ctx = [[NSGraphicsContext currentContext] CGContext];
    CGContextSetInterpolationQuality(ctx, kCGInterpolationNone);
    CGContextDrawImage(ctx, lr, img);
    CGImageRelease(img); CGContextRelease(bmp); CGColorSpaceRelease(cs);

    if (!_au) return;
    pthread_mutex_lock(&_au->lock);
    int cp = _au->synth.current_page;
    const boc_ui_page_t *pg = &g_boc_ui_pages[cp];

    /* 8 Section Buttons */
    static const char *sNames[8] = {"HOME","EDIT","ENV","LFO","FX","SCL","ARP","GLO"};
    static const int sLo[8] = {0, 2, 7, 9,  11, 16, 17, 18};
    static const int sHi[8] = {1, 6, 8, 10, 15, 16, 17, 19};
    NSDictionary *bAttr = @{
        NSFontAttributeName: [NSFont fontWithName:@"Menlo-Bold" size:10] ?: [NSFont boldSystemFontOfSize:10],
        NSForegroundColorAttributeName: [NSColor colorWithCalibratedRed:0.95 green:0.91 blue:0.82 alpha:1.0]
    };
    for (int s = 0; s < 8; ++s) {
        NSRect r = [self secRect:s];
        BOOL act = (cp >= sLo[s] && cp <= sHi[s]);
        [(act ? [NSColor colorWithCalibratedRed:0.92 green:0.45 blue:0.17 alpha:1.0]
              : [NSColor colorWithCalibratedRed:0.20 green:0.18 blue:0.16 alpha:1.0]) setFill];
        [[NSBezierPath bezierPathWithRoundedRect:r xRadius:4 yRadius:4] fill];
        [[NSString stringWithUTF8String:sNames[s]] drawAtPoint:NSMakePoint(r.origin.x + 28, r.origin.y + 5) withAttributes:bAttr];
    }

    /* 4 Big K1..K4 Knobs */
    NSDictionary *kLbl = @{
        NSFontAttributeName: [NSFont fontWithName:@"Menlo-Bold" size:10] ?: [NSFont boldSystemFontOfSize:10],
        NSForegroundColorAttributeName: [NSColor colorWithCalibratedRed:0.90 green:0.68 blue:0.28 alpha:1.0]
    };
    for (int e = 0; e < BOC_ENCODERS_PAGE; ++e) {
        NSRect er = [self encRect:e];
        boc_param_id_t pid = pg->encoders[e];
        const boc_param_meta_t *m = &g_boc_param_meta[pid];
        float val  = _au->synth.params[pid];
        float norm = boc_clampf((val - m->min_val) / (m->max_val - m->min_val), 0.0f, 1.0f);

        NSRect kb = NSMakeRect(er.origin.x + 28, er.origin.y + 22, 52, 52);
        [[NSColor colorWithCalibratedRed:0.22 green:0.20 blue:0.18 alpha:1.0] setFill];
        [[NSBezierPath bezierPathWithOvalInRect:kb] fill];
        [(pid == P_TAPE_AGE ? [NSColor colorWithCalibratedRed:0.93 green:0.45 blue:0.17 alpha:1.0]
                            : [NSColor colorWithCalibratedRed:0.32 green:0.70 blue:0.67 alpha:1.0]) setStroke];
        NSBezierPath *ring = [NSBezierPath bezierPathWithOvalInRect:NSInsetRect(kb, 2, 2)];
        [ring setLineWidth:2.5]; [ring stroke];

        float rad = (225.0f - norm * 270.0f) * BOC_PI / 180.0f;
        NSPoint c = NSMakePoint(NSMidX(kb), NSMidY(kb));
        NSBezierPath *ptr = [NSBezierPath bezierPath];
        [ptr moveToPoint:c];
        [ptr lineToPoint:NSMakePoint(c.x + cosf(rad) * 20.0f, c.y + sinf(rad) * 20.0f)];
        [ptr setLineWidth:3.0];
        [[NSColor colorWithCalibratedRed:0.96 green:0.92 blue:0.82 alpha:1.0] setStroke];
        [ptr stroke];

        char vb[12];
        boc_format_param_value(pid, val, vb, sizeof(vb));
        NSString *s = [NSString stringWithFormat:@"K%d %s %s", e + 1, m->short_name, vb];
        [s drawAtPoint:NSMakePoint(er.origin.x + 8, er.origin.y + 4) withAttributes:kLbl];
    }

    /* 27 Preview Touch Keys */
    for (int k = 0; k < 27; ++k) {
        NSRect kr = [self keyRect:k];
        int pc = boc_synth_map_key_to_midi(&_au->synth, k) % 12;
        BOOL blk = (pc == 1 || pc == 3 || pc == 6 || pc == 8 || pc == 10);
        if (_keyPressed[k])     [[NSColor colorWithCalibratedRed:0.93 green:0.45 blue:0.17 alpha:1.0] setFill];
        else if (blk)           [[NSColor colorWithCalibratedRed:0.19 green:0.18 blue:0.16 alpha:1.0] setFill];
        else                    [[NSColor colorWithCalibratedRed:0.87 green:0.83 blue:0.74 alpha:1.0] setFill];
        [[NSBezierPath bezierPathWithRoundedRect:kr xRadius:3 yRadius:3] fill];
    }
    pthread_mutex_unlock(&_au->lock);
}

- (void)mouseDown:(NSEvent *)event {
    if (!_au) return;
    NSPoint p = [self convertPoint:[event locationInWindow] fromView:nil];
    static const int sLo[8] = {0, 2, 7, 9,  11, 16, 17, 18};
    static const int sHi[8] = {1, 6, 8, 10, 15, 16, 17, 19};
    for (int s = 0; s < 8; ++s) {
        if (NSPointInRect(p, [self secRect:s])) {
            pthread_mutex_lock(&_au->lock);
            int cp = _au->synth.current_page;
            boc_synth_set_page(&_au->synth, (cp >= sLo[s] && cp < sHi[s]) ? (cp + 1) : sLo[s]);
            pthread_mutex_unlock(&_au->lock);
            return;
        }
    }
    for (int e = 0; e < BOC_ENCODERS_PAGE; ++e) {
        if (NSPointInRect(p, [self encRect:e])) {
            _dragEnc = e; _lastPt = p;
            pthread_mutex_lock(&_au->lock);
            fm1_lcd_notify_encoder(&_au->lcd, e);
            pthread_mutex_unlock(&_au->lock);
            return;
        }
    }
    for (int k = 0; k < 27; ++k) {
        if (NSPointInRect(p, [self keyRect:k])) {
            _mouseKey = k; _keyPressed[k] = 1;
            pthread_mutex_lock(&_au->lock);
            boc_synth_note_on(&_au->synth, boc_synth_map_key_to_midi(&_au->synth, k), 0.85f);
            pthread_mutex_unlock(&_au->lock);
            return;
        }
    }
}

- (void)mouseDragged:(NSEvent *)event {
    if (!_au || _dragEnc < 0) return;
    NSPoint p = [self convertPoint:[event locationInWindow] fromView:nil];
    CGFloat dy = p.y - _lastPt.y;
    if (fabs(dy) >= 2.0) {
        pthread_mutex_lock(&_au->lock);
        boc_synth_encoder_turn(&_au->synth, _dragEnc, dy > 0 ? 1 : -1);
        fm1_lcd_notify_encoder(&_au->lcd, _dragEnc);
        pthread_mutex_unlock(&_au->lock);
        _lastPt = p;
    }
}

- (void)mouseUp:(NSEvent *)event {
    (void)event;
    _dragEnc = -1;
    if (_mouseKey >= 0 && _au) {
        _keyPressed[_mouseKey] = 0;
        pthread_mutex_lock(&_au->lock);
        boc_synth_note_off(&_au->synth, boc_synth_map_key_to_midi(&_au->synth, _mouseKey));
        pthread_mutex_unlock(&_au->lock);
        _mouseKey = -1;
    }
}

- (void)scrollWheel:(NSEvent *)event {
    if (!_au) return;
    NSPoint p = [self convertPoint:[event locationInWindow] fromView:nil];
    for (int e = 0; e < BOC_ENCODERS_PAGE; ++e) {
        if (NSPointInRect(p, [self encRect:e]) && fabs([event scrollingDeltaY]) > 0.2) {
            pthread_mutex_lock(&_au->lock);
            boc_synth_encoder_turn(&_au->synth, e, [event scrollingDeltaY] > 0 ? 1 : -1);
            fm1_lcd_notify_encoder(&_au->lcd, e);
            pthread_mutex_unlock(&_au->lock);
            return;
        }
    }
}

- (void)onPresetSelect:(NSPopUpButton *)s {
    pthread_mutex_lock(&_au->lock);
    boc_synth_load_preset(&_au->synth, (int)[s indexOfSelectedItem]);
    pthread_mutex_unlock(&_au->lock);
}
- (void)onPrevPreset:(id)s { (void)s; pthread_mutex_lock(&_au->lock); boc_synth_load_preset(&_au->synth, _au->synth.current_preset - 1); pthread_mutex_unlock(&_au->lock); }
- (void)onNextPreset:(id)s { (void)s; pthread_mutex_lock(&_au->lock); boc_synth_load_preset(&_au->synth, _au->synth.current_preset + 1); pthread_mutex_unlock(&_au->lock); }
- (void)onBank:(NSButton *)s {
    int b = (int)[s tag];
    pthread_mutex_lock(&_au->lock);
    boc_synth_select_bank(&_au->synth, b);
    fm1_lcd_toast(&_au->lcd, g_boc_bank_names[b]);
    pthread_mutex_unlock(&_au->lock);
}
- (void)onRandom:(id)s {
    (void)s;
    pthread_mutex_lock(&_au->lock);
    const char *lbl = boc_synth_randomize_musical(&_au->synth, (uint32_t)clock());
    fm1_lcd_toast(&_au->lcd, lbl);
    pthread_mutex_unlock(&_au->lock);
}
- (void)onReload:(id)s {
    (void)s;
    pthread_mutex_lock(&_au->lock);
    boc_synth_load_preset(&_au->synth, _au->synth.current_preset);
    fm1_lcd_toast(&_au->lcd, "PRESET RELOADED");
    pthread_mutex_unlock(&_au->lock);
}
- (void)onTogglePost:(id)s {
    (void)s;
    pthread_mutex_lock(&_au->lock);
    float nv = (_au->synth.params[P_TAPE_POST_REV] >= 0.5f) ? 0.0f : 1.0f;
    boc_synth_set_param(&_au->synth, P_TAPE_POST_REV, nv);
    fm1_lcd_toast(&_au->lcd, nv >= 0.5f ? "TAPE: POST-REVERB" : "TAPE: PRE-REVERB");
    pthread_mutex_unlock(&_au->lock);
}
- (void)onOctDn:(id)s { (void)s; pthread_mutex_lock(&_au->lock); if (_au->synth.octave_shift > -2) _au->synth.octave_shift--; pthread_mutex_unlock(&_au->lock); }
- (void)onOctUp:(id)s { (void)s; pthread_mutex_lock(&_au->lock); if (_au->synth.octave_shift <  2) _au->synth.octave_shift++; pthread_mutex_unlock(&_au->lock); }
- (void)onToggleBrake:(NSButton *)s {
    _brakeDown = !_brakeDown;
    pthread_mutex_lock(&_au->lock);
    _au->synth.tape_brake_held = _brakeDown;
    if (_brakeDown) fm1_lcd_toast(&_au->lcd, "TAPE MOTOR BRAKE!");
    pthread_mutex_unlock(&_au->lock);
    [s setTitle:(_brakeDown ? @"■ RELEASE BRAKE" : @"▼ TAPE MOTOR BRAKE")];
}

@end

@interface Hexagon78CocoaViewFactory : NSObject <AUCocoaUIBase>
@end

@implementation Hexagon78CocoaViewFactory

- (unsigned)interfaceVersion { return 0; }

- (NSString *)description { return @"Hexagon-78 Boards of Canada Polysynth"; }

- (NSView *)uiViewForAudioUnit:(AudioUnit)inAudioUnit withSize:(NSSize)inPreferredSize {
    (void)inPreferredSize;
    void *ptr = NULL;
    UInt32 sz = sizeof(ptr);
    if (AudioUnitGetProperty(inAudioUnit, HEX78_PROP_INSTANCE_PTR, kAudioUnitScope_Global, 0, &ptr, &sz) != noErr || !ptr) {
        return nil;
    }
    return [[Hexagon78AUView alloc] initWithAudioUnit:inAudioUnit instance:(Hexagon78AU *)ptr];
}

@end
