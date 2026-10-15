#include "game.h"

/* For each of the 16 vectors: out[i] = in[i] * scale + offset. The scaled value is stored to out before offset
 * is read, so an offset that overlaps out sees the scaled value, as the original does. */
void Vec3_ScaleAddArray16(Vec3 *out, const Vec3 *offset, const Vec3 *in, f32 scale)
{
    s32 i;

    for (i = 0; i < 16; i++) {
        const Vec3 *src = &in[i];
        Vec3 *dst = &out[i];
        Vec3 scaled;
        Vec3 delta;

        scaled.x = src->x * scale;
        scaled.y = src->y * scale;
        scaled.z = src->z * scale;
        *dst = scaled;

        delta = *offset;
        dst->x = scaled.x + delta.x;
        dst->y = scaled.y + delta.y;
        dst->z = scaled.z + delta.z;
    }
}
