#ifndef BOC_FX_H
#define BOC_FX_H

#include "boc_math.h"
#include "boc_params.h"

/* Compact Q15 (16-bit CD quality) FX buffers sized for real M-VAVE FM-1 SRAM!
 *   Chorus: 2048 stereo int16  =   8 KB
 *   Delay:  32768 stereo int16 = 128 KB (~0.74 s stereo tape/BBD/rev/half/shim)
 *   Reverb: Dattorro tank i16  =  38 KB
 *   Tape:   2048 stereo int16  =   8 KB
 *   TOTAL FX RAM: ~183 KB (fits effortlessly inside FM-1's 360 KB .pool!)
 */
#define BOC_CHORUS_BUF_SIZE  2048
#define BOC_DELAY_BUF_SIZE   32768
#define BOC_TAPE_BUF_SIZE    2048

#define BOC_REV_AP1   142
#define BOC_REV_AP2   107
#define BOC_REV_AP3   379
#define BOC_REV_AP4   277
#define BOC_REV_L_AP1 672
#define BOC_REV_L_D1  4453
#define BOC_REV_L_AP2 1800
#define BOC_REV_L_D2  3720
#define BOC_REV_R_AP1 908
#define BOC_REV_R_D1  4217
#define BOC_REV_R_AP2 2656
#define BOC_REV_R_D2  3163

typedef struct {
    /* 1. Vintage Mod FX: Juno Chorus / 4-Stage Small Stone Phaser / Solina Ensemble */
    int16_t chorus_l[BOC_CHORUS_BUF_SIZE];
    int16_t chorus_r[BOC_CHORUS_BUF_SIZE];
    int     chorus_w;
    float   chorus_lfo1;
    float   chorus_lfo2;
    float   chorus_lp_l, chorus_lp_r;
    float   ph_ap_l[4];
    float   ph_ap_r[4];
    float   ph_fb_l, ph_fb_r;

    /* 2. Early-Sampler / VHS Lo-Fi Degrader */
    float lofi_hold_l, lofi_hold_r;
    float lofi_phase;
    float lofi_lp_l, lofi_lp_r;

    /* 3. 5-Mode Delay (Tape / BBD / Reverse / Half-Speed / Octave Shimmer) */
    int16_t dly_l[BOC_DELAY_BUF_SIZE];
    int16_t dly_r[BOC_DELAY_BUF_SIZE];
    int     dly_w;
    float   dly_fb_lp_l, dly_fb_lp_r;
    float   dly_fb_hp_l, dly_fb_hp_r;
    float   dly_wow_phase;
    float   rev_grain_pos[2];
    float   rev_grain_read[2];

    /* 4. Dark Vintage Hall / Spring Reverb (Q15 delay lines, float internal processing) */
    int16_t ap1[BOC_REV_AP1], ap2[BOC_REV_AP2], ap3[BOC_REV_AP3], ap4[BOC_REV_AP4];
    int     ap1_i, ap2_i, ap3_i, ap4_i;
    int16_t l_ap1[BOC_REV_L_AP1], l_d1[BOC_REV_L_D1], l_ap2[BOC_REV_L_AP2], l_d2[BOC_REV_L_D2];
    int16_t r_ap1[BOC_REV_R_AP1], r_d1[BOC_REV_R_D1], r_ap2[BOC_REV_R_AP2], r_d2[BOC_REV_R_D2];
    int     l_ap1_i, l_d1_i, l_ap2_i, l_d2_i;
    int     r_ap1_i, r_d1_i, r_ap2_i, r_d2_i;
    float   rev_lp_l, rev_lp_r;
    float   rev_tank_l, rev_tank_r;
    float   rev_mod_phase;

    /* 5. Master Cassette / VHS Tape Machine */
    int16_t tape_l[BOC_TAPE_BUF_SIZE];
    int16_t tape_r[BOC_TAPE_BUF_SIZE];
    int     tape_w;
    float   wow_phase1;
    float   wow_phase2;
    float   flutter_phase;
    float   wow_walk;
    float   flutter_walk;
    float   azimuth_phase;
    float   dropout_gain;
    float   dropout_target;
    int     dropout_timer;

    float bump_lp_l, bump_lp_r;
    float bump_hp_l, bump_hp_r;
    float oxide_lp_l, oxide_lp_r;
    float oxide_lp2_l, oxide_lp2_r;
    float tape_env;

    boc_dcblock_t dc_l, dc_r;

    /* Telemetry for FM-1 LCD */
    float current_tape_speed;
    float current_dropout;
    boc_rng_t rng;
} boc_fx_t;

void boc_fx_init(boc_fx_t *fx);
void boc_fx_process_block(boc_fx_t *fx,
                          const float *params,
                          float *buf_l,
                          float *buf_r,
                          int num_samples);

#endif /* BOC_FX_H */
