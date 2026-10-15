#include "game.h"

static f32 Abs(f32 x)
{
    return (x < 0.0f) ? -x : x;
}

/* Builds a rotation matrix from a forward direction: row 2 is the normalised forward vector, row 0 is a unit
 * vector perpendicular to it, and row 1 is row 2 x row 0. */
Mat3 *Mat3_FromForward(Mat3 *out, const Vec3 *forward, f32 unused_fr4, f32 unused_fr5, f32 unused_fr6, f32 unused_fr7, f32 unused_fr8, f32 pass_fr9, f32 unused_fr10, f32 pass_fr11)
{
    Vec3 *side = &out->row[0];
    Vec3 *up = &out->row[1];
    Vec3 *fwd = &out->row[2];
    f32 pivot;

    (void)unused_fr4;
    (void)unused_fr5;
    (void)unused_fr6;
    (void)unused_fr7;
    (void)unused_fr8;
    (void)pass_fr9;
    (void)unused_fr10;
    (void)pass_fr11;

    Vec3_NormalizeSafe(fwd, forward);

    /* Side is perpendicular to forward; unless forward is nearly vertical, use (z, 0, -x), else (-y, x, 0). */
    if (0.98999995f > Abs(fwd->y)) {
        pivot = -fwd->x;
        side->x = fwd->z;
        side->y = 0.0f;
        side->z = pivot;
    } else {
        pivot = -fwd->y;
        side->x = pivot;
        side->y = fwd->x;
        side->z = 0.0f;
    }

    Vec3_Normalize(side, side);

    up->x = fwd->y * side->z - fwd->z * side->y;
    up->y = fwd->z * side->x - fwd->x * side->z;
    up->z = fwd->x * side->y - fwd->y * side->x;

    return out;
}
