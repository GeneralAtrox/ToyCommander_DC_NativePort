#include "game.h"

/* True when x > 0. Tested on the bits so a denormal counts as zero (FPSCR.DN), and NaN is false. */
static u32 is_positive(f32 x)
{
    union {
        f32 f;
        u32 u;
    } v;
    u32 exponent;

    v.f = x;
    exponent = (v.u >> 23) & 0xffu;
    if (exponent == 0u) {
        return 0u;
    }
    if (exponent == 0xffu && (v.u & 0x7fffffu) != 0u) {
        return 0u;
    }
    if ((v.u & 0x80000000u) != 0u) {
        return 0u;
    }
    return 1u;
}

/* Returns 1 when point is on the inner side of every edge of the quad (corners[0..3], in order), 0 otherwise. */
u32 Lib_QuadContainsPoint(const f32 *point, const f32 *corners, const f32 *normal)
{
    const Vec3 *quad = (const Vec3 *)corners;
    const Vec3 *p = (const Vec3 *)point;
    const Vec3 *n = (const Vec3 *)normal;
    s32 i;

    for (i = 0; i < LIB_QUAD_CORNERS; i++) {
        const Vec3 *from = &quad[i];
        const Vec3 *to = &quad[(i + 1) % LIB_QUAD_CORNERS];

        VecAcc_Load(to);
        VecAcc_Sub(from);
        VecAcc_RevCross(n);
        if (is_positive(VecAcc_DotDiff(p, from))) {
            return 0u;
        }
    }
    return 1u;
}
