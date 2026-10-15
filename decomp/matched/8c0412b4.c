#include "tc_rt.h"

u32 fn_8c0412b4(u32 param_1, u32 param_2, s32 param_3)
{
    TcArgs args = {{0, 0, 0, 0}, {0}};
    u32 uVar2;
    u32 uVar3;
    s32 sVar1;

    sVar1 = (s32)(s16)rd16(param_2 + 8);
    if (sVar1 == 0) {
        args.r[0] = rd32(param_1);
        args.r[1] = (u32)param_3;
        args.r[2] = rd32(param_2);
        uVar3 = tc_call(0x8c04cfac, &args);
        if (uVar3 == rd32(param_2)) {
            return rd32(param_2);
        }
        return 0;
    }
    if (sVar1 != 1 && sVar1 != 2) {
        return 0;
    }

    uVar2 = rd32(0x8c0d6450);
    uVar2 = uVar2 - rd32(param_2 + 4);
    uVar2 = uVar2 + 0xfffff7fcu;
    uVar2 = uVar2 + 3u;
    uVar2 = uVar2 & 0xfffffffcu;
    uVar3 = (rd32(param_2) >> 2) + (u32)param_3;

    if (uVar2 >= uVar3) {
        args.r[0] = rd32(param_1);
        args.r[1] = uVar2;
        args.r[2] = rd32(param_2 + 4);
        uVar3 = tc_call(0x8c04cfac, &args);
        if (uVar3 == rd32(param_2 + 4)) {
            args.r[0] = (u32)param_3;
            args.r[1] = uVar2;
            args.r[2] = rd32(param_2);
            args.r[3] = (u32)((s32)(s16)rd16(param_2 + 8) + 1);
            tc_call(0x8c04c928, &args);
            return rd32(param_2);
        }
        return 0;
    }

    args.r[0] = 0x8c09fbd0u;
    args.r[1] = 0x1e2u;
    args.s[0] = 0x8c09fbdcu;
    tc_call(0x8c0163e6, &args);
    return 0;
}
