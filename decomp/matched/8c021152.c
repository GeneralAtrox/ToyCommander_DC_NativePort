#include "tc_rt.h"

u32 fn_8c021152(s32 param_1, u32 param_r5)
{
    TcArgs args = {0};
    u32 r4;
    u32 r5;
    u32 r2;
    u32 r3;
    u32 obj;
    f32 fr2;
    f32 fr3;

    /* -1 < param_1 < 4 (signed) */
    if (param_1 < 0) {
        return 0;
    }
    if (param_1 >= 4) {
        return 0;
    }

    if (rd32(0x8c0a5ac4u) == 0) {
        args.r[0] = (u32)param_1;
        args.r[1] = param_r5;
        r4 = tc_call(0x8c03ffa8u, &args);
        if (r4 == 0) {
            return 0;
        }
    } else {
        r4 = 0x8c0d5904u + (u32)param_1 * 0x26cu;
    }

    r5 = rd32(r4 + 0x84u);
    if (r5 == 0) {
        return 0;
    }

    r5 = rd32(r5 + 0x10cu);
    r3 = rd32(r5 + 0x158u);
    if (r3 == 0) {
        return 0;
    }

    if ((rd32(r4) & 9u) == 0) {
        return 0;
    }

    /* delay slot of bf/s: r4 = rd32(r4 + 0x210) on both paths */
    obj = rd32(r4 + 0x210u);
    r5 = rd32(r4 + 0x220u);
    r2 = rd32(r5 + 0xcu);
    if ((r2 & 0xf8000u) != 0) {
        return 1;
    }

    fr3 = rdf32(0x8c0211f0u);
    fr2 = rdf32(obj + 0x18u);
    if (fr2 > fr3) {
        return 1;
    }
    fr2 = rdf32(obj + 0x1cu);
    if (fr2 > fr3) {
        return 1;
    }
    return 0;
}
