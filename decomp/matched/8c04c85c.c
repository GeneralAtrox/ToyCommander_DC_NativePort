#include "tc_rt.h"

u32 fn_8c04c85c(void)
{
    TcArgs a = {0};
    TcArgs b = {0};
    u32 r;
    u32 r1;
    s32 n;

    wr32(0x8c0df500, 0);
    if (tc_call(0x8c081b0e, &a) != 0) {
        tc_call(0x8c08156c, &a);
        r1 = tc_call(0x8c081a3c, &a);

        b.rlo[0] = 0x8c0df718;
        b.rlo[1] = r1;
        b.rlo[2] = 0x8c067e88;
        tc_call(0x8c067e88, &b);

        a.r[0] = 0x8c0df718;
        tc_call(0x8c0b27f0, &a);

        wr32(0x8c0dfc54, 0x8c04c808);
        wr32(0x8c0fc0c0, 0x8c04c80e);
        wr32(0x8c0d9040, 0x8c081a20);
        wr32(0x8c0df500, 2);

        n = (s32)tc_call(0x8c081a54, &a);
        if (n > 1) {
            a.r[0] = 1;
            r = tc_call(0x8c081a72, &a);

            a.r[0] = r;
            a.r[1] = 0x8c0a0210;
            if (tc_call(0x8c04f7b0, &a) == 0) {
                wr32(0x8c0df500, 1);
            }
        }
    }
    return rd32(0x8c0df500);
}
