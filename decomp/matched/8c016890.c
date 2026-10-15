#include "tc_rt.h"

void fn_8c016890(void)
{
    TcArgs args = {0};
    u32 r1;
    u32 r3;
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r13;

    r3 = 0x8c0c78a0u;
    r5 = 0xffffffffu;
    r6 = 0x100u;
    r4 = rd32(rd32(r3) + 0xf0u);
    r13 = 0u;

    if (r4 != 0u) {
        do {
            r3 = rd32(r4 + 0x1b4u);
            if ((r6 & r3) != 0u) {
                r1 = rd32(r4 + 0x1b8u);
                if (!(r1 > r5)) {
                    r5 = rd32(r4 + 0x1b8u);
                    r13 = r4;
                }
            }
            r4 = rd32(r4 + 0x244u);
        } while (r4 != 0u);
    }

    if (r13 != 0u) {
        args.r[0] = r13;
        (void)tc_call(0x8c016cd8u, &args);
        args.r[0] = r13;
        (void)tc_call(0x8c016dc0u, &args);
    }
}
