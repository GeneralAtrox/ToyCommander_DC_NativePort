#include "game.h"

/* Lerps the whole vertex texture attributes, then sets the vertex base alpha to
 * a->alpha + t * (b->alpha - a->alpha). Returns t. */
f32 Lib_VtxLerpTexAttrAlpha(LibPvrVertexTexF *out, const LibClipTexAttr *a, const LibClipTexAttr *b, f32 t)
{
    f32 aAlpha;
    f32 alphaDelta;

    Lib_VtxLerpTexAttr(out, a, b, t);

    aAlpha = a->alpha;
    alphaDelta = b->alpha - aAlpha;
    out->base_a = aAlpha + t * alphaDelta;
    return t;
}
