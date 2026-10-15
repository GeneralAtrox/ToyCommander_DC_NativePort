#include "tc_rt.h"

void fn_8c022970(u32 param_1, u32 param_2, u32 param_3, f32 param_fr4, u32 param_r4)
{
    /* sp = r15 after "add #-0x1c,r15" (36 bytes below the entry r15) */
    u32 sp = 0x8cffdfdcu;
    u32 base;
    u32 ptr;
    u32 ret;
    f32 fr3;
    TcArgs args = {0};

    wr32(sp + 8, param_1);
    wr32(sp + 4, param_2);
    wr32(sp + 0, param_3);

    args.r[0] = param_r4;
    args.fr[0] = param_fr4;
    (void)tc_call(0x8c022762u, &args);

    base = rd32(0x8c0a5a8cu);
    base = base - 1u;
    base = base * 60u;
    base = base + 0x8c0c7fccu;

    wr32(sp + 12, base);
    ptr = base + 0x2cu;

    fr3 = rdf32(sp + 8);
    wrf32(sp + 16, fr3);
    fr3 = rdf32(sp + 4);
    wrf32(sp + 20, fr3);
    fr3 = rdf32(sp + 0);
    wrf32(sp + 24, fr3);

    args.r[0] = sp + 16u;
    ret = tc_call(0x8c055038u, &args);
    ret = ret | 0xff000000u;

    wr32(ptr, ret);
    wr32(0x8c0a5aa8u, 0u);
}
