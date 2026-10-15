#include "tc_rt.h"

u32 fn_8c021c56(s32 param_2, s32 param_3)
{
    TcArgs args = {{0, 0, 0, 0}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    u32 iVar1;
    u32 uVar2;

    if (param_2 == 0 || param_3 == 0) {
        return 0;
    }
    args.r[0] = (u32)param_2;
    iVar1 = tc_call(0x8c018bd0, &args);
    args.r[0] = (u32)param_3;
    uVar2 = tc_call(0x8c040ff2, &args);
    args.r[0] = uVar2;
    args.r[1] = iVar1 + 0x24;
    args.r[2] = 0x8c0422a4;
    args.r[3] = 0;
    args.fr[0] = 0.0f;
    return tc_call(0x8c04ba3a, &args);
}
