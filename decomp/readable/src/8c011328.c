#include "game.h"

/* Copies the U coordinate unchanged and shifts V by the first unit default value. */
void Tread_OffsetUvLeft(f32 *out_uv, const f32 *uv)
{
    f32 offset;

    out_uv[0] = uv[0];
    offset = g_unitDefValues[0];
    out_uv[1] = uv[1] - offset;
}
