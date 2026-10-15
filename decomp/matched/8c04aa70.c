#include "tc_rt.h"

s32 fn_8c04aa70(u32 param_1, u32 param_2)
{
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    u32 r13;
    u32 r0;
    u32 r2;
    u32 r3;

    wr32(0x8cffdff4, param_1);
    wr32(0x8cffdff0, param_2);

    a.r[0] = 0x18;
    a.r[1] = param_2;
    r13 = tc_call(0x8c04f0cc, &a);
    if (r13 != 0) {
        a.r[0] = r13;
        a.r[1] = 0x18;
        tc_call(0x8c04eed8, &a);

        a.r[0] = r13;
        a.r[1] = rd32(0x8cffdff4);
        r0 = tc_call(0x8c04aa3c, &a);
        if (r0 != 0) {
            r2 = rd32(0x8cffdff0);
            if (r2 != 0) {
                r3 = rd32(0x8cffdff0);
                wr32(r3, rd32(r13 + 0xc));
            }
            r3 = rd32(r13 + 0xc);
            r2 = rd32(0x8c0a734c);
            r2 = r2 + r3;
            wr32(0x8c0a734c, r2);
            return (s32)r13;
        }
        a.r[0] = r13;
        tc_call(0x8c04f102, &a);
    }
    return 0;
}
