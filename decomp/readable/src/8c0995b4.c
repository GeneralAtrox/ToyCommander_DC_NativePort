#include "game.h"

/* Returns x times a degree-5 polynomial in x*x, evaluated by Horner's rule.
   The coefficients are a float table that starts at offset 0x1b0 of g_hugeVal. */
f32 fn_8c0995b4(f32 param_fr4)
{
    const f32 *table = (const f32 *)((const u8 *)g_hugeVal + 0x1b0);
    f32 x = param_fr4;
    f32 xSquared = x * x;
    f32 poly = table[0];
    s32 i;

    for (i = 0; i < 5; i++) {
        poly = sh4_fmac(xSquared, poly, table[i + 1]);
    }
    return x * poly;
}
