#include "tc_rt.h"

u32 fn_8c010f10(u32 param_1)
{
    u32 r0;
    u32 r2;
    u32 r3;
    u32 r4;
    u32 r5;
    u32 r11;
    u32 r13;
    TcArgs args = {0};

    r4 = param_1;
    r5 = rd32(0x8c0c78a0u);
    r0 = 0x108u;
    r11 = r0;
    r13 = rd32(r0 + r5);
    r11 = r11 + r5;
    r5 = 0;

    while (r13 != 0) {
        if (r13 == r4) {
            r2 = rd32(0xa50u + r13);
            wr32(r11, r2);
            wr32(0xc0u + r13, r5);
            wr32(0xa50u + r13, r5);

            r3 = rd32(0x8c0c78a0u);
            r5 = rd32(0x10cu + r3);
            r4 = r13;
            if (r5 == 0 || r4 < r5) {
                r3 = rd32(0x8c0c78a0u);
                wr32(0x10cu + r3, r4);
            }

            r3 = rd32(0x5cu + r13);
            r4 = r13 + 4u;
            args.r[0] = r4;
            args.r[1] = r5;
            (void)tc_call(r3, &args);

            r3 = rd32(0x8c0c78a0u);
            r2 = rd32(0x114u + r3);
            r2 = r2 - 1u;
            wr32(0x114u + r3, r2);

            r0 = rd32(r11);
            return r0;
        }

        r11 = 0xa50u + r13;
        r13 = rd32(0xa50u + r13);
    }

    return r13;
}
