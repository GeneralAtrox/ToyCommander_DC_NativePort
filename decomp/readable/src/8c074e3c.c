#include "game.h"

/* One channel of the blend: from + t * (to - from), the multiply-add done by the FPU helper. */
static f32 LerpChannel(f32 from, f32 to, f32 t)
{
    return sh4_fmac(t, to - from, from);
}

/* Blends the rgb and alpha of two clip colours into a float-colour TA vertex. */
void Lib_VtxLerpColorF(LibPvrVertexColorF *out, const LibClipColor *a, const LibClipColor *b, f32 t)
{
    u32 callerR11 = sh4_r(11);
    f32 a_r = a->rgb[0];
    f32 b_r = b->rgb[0];
    f32 a_g = a->rgb[1];
    f32 b_g = b->rgb[1];
    f32 a_b = a->rgb[2];
    f32 b_b = b->rgb[2];

    out->b = LerpChannel(a_b, b_b, t);
    out->g = LerpChannel(a_g, b_g, t);
    out->r = LerpChannel(a_r, b_r, t);
    out->a = LerpChannel(a->alpha, b->alpha, t);
    sh4_set_r(11, callerR11);
}
