#include "game.h"

/* Loads three floats from param_r4, subtracts them from the back-bank values
   xf12..xf14 (reversed order) and stores the results to the front bank fr0..fr6. */
void Xmtrx_SubTranslation(const Vec3 *v)
{
    s32 param_r4 = (s32)(uintptr_t)v;
    f32 *src;
    f32 in_a;
    f32 in_b;
    f32 in_c;
    f32 bank_a;
    f32 bank_b;
    f32 bank_c;
    f32 bank_d;

    src = (f32 *)(uintptr_t)(u32)param_r4;
    in_a = src[0];
    in_b = src[1];
    in_c = src[2];

    sh4_fschg();
    bank_a = sh4_xf(12);
    bank_b = sh4_xf(13);
    bank_c = sh4_xf(14);
    bank_d = sh4_xf(15);
    sh4_fschg();
    bank_a = bank_a - in_c;
    bank_b = bank_b - in_b;
    bank_c = bank_c - in_a;
    sh4_fschg();
    sh4_set_xf(12, bank_a);
    sh4_set_xf(13, bank_b);
    sh4_set_xf(14, bank_c);
    sh4_set_xf(15, bank_d);
    sh4_fschg();

    sh4_set_fr(0, bank_a);
    sh4_set_fr(1, bank_b);
    sh4_set_fr(2, bank_c);
    sh4_set_fr(3, bank_d);
    sh4_set_fr(4, in_a);
    sh4_set_fr(5, in_b);
    sh4_set_fr(6, in_c);
}
