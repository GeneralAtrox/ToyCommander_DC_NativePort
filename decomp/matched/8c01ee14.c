#include "tc_rt.h"

void fn_8c01ee14(s32 param_1, u32 param_r5)
{
    u32 iVar1;
    u32 r2;
    u32 r3;
    u32 table;
    TcArgs args = {0};

    /* The original's entry pushes r13 and PR to r15-4 and r15-8; those values belong to the caller
       and are not visible here, so those two slots are not written. The r2 spill at r15-12 is. */
    if (param_1 == -1) {
        param_1 = (s32)rd32(0x8c0a72bcu);
    }
    table = rd32(rd32(0x8c0c78a0u) + 0x1c8u);
    iVar1 = rd32(table + (((u32)param_1 - 1u) << 2));
    r2 = rd32(iVar1 + 0x108u);
    wr32(0x8cffdff4u, r2);
    r3 = rd32(rd32(iVar1 + 0x100u));
    if ((s32)r3 >= 2) {
        args.r[0] = r2;
        args.r[1] = param_r5;
        tc_call(0x8c062ca0u, &args);
        r2 = rd32(iVar1 + 0x68u) | 0x10u;
        wr32(iVar1 + 0x68u, r2);
        r3 = rd32(iVar1 + 0x64u);
        if ((r3 & 0x10u) == 0) {
            args.r[0] = iVar1 + 0xa4u;
            tc_call(0x8c04472au, &args);
            return;
        }
    }
}
