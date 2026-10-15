#include "game.h"

/* Clears the sign bit of a float. Works on the bits, so a denormal stays a denormal and -0.0 becomes +0.0. */
static f32 abs_f32_bits(f32 value)
{
    union {
        f32 f;
        u32 u;
    } bits;

    bits.f = value;
    bits.u &= 0x7fffffffu;
    return bits.f;
}

/* Takes the absolute value of all 16 floats in the bank selected by FPSCR.FR, then flips back to the original bank. */
void Xmtrx_Abs(void)
{
    int reg;

    sh4_frchg();
    for (reg = 0; reg < 16; reg++) {
        sh4_set_fr(reg, abs_f32_bits(sh4_fr(reg)));
    }
    sh4_frchg();
}
