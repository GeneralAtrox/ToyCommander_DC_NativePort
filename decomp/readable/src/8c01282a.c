#include "game.h"

/* out = from + (to - from) * t. All inputs are read before out is written, so out may alias from or to. */
Vec3 *CamVec_Lerp(Vec3 *out, const Vec3 *from, const Vec3 *to, f32 t)
{
    f32 dx = to->x - from->x;
    f32 dy = to->y - from->y;
    f32 dz = to->z - from->z;
    f32 x = t * dx + from->x;
    f32 y = t * dy + from->y;
    f32 z = t * dz + from->z;

    out->x = x;
    out->y = y;
    out->z = z;
    return out;
}
