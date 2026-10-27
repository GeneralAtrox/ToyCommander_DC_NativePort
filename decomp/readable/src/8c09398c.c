#include "game.h"

/* Evaluates a degree-12 polynomial in x (Horner's rule in x*x) using the
   coefficient table that follows g_strImageDecodeNoName+0x20, then returns x times it. */
f32 fn_8c09398c(f32 param_fr4)
{
    const f32 *coeffs = (const f32 *)((const u8 *)g_strImageDecodeNoName + 0x20);
    f32 x = param_fr4;
    f32 xSquared = x * x;
    f32 poly = coeffs[0];
    s32 coeffIndex;

    for (coeffIndex = 1; coeffIndex <= 6; coeffIndex++) {
        poly = sh4_fmac(xSquared, poly, coeffs[coeffIndex]);
    }
    return x * poly;
}
