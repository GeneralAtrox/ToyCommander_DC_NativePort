#include "game.h"

/* Linear interpolation from 'from' towards 'to' by t (t = 0 gives from, t = 1 gives to). */
static f32 lerp_f32(f32 from, f32 to, f32 t)
{
    f32 delta = to - from;

    return sh4_fmac(t, delta, from);
}

/* Interpolates the texture coordinates, the base colour and the offset colour of two strip vertex attributes
 * into a TA vertex. Each group is computed before it is stored, as the original does. */
void Lib_VtxLerpTexAttr(LibPvrVertexTexF *out, const LibClipTexAttr *a, const LibClipTexAttr *b, f32 t)
{
    f32 u = lerp_f32(a->uv[0], b->uv[0], t);
    f32 v = lerp_f32(a->uv[1], b->uv[1], t);

    out->u = u;
    out->v = v;

    f32 base_r = lerp_f32(a->base_rgb[0], b->base_rgb[0], t);
    f32 base_g = lerp_f32(a->base_rgb[1], b->base_rgb[1], t);
    f32 base_b = lerp_f32(a->base_rgb[2], b->base_rgb[2], t);

    out->base_b = base_b;
    out->base_g = base_g;
    out->base_r = base_r;

    f32 offset_r = lerp_f32(a->offset_rgb[0], b->offset_rgb[0], t);
    f32 offset_g = lerp_f32(a->offset_rgb[1], b->offset_rgb[1], t);
    f32 offset_b = lerp_f32(a->offset_rgb[2], b->offset_rgb[2], t);

    out->offset_b = offset_b;
    out->offset_g = offset_g;
    out->offset_r = offset_r;
}
