#include "tc_rt.h"

u32 fn_8c0508b8(s32 param_1, s32 param_2, s32 param_3, u32 param_4)
{
    u32 r13;
    TcArgs args = {{0}};

    if (param_1 == 0) {
        return 0;
    }
    if (rd32((u32)param_1 + 0x38u) == 0) {
        return 0;
    }
    r13 = rd32((u32)param_1 + 0x38u);

    if (param_2 == 0) {
        if (param_3 == 0) {
            wr32(r13 + 0x5cu, 0);
            wr32(r13 + 0x930u, 0);
        }
        return 0;
    }
    if (param_3 == 0) {
        return 0;
    }

    if ((rd32(r13 + 0x5cu) == 0 || rd32(r13 + 0x930u) == 0) && rd32(r13 + 0x4cu) == 0) {
        /* call 8c06f1ec(r13, r5, r6, r7) */
        args.r[0] = r13;
        args.r[1] = (u32)param_2;
        args.r[2] = (u32)param_3;
        args.r[3] = param_4;
        (void)tc_call(0x8c06f1ecu, &args);
    } else {
        /* call 8c06f580([param_1+0x38], r5, r6, r7) */
        args.r[0] = rd32((u32)param_1 + 0x38u);
        args.r[1] = (u32)param_2;
        args.r[2] = (u32)param_3;
        args.r[3] = param_4;
        (void)tc_call(0x8c06f580u, &args);
    }

    /* tail call 8c05078c(param_1, param_4) */
    args.r[0] = (u32)param_1;
    args.r[1] = param_4;
    args.r[2] = (u32)param_3;
    args.r[3] = param_4;
    return tc_call(0x8c05078cu, &args);
}
