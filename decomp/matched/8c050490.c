#include "tc_rt.h"

s32 fn_8c050490(s32 param_1, u32 param_2)
{
    TcArgs a = {0};
    u32 p = (u32)param_1;
    u32 r12 = 0;
    u32 t;
    u32 base;

    if (rd32(p + 0x8) == rd32(p + 0xc)) {
        a.r[0] = (rd32(p + 0xc) + 8) << 2;
        r12 = tc_call(0x8c04f0cc, &a);

        a.r[0] = r12;
        a.r[1] = (rd32(p + 0xc) + 8) << 2;
        (void)tc_call(0x8c04eed8, &a);

        if (rd32(p + 0x10) != 0) {
            a.r[0] = r12;
            a.r[1] = rd32(p + 0x10);
            a.r[2] = rd32(p + 0x8) << 2;
            (void)tc_call(0x8c04efa8, &a);

            a.r[0] = rd32(p + 0x10);
            (void)tc_call(0x8c04f102, &a);
        }

        wr32(p + 0x10, r12);
        wr32(p + 0xc, rd32(p + 0xc) + 8);
    }

    t = rd32(p + 0x8) + 1;
    wr32(p + 0x8, t);
    base = rd32(p + 0x10);
    wr32(base + ((t - 1) << 2), param_2);
    return (s32)(rd32(p + 0x8) - 1);
}
