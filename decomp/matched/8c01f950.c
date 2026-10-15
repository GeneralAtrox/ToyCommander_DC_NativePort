#include "tc_rt.h"

void fn_8c01f950(s32 param_1, s32 param_2, u32 param_3)
{
    u32 r4;
    u32 r5;
    u32 tbl;
    u32 iVar1;
    u32 r7;
    u32 cell;

    if (param_1 == 0) {
        return;
    }
    if (param_2 == 0) {
        return;
    }
    r4 = (u32)param_1;
    r5 = (u32)param_2;
    if (param_1 == -1) {
        r4 = rd32(0x8c0a72bcu);
    }
    r7 = rd32(0x8c0c78a0u);
    tbl = rd32(r7 + 456u);
    iVar1 = rd32(tbl + ((r4 - 1u) << 2));
    if ((s32)rd32(rd32(iVar1 + 256u)) < 2) {
        return;
    }
    r7 = rd32(tbl + ((r5 - 1u) << 2));
    if ((s32)rd32(rd32(r7 + 256u)) < 2) {
        return;
    }
    wr32(iVar1 + 100u, rd32(iVar1 + 100u) | 0x00080000u);
    cell = rd32(iVar1 + 268u);
    wr32(cell + 80u, r5);
    wr32(cell + 76u, param_3);
}
