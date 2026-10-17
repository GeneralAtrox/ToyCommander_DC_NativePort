#include "tc_rt.h"

u32 fn_8c08deaa(s32 param_1, u32 param_2)
{
    /* frame base: r15 after the prologue (0x8cffe000 - 0x14) */
    u32 frame = 0x8cffdfecu;
    u32 target;
    u32 ret1;
    u32 ret2;
    u32 idx;
    u32 prod;
    u32 addr;
    TcArgs a;
    TcArgs b;
    u32 i;

    for (i = 0; i < 4; i++) {
        a.r[i] = 0;
        b.r[i] = 0;
    }
    for (i = 0; i < 8; i++) {
        a.fr[i] = 0.0f;
        b.fr[i] = 0.0f;
        a.s[i] = 0;
        b.s[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        a.rlo[i] = 0;
        b.rlo[i] = 0;
    }

    wr32(frame + 0u, param_2);
    wr32(frame + 4u, param_2);

    target = rd32((u32)param_1 + 0x3cu);
    a.r[0] = (u32)param_1;
    a.r[1] = param_2;
    ret1 = tc_call(target, &a);

    wr32(frame + 8u, ret1);

    b.r[0] = rd32(frame + 0u);
    ret2 = tc_call(0x8c08df1cu, &b);

    prod = ret2 * 0x6cu;
    idx = (ret1 << 1);
    idx = idx + ret1;
    idx = idx << 2;
    addr = prod + 0x8c1138c8u + idx;
    return rd32(addr);
}
