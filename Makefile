CC      = clang
CFLAGS  = -O3 -std=c99 -Wall -Wextra -Wno-unused-parameter -Wno-initializer-overrides -Isrc
OBJCFL  = -O3 -Wall -Wextra -Wno-unused-parameter -Wno-initializer-overrides -Isrc -fobjc-arc
LDFLAGS = -lm

DSP_SRCS = src/dsp/boc_math.c \
           src/dsp/boc_voice.c \
           src/dsp/boc_drums.c \
           src/dsp/boc_texture.c \
           src/dsp/boc_fx.c \
           src/dsp/boc_presets.c \
           src/dsp/boc_synth.c

UI_SRCS  = src/ui/fm1_lcd.c

.PHONY: all clean demo sim

all: boc_demo_render boc_fm1_sim

boc_demo_render: $(DSP_SRCS) $(UI_SRCS) src/platform_mac/boc_demo_render.c
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

boc_fm1_sim: $(DSP_SRCS) $(UI_SRCS) src/platform_mac/boc_fm1_sim.m
	$(CC) $(OBJCFL) -o $@ $^ -framework Cocoa -framework AudioToolbox -framework CoreMIDI -lm

demo: boc_demo_render
	./boc_demo_render

sim: boc_fm1_sim
	./boc_fm1_sim

clean:
	rm -f boc_demo_render boc_fm1_sim
