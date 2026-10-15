#include "tc_rt.h"

void fn_8c04d680(void)
{
    TcArgs args = {0};
    s32 r13;
    u32 r4;

    args.r[0] = rd32(0x8c0df828);
    tc_call(0x8c04d50a, &args);

    wr32(0x8c0df828, 0);
    wr8(0x8c0df938, (u8)0);
    wr32(0x8c0df824, 0);

    r13 = 50;
    for (;;) {
        args.r[0] = 0;
        r4 = tc_call(0x8c0b3048, &args);
        r13 -= 1;
        if (r4 == 0 || r13 <= 0) {
            break;
        }
    }

    if (r4 != 0) {
        return;
    }

    args.r[0] = 0x8c0a0224;
    tc_call(0x8c04d470, &args);

    args.r[0] = 0x8c0a0224;
    tc_call(0x8c04d82e, &args);
}
