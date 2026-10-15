#include "game.h"

/* Copies the UV pair, shifting the V coordinate down by the unit default offset. */
void Tread_OffsetUvRight(f32 *out_uv, const f32 *uv)
{
    out_uv[0] = uv[0];
    out_uv[1] = uv[1] - g_unitDefValues[1];
}
