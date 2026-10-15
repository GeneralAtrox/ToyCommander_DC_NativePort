#include "game.h"

/* Nonzero when dot is a positive normal value. A denormal counts as zero (FPSCR.DN), so it is not positive. */
static u32 is_positive_normal(f32 dot)
{
    if (dot >= 1.17549435e-38f) {
        return 1u;
    }
    return 0u;
}

/* Nonzero when the point lies on the outer side of the quad edge from -> to (its plane normal is `normal`). */
static u32 point_beyond_edge(const f32 *point, const f32 *from, const f32 *to, const f32 *normal)
{
    f32 dot;

    VecAcc_Load((const Vec3 *)to);
    VecAcc_Sub((const Vec3 *)from);
    VecAcc_RevCross((const Vec3 *)normal);
    dot = VecAcc_DotDiff((const Vec3 *)point, (const Vec3 *)from);
    return is_positive_normal(dot);
}

/* Tests whether point lies inside the quad c0-c1-c2-c3 seen along normal: it must be on the inner side of all four edges. */
u32 Lib_QuadPointsContainPoint(const f32 *point, const f32 *c0, const f32 *c1, const f32 *c2, const f32 *c3, const f32 *normal)
{
    if (point_beyond_edge(point, c0, c1, normal)) {
        return 0u;
    }
    if (point_beyond_edge(point, c1, c2, normal)) {
        return 0u;
    }
    if (point_beyond_edge(point, c2, c3, normal)) {
        return 0u;
    }
    if (point_beyond_edge(point, c3, c0, normal)) {
        return 0u;
    }
    return 1u;
}
