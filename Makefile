CC      = clang
CFLAGS  = -O3 -std=c99 -Wall -Wextra -Wno-unused-parameter -Wno-initializer-overrides -Isrc
OBJCFL  = -O3 -Wall -Wextra -Wno-unused-parameter -Wno-initializer-overrides -Isrc -fobjc-arc
LDFLAGS = -lm

DSP_SRCS = src/dsp/boc_math.c \
           src/dsp/boc_voice.c \
           src/dsp/boc_texture.c \
           src/dsp/boc_fx.c \
           src/dsp/boc_presets.c \
           src/dsp/boc_synth.c

UI_SRCS  = src/ui/fm1_lcd.c

.PHONY: all clean demo sim au install-au

all: boc_demo_render boc_fm1_sim au

boc_demo_render: $(DSP_SRCS) $(UI_SRCS) src/platform_mac/boc_demo_render.c
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

boc_fm1_sim: $(DSP_SRCS) $(UI_SRCS) src/platform_mac/boc_fm1_sim.m
	$(CC) $(OBJCFL) -o $@ $^ -framework Cocoa -framework AudioToolbox -framework CoreMIDI -lm

AU_BUNDLE = build_au/Hexagon78.component
au: $(AU_BUNDLE)/Contents/MacOS/Hexagon78

$(AU_BUNDLE)/Contents/MacOS/Hexagon78: $(DSP_SRCS) $(UI_SRCS) src/platform_au/Hexagon78AU.m src/platform_au/Info.plist
	mkdir -p $(AU_BUNDLE)/Contents/MacOS
	cp src/platform_au/Info.plist $(AU_BUNDLE)/Contents/Info.plist
	printf 'BNDL????' > $(AU_BUNDLE)/Contents/PkgInfo
	$(CC) $(OBJCFL) -arch arm64 -arch x86_64 -bundle -o $@ $(DSP_SRCS) $(UI_SRCS) src/platform_au/Hexagon78AU.m \
		-framework Cocoa -framework AudioToolbox -framework CoreAudio -framework CoreFoundation -lm
	codesign --force --sign - $(AU_BUNDLE)

install-au: au
	mkdir -p "$(HOME)/Library/Audio/Plug-Ins/Components"
	rm -rf "$(HOME)/Library/Audio/Plug-Ins/Components/Hexagon78.component"
	cp -R $(AU_BUNDLE) "$(HOME)/Library/Audio/Plug-Ins/Components/Hexagon78.component"
	killall -9 AudioComponentRegistrar 2>/dev/null || true

demo: boc_demo_render
	./boc_demo_render

sim: boc_fm1_sim
	./boc_fm1_sim

clean:
	rm -rf boc_demo_render boc_fm1_sim build_au
