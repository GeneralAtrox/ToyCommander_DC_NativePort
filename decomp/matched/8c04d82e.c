#include "tc_rt.h"

u32 fn_8c04d82e(u32 param_1)
{
    TcArgs args = {0};
    u32 r0;
    u32 r4;
    u32 r13;

    if (rd8(param_1) != 0) {
        args.r[0] = param_1;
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
    } else {
        r4 = rd32(0x8c0df824);
    }

    r13 = r4;
    if (r13 == 0) {
        return 0xffffffffu;
    }
    if (r13 == rd32(0x8c0df824)) {
        return 0;
    }

    args.r[0] = r13;
    r0 = tc_call(0x8c0b30be, &args);
    if (r0 != 0) {
        return 0xffffffffu;
    }

    wr32(0x8c0df824, r13);
    args.rlo[0] = 0x8c0df938;
    args.rlo[1] = 0x8c0df504;
    tc_call(0x8c067e88, &args);
    return 0;
}
