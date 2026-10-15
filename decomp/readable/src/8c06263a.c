#include "game.h"

/* out = m * scale, element by element. out may be the same matrix as m. */
Mat3 *Mat3_Scale(Mat3 *out, const Mat3 *m, f32 scale)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        const Vec3 *src = &m->row[i];
        Vec3 *dst = &out->row[i];

        dst->x = src->x * scale;
        dst->y = src->y * scale;
        dst->z = src->z * scale;
    }
    return out;
}
