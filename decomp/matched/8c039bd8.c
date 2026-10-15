#include "tc_rt.h"

void fn_8c039bd8(s32 param_1)
{
    u32 r4 = (u32)param_1;
    u32 r3;
    u32 r5;
    u32 r13;
    TcArgs args = {0};

    r4 = rd32(r4 + 0x10c);
    r3 = rd32(r4 + 0x20c);
    if (r3 == 0) {
        return;
    }
    r5 = rd32(r4 + 0x20c);
    if ((rd32(r5 + 0x48) & 4) == 0) {
        return;
    }
    r4 = rd32(r4 + 0x210);
    r13 = rd32(r4 + 0x2c);
    r3 = rd32(r13);
    if ((s32)r3 <= 0) {
        return;
    }
    args.r[0] = rd32(r13);
    (void)tc_call(0x8c04b202, &args);
    wr32(r13, 0);
}
