#ifndef FM1_LCD_HEADER_H
#define FM1_LCD_HEADER_H

#include <stdint.h>
#include "../dsp/boc_synth.h"

/* Real M-VAVE FM-1 ST7789V square IPS display resolution (240x240 RGB565!) */
#define FM1_LCD_W 240
#define FM1_LCD_H 240

typedef struct {
    uint16_t fb[FM1_LCD_W * FM1_LCD_H]; /* 112.5 KB RGB565 in FM-1 .pool */
    float    reel_angle;
    int      selected_enc;
    int      highlight_frames;
    int      cpu_pct;                   /* Optional FM-1 audio ISR CPU % */
    int      batt_pct;                  /* Optional FM-1 battery % */
    char     toast[32];                 /* Instant on-screen feedback banner */
    int      toast_frames;
} fm1_lcd_t;

void fm1_lcd_init(fm1_lcd_t *lcd);
void fm1_lcd_notify_encoder(fm1_lcd_t *lcd, int enc_idx);
void fm1_lcd_toast(fm1_lcd_t *lcd, const char *msg);
void fm1_lcd_render(fm1_lcd_t *lcd, const boc_synth_t *s, float dt_sec);
void fm1_lcd_to_rgba8888(const fm1_lcd_t *lcd, uint32_t *rgba_out);

#endif /* FM1_LCD_HEADER_H */
