#include "tc_rt.h"

s32 fn_8c04ecb4(u32 param_1, u32 param_2, s32 param_3)
{
    TcArgs args = {0};
    s32 r13;
    s32 r12;
    s32 r9;
    s32 r11;

    args.r[0] = param_1;
    args.r[1] = param_2;
    args.r[2] = (u32)param_3;
    r13 = (s32)tc_call(0x8c04d07a, &args);
    if (r13 == 0) {
        return 0;
    }

    args.r[0] = param_1;
    args.r[1] = 0;
    r12 = (s32)tc_call(0x8c04cf18, &args);
    if (r12 == 0) {
        return 0;
    }

    if (r13 >= param_3) {
        r9 = param_3;
    } else {
        r9 = r13;
    }

    args.r[0] = (u32)r12;
    args.r[1] = param_2;
    args.r[2] = (u32)r9;
    r11 = (s32)tc_call(0x8c04cfac, &args);

    if (rd32(0x8c0a7588) != 0) {
        args.r[0] = (u32)r12;
        (void)tc_call(0x8c04e50e, &args);
        wr32(0x8c0a7588, 0);
    } else {
        if (rd32(0x8c0a758c) != 0) {
            args.r[0] = (u32)r12;
            (void)tc_call(0x8c04d9de, &args);
        } else {
            args.r[0] = (u32)r12;
            (void)tc_call(0x8c04f854, &args);
        }
    }

    if (r11 >= r9) {
        if (r13 > param_3) {
            r11 = (s32)((u32)r11 - (u32)r13);
        }
    } else {
        if (r11 < r13) {
            r11 = (s32)0x80000000u;
        }
    }

    return r11;
}
