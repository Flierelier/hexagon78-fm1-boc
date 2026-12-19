#ifndef BOC_FX_H
#define BOC_FX_H

#include "boc_math.h"
#include "boc_params.h"

/* Power-of-2 Q15 FX buffers -> ZERO integer modulo divisions on AC791N!
 *   Chorus: 2048 stereo int16  =   8 KB
 *   Delay:  32768 stereo int16 = 128 KB (~0.74 s stereo)
 *   Reverb: Power-of-2 stereo tank int16 = 40 KB (ZERO '%' divisions!)
 *   Tape:   2048 stereo int16  =   8 KB
 *   TOTAL FX RAM: ~185 KB (fits effortlessly inside FM-1's 360 KB .pool!)
 */
#define BOC_CHORUS_BUF_SIZE  2048
#define BOC_DELAY_BUF_SIZE   32768
#define BOC_TAPE_BUF_SIZE    2048

/* Power-of-2 ring buffer sizes for Dattorro-inspired stereo tank (bitmask indexing = 1 cycle!) */
#define BOC_REV_AP1_SZ   256
#define BOC_REV_AP2_SZ   128
#define BOC_REV_AP3_SZ   512
#define BOC_REV_AP4_SZ   512
#define BOC_REV_L_AP1_SZ 1024
#define BOC_REV_L_D1_SZ  4096
#define BOC_REV_L_AP2_SZ 2048
#define BOC_REV_L_D2_SZ  4096
#define BOC_REV_R_AP1_SZ 1024
#define BOC_REV_R_D1_SZ  4096
#define BOC_REV_R_AP2_SZ 4096
#define BOC_REV_R_D2_SZ  4096

typedef struct {
    /* 1. Vintage Mod FX */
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

    /* 3. 5-Mode Delay */
    int16_t dly_l[BOC_DELAY_BUF_SIZE];
    int16_t dly_r[BOC_DELAY_BUF_SIZE];
    int     dly_w;
    float   dly_fb_lp_l, dly_fb_lp_r;
    float   dly_fb_hp_l, dly_fb_hp_r;
    float   dly_wow_phase;
    float   rev_grain_pos[2];
    float   rev_grain_read[2];

    /* 4. Dark Vintage Hall Reverb (100% power-of-2 bitmask -> ZERO modulo!) */
    int16_t ap1[BOC_REV_AP1_SZ], ap2[BOC_REV_AP2_SZ], ap3[BOC_REV_AP3_SZ], ap4[BOC_REV_AP4_SZ];
    int     ap1_i, ap2_i, ap3_i, ap4_i;
    int16_t l_ap1[BOC_REV_L_AP1_SZ], l_d1[BOC_REV_L_D1_SZ], l_ap2[BOC_REV_L_AP2_SZ], l_d2[BOC_REV_L_D2_SZ];
    int16_t r_ap1[BOC_REV_R_AP1_SZ], r_d1[BOC_REV_R_D1_SZ], r_ap2[BOC_REV_R_AP2_SZ], r_d2[BOC_REV_R_D2_SZ];
    int     l_ap1_i, l_d1_i, l_ap2_i, l_d2_i;
    int     r_ap1_i, r_d1_i, r_ap2_i, r_d2_i;
    float   rev_lp_l, rev_lp_r;
    float   rev_tank_l, rev_tank_r;
    float   rev_mod_phase;

    /* 5. Master Cassette / VHS Tape Machine + Tape Motor Brake + Media EQ */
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
    float   brake_delay;      /* Smoothly grows when PLAY Tape Brake is held! */
    float   brake_vel;        /* 0.0 = normal speed, -> 1.0 = motor stopping */

    float bump_lp_l, bump_lp_r;
    float bump_hp_l, bump_hp_r;
    float oxide_lp_l, oxide_lp_r;
    float oxide_lp2_l, oxide_lp2_r;
    float media_hp_l, media_hp_r;
    float media_lp_l, media_lp_r;
    float tape_env;

    boc_dcblock_t dc_l, dc_r;

    float current_tape_speed;
    float current_dropout;
    boc_rng_t rng;
} boc_fx_t;

void boc_fx_init(boc_fx_t *fx);
void boc_fx_process_block(boc_fx_t *fx,
                          const float *params,
                          int tape_brake_held,
                          float *buf_l,
                          float *buf_r,
                          int num_samples);

#endif /* BOC_FX_H */
