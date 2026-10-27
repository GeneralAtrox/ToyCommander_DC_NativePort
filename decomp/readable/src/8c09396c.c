#include "game.h"

/* Evaluates a degree-12 polynomial in x*x by Horner's rule, with the coefficients
   taken from the table that starts 4 bytes into g_strImageDecodeNoName. */
f32 fn_8c09396c(f32 param_fr4)
{
    const f32 *coeffs = (const f32 *)((const u8 *)g_strImageDecodeNoName + 4);
    f32 squared = param_fr4 * param_fr4;
    f32 acc = coeffs[0];
    s32 i;

    for (i = 0; i < 6; i++) {
        acc = sh4_fmac(squared, acc, coeffs[i + 1]);
    }
    return acc;
}
