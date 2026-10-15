#include "tc_rt.h"

u32 fn_8c070ac0(s32 param_1, s32 param_2, s32 param_3, s32 param_4)
{
    u32 p2 = (u32)param_2;
    u32 p3 = (u32)param_3;
    u32 p4 = (u32)param_4;
    f32 x4;
    f32 y4;
    f32 z4;
    f32 x8;
    f32 y8;
    f32 z8;
    f32 a;
    f32 b;
    f32 xv;
    f32 g;
    f32 ng;
    u32 r0;
    u32 r2;

    /* integer sign test on the AND/OR of the words at +4 and +8 */
    r0 = rd32(p2 + 4u) & rd32(p3 + 4u) & rd32(p4 + 4u);
    r2 = rd32(p2 + 8u) & rd32(p3 + 8u) & rd32(p4 + 8u);
    r0 = r0 | r2;
    if ((s32)r0 < 0) {
        return 2u;
    }

    x4 = rdf32(p2 + 4u);
    y4 = rdf32(p3 + 4u);
    z4 = rdf32(p4 + 4u);
    x8 = rdf32(p2 + 8u);
    y8 = rdf32(p3 + 8u);
    z8 = rdf32(p4 + 8u);

    a = (y4 - x4) * (z8 - x8);
    b = (y8 - x8) * (z4 - x4);
    xv = a - b;

    g = rdf32(0x8c0a89a8u);

    ng = -g;
    if (param_1 != 0) {
        if (xv > g) {
            return 1u;
        }
        if (ng > xv) {
            return 0u;
        }
        return 2u;
    } else {
        if (xv > g) {
            return 0u;
        }
        if (ng > xv) {
            return 1u;
        }
        return 2u;
    }
}
