#include "game.h"

/* The xf matrix takes the point's components in reverse order: slot 0 gets z, slot 1 gets y, slot 2 gets x. */
static void load_point_reversed(f32 bank[4], const Vec3 *point)
{
    bank[0] = point->z;
    bank[1] = point->y;
    bank[2] = point->x;
}

static void store_point_reversed(Vec3 *point, const f32 bank[4])
{
    point->x = bank[2];
    point->y = bank[1];
    point->z = bank[0];
}

/* Transforms count points from *src by the xf matrix into consecutive points at *dst, then advances both pointers
 * past them. */
void Xmtrx_TransformPoints(Vec3 **dst, const Vec3 **src, s32 count)
{
    /* Two banks alternate: point i is transformed in bank[i & 1]. Slot 3 (w) is not reset per point, so each bank
     * keeps the w left by its previous transform, as the hardware bank does. The next point is loaded before the
     * current result is stored. */
    f32 bank[2][4] = {{0.0f, 0.0f, 0.0f, 1.0f}, {0.0f, 0.0f, 0.0f, 1.0f}};
    Vec3 *out;
    const Vec3 *in;
    s32 i;

    if (count == 0) {
        return;
    }

    out = *dst;
    in = *src;
    load_point_reversed(bank[0], &in[0]);
    sh4_ftrv(bank[0]);

    for (i = 0; i < count; i++) {
        if (i + 1 < count) {
            load_point_reversed(bank[(i + 1) & 1], &in[i + 1]);
            sh4_ftrv(bank[(i + 1) & 1]);
        }
        store_point_reversed(&out[i], bank[i & 1]);
    }

    *src = in + count;
    *dst = out + count;
}
