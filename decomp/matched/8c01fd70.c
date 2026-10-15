#include "tc_rt.h"

void fn_8c01fd70(s32 param_1, s32 param_2)
{
    u32 r4;
    u32 iVar1;
    u32 iVar2;
    s32 level;
    TcArgs args = {{0}};

    r4 = (u32)param_1;
    if (r4 == 0u) {
        return;
    }
    if (r4 == 0xffffffffu) {
        r4 = rd32(0x8c0a72bcu);
    }
    r4 = (r4 - 1u) << 2;
    iVar1 = rd32(rd32(rd32(0x8c0c78a0u) + 456u) + r4);
    level = (s32)rd32(rd32(iVar1 + 256u));
    if (level < 7) {
        return;
    }
    iVar2 = rd32(iVar1 + 264u);
    if (param_2 != 0) {
        args.r[0] = iVar2;
        args.r[1] = (u32)param_2;
        (void)tc_call(0x8c0347c8u, &args);
        return;
    }
    if ((rd32(iVar2 + 276u) & 1u) != 0u) {
        wr32(iVar1 + 104u, rd32(iVar1 + 104u) | 0x10u);
    }
    wr32(iVar2 + 276u, rd32(iVar2 + 276u) & 0xfffffffeu);
}
