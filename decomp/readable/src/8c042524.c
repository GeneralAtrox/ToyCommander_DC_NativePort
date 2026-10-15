#include "game.h"

/* Tangent of the spline through prev, cur and next, at cur. The direction is normal to the plane of the two
 * segments and bent toward the mean of their unit directions; its length is the shorter segment's length.
 * A zero-length segment gives a zero tangent. */
void Spline_Tangent(Vec3 *out, const Vec3 *prev, const Vec3 *cur, const Vec3 *next, f32 unused_fr4, f32 unused_fr5, f32 unused_fr6, f32 unused_fr7, f32 unused_fr8, f32 unused_fr9, f32 unused_fr10, f32 pass_fr11)
{
    Vec3 to_next;
    Vec3 to_prev;
    f32 len_sq_next;
    f32 len_sq_prev;
    f32 inv_len_next;
    f32 inv_len_prev;
    f32 len_next;
    f32 len_prev;
    Vec3 dir_next;
    Vec3 dir_prev;
    Vec3 bisector;
    Vec3 plane;
    Vec3 normal;
    Vec3 tangent;
    f32 scale;

    (void)unused_fr4;
    (void)unused_fr5;
    (void)unused_fr6;
    (void)unused_fr7;
    (void)unused_fr8;
    (void)unused_fr9;
    (void)unused_fr10;
    (void)pass_fr11;

    to_next.x = next->x - cur->x;
    to_next.y = next->y - cur->y;
    to_next.z = next->z - cur->z;
    len_sq_next = Vec3_LengthSq(&to_next);

    to_prev.x = prev->x - cur->x;
    to_prev.y = prev->y - cur->y;
    to_prev.z = prev->z - cur->z;
    len_sq_prev = Vec3_LengthSq(&to_prev);

    if (len_sq_next == 0.0f || len_sq_prev == 0.0f) {
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 0.0f;
        return;
    }

    inv_len_next = sh4_fsrra(len_sq_next);
    inv_len_prev = sh4_fsrra(len_sq_prev);
    len_next = len_sq_next * inv_len_next;
    len_prev = len_sq_prev * inv_len_prev;

    dir_next.x = to_next.x * inv_len_next;
    dir_next.y = to_next.y * inv_len_next;
    dir_next.z = to_next.z * inv_len_next;

    dir_prev.x = to_prev.x * inv_len_prev;
    dir_prev.y = to_prev.y * inv_len_prev;
    dir_prev.z = to_prev.z * inv_len_prev;

    bisector.x = dir_next.x + dir_prev.x;
    bisector.y = dir_next.y + dir_prev.y;
    bisector.z = dir_next.z + dir_prev.z;

    plane.x = to_next.y * to_prev.z - to_next.z * to_prev.y;
    plane.y = to_next.z * to_prev.x - to_next.x * to_prev.z;
    plane.z = to_next.x * to_prev.y - to_next.y * to_prev.x;

    normal.x = bisector.y * plane.z - bisector.z * plane.y;
    normal.y = bisector.z * plane.x - bisector.x * plane.z;
    normal.z = bisector.x * plane.y - bisector.y * plane.x;

    Vec3_NormalizeOrZero(&tangent, &normal);

    if (len_sq_prev > len_sq_next) {
        scale = len_next;
    } else {
        scale = len_prev;
    }

    out->x = tangent.x * scale;
    out->y = tangent.y * scale;
    out->z = tangent.z * scale;
}
