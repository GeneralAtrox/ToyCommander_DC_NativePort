#include "tc_rt.h"

s32 fn_8c0168d8(s32 param_1)
{
    TcArgs args = {0};
    u32 r12;
    u32 r8;
    u32 r0;
    u32 r1;
    u32 r5;
    u32 r6;
    u32 g;

    r12 = (u32)584u * (u32)param_1;
    wr32(0x8cffdfecu, (u32)param_1);
    g = rd32(0x8c0c78a0u);
    r8 = 236u + g;
    args.r[0] = r12;
    r0 = tc_call(0x8c04f0ccu, &args);
    wr32(r8, r0);
    g = rd32(0x8c0c78a0u);
    if (rd32(g + 236u) == 0u) {
        return 0;
    }
    wr32(g + 248u, (u32)param_1);
    g = rd32(0x8c0c78a0u);
    wr32(g + 252u, 0u);
    g = rd32(0x8c0c78a0u);
    wr32(g + 256u, 0u);
    g = rd32(0x8c0c78a0u);
    wr32(g + 240u, 0u);
    g = rd32(0x8c0c78a0u);
    r1 = rd32(g + 236u);
    wr32(g + 244u, r1);
    r5 = rd32(0x8c0c78a0u);
    r6 = rd32(0x8c0c78a0u);
    r5 = rd32(r5 + 236u);
    r6 = rd32(r6 + 248u);
    if ((s32)r6 > 0) {
        do {
            r6 = r6 - 1u;
            wr32(r5 + 436u, 0u);
            wr32(r5 + 580u, 0u);
            r5 = r5 + 584u;
        } while ((s32)r6 > 0);
    }
    return (s32)r12;
}
