#include "game.h"

/* A dot product counts only beyond the smallest normal float: with FPSCR.DN a denormal reads as zero. */
static u32 is_positive_dot(f32 dot)
{
    return dot >= 1.17549435e-38f;
}

static u32 is_negative_dot(f32 dot)
{
    return dot <= -1.17549435e-38f;
}

/* 1 when point lies on the outer side of the edge start-end of the quad whose normal is normal. */
static u32 is_outside_edge(const Vec3 *point, const Vec3 *start, const Vec3 *end, const Vec3 *normal)
{
    VecAcc_Load(end);
    VecAcc_Sub(start);
    VecAcc_RevCross(normal);
    return is_positive_dot(VecAcc_DotDiff(point, start));
}

/* 1 when point lies inside the prism over the quad c0..c3 (extruded along normal) and not behind the quad's plane. */
u32 Lib_QuadPrismContainsPoint(const f32 *point, const f32 *c0, const f32 *c1, const f32 *c2, const f32 *c3, const f32 *normal)
{
    const Vec3 *p = (const Vec3 *)point;
    const Vec3 *corner0 = (const Vec3 *)c0;
    const Vec3 *corner1 = (const Vec3 *)c1;
    const Vec3 *corner2 = (const Vec3 *)c2;
    const Vec3 *corner3 = (const Vec3 *)c3;
    const Vec3 *n = (const Vec3 *)normal;
    const f32 *spill[2];

    spill[0] = c2;
    spill[1] = c1;

    VecAcc_Load(n);
    if (is_negative_dot(VecAcc_DotDiff(p, corner0))) {
        return 0u;
    }

    if (is_outside_edge(p, corner0, corner1, n)) {
        return 0u;
    }
    if (is_outside_edge(p, corner1, corner2, n)) {
        return 0u;
    }
    if (is_outside_edge(p, corner2, corner3, n)) {
        return 0u;
    }
    if (is_outside_edge(p, corner3, corner0, n)) {
        return 0u;
    }
    return 1u;
}
