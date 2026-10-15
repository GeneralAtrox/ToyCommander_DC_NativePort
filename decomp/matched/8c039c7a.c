#include "tc_rt.h"

void fn_8c039c7a(s32 param_1)
{
    u32 r4 = (u32)param_1;
    u32 r5;
    u32 r3;
    u32 r0;
    u32 r13;
    u32 r1;
    TcArgs args = {0};

    r5 = rd32(r4 + 0x10c);
    r3 = rd32(r5 + 0x20c);
    if (r3 == 0) {
        return;
    }
    r5 = rd32(r5 + 0x20c);
    r0 = rd32(r5 + 0x48);
    if ((r0 & 0x8) == 0) {
        return;
    }
    r13 = rd32(r5 + 0x58);
    r3 = rd32(r13);
    if ((s32)r3 <= 0) {
        return;
    }
    r1 = rd32(r4 + 0x108);
    args.r[0] = r4;
    args.r[1] = rd32(r13);
    args.r[2] = r1 + 0x24;
    tc_call(0x8c041cfe, &args);
    return;
}
