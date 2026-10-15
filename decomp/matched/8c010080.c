#include "tc_rt.h"

s32 fn_8c010080(void)
{
    TcArgs a = {{0}, {0}, {0}};
    u32 r13 = 0;
    u32 r4;

    wr32(0x8c0c78a0u, 0x8c0c763cu);
    wr32(0x8c0c73d4u, 0x8c0c763cu + 0x1b0u);
    a.r[0] = rd32(0x8c0c78a0u);
    a.r[1] = 0x264u;
    tc_call(0x8c04eed8u, &a);

    a.r[0] = 0x5000u;
    r4 = tc_call(0x8c03440cu, &a);
    if (r4 != 0) {
        r13 += r4;
        a.r[0] = 0x19000u;
        r4 = tc_call(0x8c018e50u, &a);
        if (r4 != 0) {
            r13 += r4;
            a.r[0] = 0x32u;
            r4 = tc_call(0x8c042e80u, &a);
            if (r4 != 0) {
                r13 += r4;
                a.r[0] = 0x19u;
                r4 = tc_call(0x8c033ae0u, &a);
                if (r4 != 0) {
                    r13 += r4;
                    r4 = tc_call(0x8c032738u, &a);
                    if (r4 != 0) {
                        r13 += r4;
                        return (s32)r13;
                    }
                }
            }
        }
    }
    return 0;
}
