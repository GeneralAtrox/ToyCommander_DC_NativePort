#include "tc_rt.h"

u32 fn_8c05083e(s32 param_1, s32 param_2, u32 param_3)
{
    TcArgs args = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    u32 iVar2;

    if ((u32)param_1 == 0) {
        return 0;
    }
    iVar2 = rd32((u32)param_1 + 0x38);
    if (iVar2 == 0) {
        return 0;
    }
    if (param_2 == 0) {
        wr32(iVar2 + 0x5c, 0);
        return 0;
    }
    if ((rd32(iVar2 + 0x5c) == 0) && (rd32(iVar2 + 0x4c) == 0)) {
        args.r[0] = iVar2;
        args.r[1] = (u32)param_2;
        args.r[2] = param_3;
        (void)tc_call(0x8c06f172u, &args);
    } else {
        args.r[0] = rd32((u32)param_1 + 0x38);
        args.r[1] = (u32)param_2;
        args.r[2] = param_3;
        (void)tc_call(0x8c06f524u, &args);
    }
    args.r[0] = (u32)param_1;
    args.r[1] = param_3;
    return tc_call(0x8c05078cu, &args);
}
