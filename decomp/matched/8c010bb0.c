#include "tc_rt.h"

u32 fn_8c010bb0(s32 param_1)
{
    u32 r12;
    u32 r13;
    u32 r2;
    u32 r3;
    u32 r7;
    TcArgs args1 = {{0}, {0}, {0}};
    TcArgs args2 = {{0}, {0}, {0}};

    r12 = (u32)param_1;
    if ((rd32(r12 + 0x64) & 0x2) != 0) {
        return 0;
    }
    r13 = rd32(r12 + 0x10c);
    r3 = rd32(r13 + 0x220);
    r2 = rd32(r13 + 0x224);
    if ((s32)r2 >= (s32)r3) {
        return 0;
    }
    wr32(r13 + 0x224, r3);
    r2 = rd32(r13 + 0x144);
    if ((s32)r2 <= 0) {
        return 1;
    }
    r2 = rd32(r13 + 0x224);
    if ((s32)r2 <= 0) {
        return 1;
    }
    r7 = rd32(r13 + 0x224);
    wr32(0x8cffdff0u, r7);
    args1.r[0] = r13 + 0x228u;
    args1.r[1] = 0;
    args1.r[2] = r7;
    args1.r[3] = r7;
    args1.s[0] = r7;
    tc_call(0x8c014bd8u, &args1);
    r2 = rd32(r12 + 0x64);
    if ((r2 & 0x10000u) != 0) {
        args2.r[0] = r13 + 0x174u;
        args2.fr[0] = -1.0f;
        args2.fr[1] = 1.0f;
        tc_callf(0x8c0148d8u, &args2);
        r2 = rd32(r12 + 0x64);
        wr32(r12 + 0x64, r2 & 0xfffeffffu);
    }
    return 1;
}
