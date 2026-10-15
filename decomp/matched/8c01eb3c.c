#include "tc_rt.h"

void fn_8c01eb3c(s32 param_1, s32 param_2, u32 param_3)
{
    TcArgs args = { { (u32)param_2, (u32)param_2, param_3, 0u }, { 0.0f } };
    u32 r4;
    u32 iVar1;
    u32 iVar2;
    u32 ret;

    r4 = (u32)param_1;
    if (r4 == 0xffffffffu) {
        r4 = rd32(0x8c0a72bc);
    }
    if (r4 == 0 || param_2 == 0) {
        return;
    }
    iVar1 = rd32(rd32(rd32(0x8c0c78a0) + 0x1c8) + (r4 - 1) * 4);
    if ((s32)rd32(rd32(iVar1 + 0x100)) < 5) {
        return;
    }
    iVar2 = rd32(iVar1 + 0x108);
    ret = tc_call(0x8c040f5a, &args);
    if (ret == 0) {
        return;
    }
    args.r[0] = ret;
    args.r[1] = rd32(iVar2 + 0x34);
    args.r[2] = iVar2;
    args.r[3] = iVar2;
    args.s[0] = param_3;
    args.s[1] = 0u;
    args.s[2] = 0x8c011502u;
    args.s[3] = (u32)param_2;
    args.s[4] = param_3;
    tc_call(0x8c065df6, &args);
}
