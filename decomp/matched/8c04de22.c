#include "tc_rt.h"

u32 fn_8c04de22(u32 param_1, u32 param_2)
{
    TcArgs args = {{0, 0, 0, 0}, {0}, {0}, {0}};
    u32 r0;
    u32 r4;

    /* locals: @r15 = param_1, @(4,r15) = param_2 */
    wr32(0x8cffdff0, param_1);
    wr32(0x8cffdff4, param_2);
    if (rd32(0x8c0a7598) != 0xffffffffu) {
        return 0xffffffffu;
    }
    args.r[0] = rd32(0x8cffdff0);
    r4 = tc_call(0x8c04caa0, &args);
    if (rd8(r4) == 0) {
        r4 = rd32(0x8c0df824);
    } else {
        args.r[0] = r4;
        tc_call(0x8c04d6de, &args);
        args.r[0] = 0x8c0df938;
        args.r[1] = 0x8c0df504;
        r0 = tc_call(0x8c04f7b0, &args);
        if (r0 != 0) {
            args.r[0] = 0x8c0df504;
            r4 = tc_call(0x8c04d7f8, &args);
        } else {
            r4 = rd32(0x8c0df824);
        }
    }
    wr32(0x8c0df934, r4);
    if (r4 == 0) {
        return 0xffffffffu;
    }
    args.r[0] = r4;
    args.r[1] = 0x8c0df934;
    args.rlo[0] = 0x8c0df830;
    args.rlo[1] = rd32(0x8cffdff0);
    args.rlo[2] = r4;
    args.rlo[3] = 0x8c067e88;
    tc_call(0x8c067e88, &args);
    args.r[0] = 0x8c0df830;
    args.r[1] = 0x2e;
    r0 = tc_call(0x8c068304, &args);
    wr32(0x8c0df930, r0);
    args.r[0] = 0;
    args.r[1] = rd32(0x8cffdff4);
    r0 = tc_call(0x8c04dc3c, &args);
    wr32(0x8c0a7598, r0);
    return r0;
}
