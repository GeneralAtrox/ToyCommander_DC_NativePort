#include "tc_rt.h"

s32 fn_8c066e7c(void)
{
    TcArgs args = {0};
    u32 r0;
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r4;
    u32 r9;
    u32 r12;
    u32 r13;

    r0 = tc_call(0x8c066c10u, &args);
    if (r0 == 0) {
        return 1;
    }

    r4 = 0x8c0a88bcu;
    r9 = r4 + 0x60u;
    r12 = r4;

    while (r12 < r9) {
        r13 = r12;
        r0 = rd32(r13);
        if (r0 != 0xffffffffu) {
            r2 = rd32(r13 + 0xcu);
            r4 = rd32(0x8c0a76c4u);
            if (!(r2 > r4)) {
                r1 = rd32(r13 + 0xcu);
                r3 = rd32(r13 + 0x8u);
                r1 = r1 + r3;
                if (r4 > r1) {
                    wr32(r13 + 0x4u, 0u);
                } else {
                    args.r[0] = rd32(r13);
                    r0 = tc_call(0x8c0bae40u, &args);
                    if (r0 != 0) {
                        args.r[0] = rd32(r13);
                        args.r[1] = r13 + 0x10u;
                        r0 = tc_call(0x8c0baeaau, &args);
                    }
                }
            }
        }
        r12 = r12 + 0x18u;
    }

    return (s32)r0;
}
