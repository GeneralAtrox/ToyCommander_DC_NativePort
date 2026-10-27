#include "game.h"

/* |x|: clears the sign bit only */
static f32 f_abs(f32 x)
{
    union {
        f32 f;
        u32 u;
    } v;
    v.f = x;
    v.u = v.u & 0x7fffffffu;
    return v.f;
}

/* Separating axis test of two oriented boxes (rotation rows, half extents, centres).
 * Returns the number of the first of the 15 candidate axes that separates them, or 0 when none does. */
u32 Lib_ObbSeparatingAxis(const f32 *rotA, const f32 *halfA, const f32 *posA, const f32 *rotB, const f32 *halfB, const f32 *posB)
{
    /* added to every extent sum; a small negative slack */
    const f32 slack = -0.0001f;
    const Mat3 *rot_a = (const Mat3 *)rotA;
    const Mat3 *rot_b = (const Mat3 *)rotB;
    const Vec3 *ext_a = (const Vec3 *)halfA;
    const Vec3 *ext_b = (const Vec3 *)halfB;
    const Vec3 *pos_a = (const Vec3 *)posA;
    const Vec3 *pos_b = (const Vec3 *)posB;
    Mat3 abs_rel;   /* transpose of rot_b, then the absolute value of rot_rel */
    Mat3 rot_rel;   /* rot_a * transpose(rot_b) */
    Vec3 diff;      /* pos_b - pos_a */
    Vec3 diff_a;    /* diff in A's frame */
    Vec3 diff_b;    /* diff in B's frame */
    f32 extent;
    f32 limit;
    f32 dot;

    Mat3_Transpose(&abs_rel, rot_b);
    Mat3_Mul(&rot_rel, rot_a, &abs_rel);
    Mat3_Abs(&abs_rel, &rot_rel);

    diff.x = pos_b->x - pos_a->x;
    diff.y = pos_b->y - pos_a->y;
    diff.z = pos_b->z - pos_a->z;
    Mat3_MulVec3(&diff_a, rot_a, &diff);
    Mat3_MulVec3(&diff_b, rot_b, &diff);

    /* axes of A: the rows of abs_rel project B's extents */
    extent = f_abs(diff_a.x) + slack;
    dot = Vec3_Dot(&abs_rel.row[0], ext_b);
    if (extent > ext_a->x + dot) {
        return 1u;
    }

    extent = f_abs(diff_a.y) + slack;
    dot = Vec3_Dot(&abs_rel.row[1], ext_b);
    if (extent > ext_a->y + dot) {
        return 2u;
    }

    extent = f_abs(diff_a.z) + slack;
    dot = Vec3_Dot(&abs_rel.row[2], ext_b);
    if (extent > ext_a->z + dot) {
        return 3u;
    }

    /* axes of B: the columns of abs_rel project A's extents */
    extent = f_abs(diff_b.x) + slack;
    limit = sh4_fmac(abs_rel.row[0].x, ext_a->x, ext_b->x);
    limit = sh4_fmac(abs_rel.row[1].x, ext_a->y, limit);
    limit = sh4_fmac(abs_rel.row[2].x, ext_a->z, limit);
    if (extent > limit) {
        return 4u;
    }

    extent = f_abs(diff_b.y) + slack;
    limit = sh4_fmac(abs_rel.row[0].y, ext_a->x, ext_b->y);
    limit = sh4_fmac(abs_rel.row[1].y, ext_a->y, limit);
    limit = sh4_fmac(abs_rel.row[2].y, ext_a->z, limit);
    if (extent > limit) {
        return 5u;
    }

    extent = f_abs(diff_b.z) + slack;
    limit = sh4_fmac(abs_rel.row[0].z, ext_a->x, ext_b->z);
    limit = sh4_fmac(abs_rel.row[1].z, ext_a->y, limit);
    limit = sh4_fmac(abs_rel.row[2].z, ext_a->z, limit);
    if (extent > limit) {
        return 6u;
    }

    /* cross-product axes: A's axis i crossed with B's axis j */
    extent = f_abs(diff_a.z * rot_rel.row[1].x - diff_a.y * rot_rel.row[2].x) + slack;
    limit = ext_a->z * abs_rel.row[1].x;
    limit = sh4_fmac(abs_rel.row[2].x, ext_a->y, limit);
    limit = sh4_fmac(abs_rel.row[0].z, ext_b->y, limit);
    limit = sh4_fmac(abs_rel.row[0].y, ext_b->z, limit);
    if (extent > limit) {
        return 7u;
    }

    extent = f_abs(diff_a.x * rot_rel.row[2].x - diff_a.z * rot_rel.row[0].x) + slack;
    limit = ext_a->z * abs_rel.row[0].x;
    limit = sh4_fmac(abs_rel.row[2].x, ext_a->x, limit);
    limit = sh4_fmac(abs_rel.row[1].z, ext_b->y, limit);
    limit = sh4_fmac(abs_rel.row[1].y, ext_b->z, limit);
    if (extent > limit) {
        return 8u;
    }

    extent = f_abs(diff_a.y * rot_rel.row[0].x - diff_a.x * rot_rel.row[1].x) + slack;
    limit = ext_a->y * abs_rel.row[0].x;
    limit = sh4_fmac(abs_rel.row[1].x, ext_a->x, limit);
    limit = sh4_fmac(abs_rel.row[2].z, ext_b->y, limit);
    limit = sh4_fmac(abs_rel.row[2].y, ext_b->z, limit);
    if (extent > limit) {
        return 9u;
    }

    extent = f_abs(diff_a.z * rot_rel.row[1].y - diff_a.y * rot_rel.row[2].y) + slack;
    limit = ext_a->z * abs_rel.row[1].y;
    limit = sh4_fmac(abs_rel.row[2].y, ext_a->y, limit);
    limit = sh4_fmac(abs_rel.row[0].z, ext_b->x, limit);
    limit = sh4_fmac(abs_rel.row[0].x, ext_b->z, limit);
    if (extent > limit) {
        return 10u;
    }

    extent = f_abs(diff_a.x * rot_rel.row[2].y - diff_a.z * rot_rel.row[0].y) + slack;
    limit = ext_a->z * abs_rel.row[0].y;
    limit = sh4_fmac(abs_rel.row[2].y, ext_a->x, limit);
    limit = sh4_fmac(abs_rel.row[1].z, ext_b->x, limit);
    limit = sh4_fmac(abs_rel.row[1].x, ext_b->z, limit);
    if (extent > limit) {
        return 11u;
    }

    extent = f_abs(diff_a.y * rot_rel.row[0].y - diff_a.x * rot_rel.row[1].y) + slack;
    limit = ext_a->y * abs_rel.row[0].y;
    limit = sh4_fmac(abs_rel.row[1].y, ext_a->x, limit);
    limit = sh4_fmac(abs_rel.row[2].z, ext_b->x, limit);
    limit = sh4_fmac(abs_rel.row[2].x, ext_b->z, limit);
    if (extent > limit) {
        return 12u;
    }

    extent = f_abs(diff_a.z * rot_rel.row[1].z - diff_a.y * rot_rel.row[2].z) + slack;
    limit = ext_a->z * abs_rel.row[1].z;
    limit = sh4_fmac(abs_rel.row[2].z, ext_a->y, limit);
    limit = sh4_fmac(abs_rel.row[0].y, ext_b->x, limit);
    limit = sh4_fmac(abs_rel.row[0].x, ext_b->y, limit);
    if (extent > limit) {
        return 13u;
    }

    extent = f_abs(diff_a.x * rot_rel.row[2].z - diff_a.z * rot_rel.row[0].z) + slack;
    limit = ext_a->z * abs_rel.row[0].z;
    limit = sh4_fmac(abs_rel.row[2].z, ext_a->x, limit);
    limit = sh4_fmac(abs_rel.row[1].y, ext_b->x, limit);
    limit = sh4_fmac(abs_rel.row[1].x, ext_b->y, limit);
    if (extent > limit) {
        return 14u;
    }

    extent = f_abs(diff_a.y * rot_rel.row[0].z - diff_a.x * rot_rel.row[1].z) + slack;
    limit = ext_a->y * abs_rel.row[0].z;
    limit = sh4_fmac(abs_rel.row[1].z, ext_a->x, limit);
    limit = sh4_fmac(abs_rel.row[2].y, ext_b->x, limit);
    limit = sh4_fmac(abs_rel.row[2].x, ext_b->y, limit);
    if (extent > limit) {
        return 15u;
    }

    return 0u;
}
