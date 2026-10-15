#include "tc_rt.h"

void fn_8c020840(s32 param_1, s32 param_2, u32 param_3, u32 param_r6, u32 param_r7)
{
    TcArgs args;
    u32 idx;
    u32 tbl;
    u32 node;
    u32 info;

    if (param_1 == 0 || param_2 == 0) {
        return;
    }
    idx = (u32)param_1;
    if (param_1 == -1) {
        idx = rd32(0x8c0a72bc);
    }
    tbl = rd32(rd32(0x8c0c78a0) + 0x1c8);
    node = rd32(tbl + ((idx - 1) << 2));
    if ((s32)rd32(rd32(node + 0x100)) < 2) {
        return;
    }
    info = rd32(node + 0x108);
    args.r[0] = info + 0x24;
    args.r[1] = (u32)param_2;
    args.r[2] = param_r6;
    args.r[3] = param_r7;
    /* Stack words at the call: @(0,r15) is param_3 (the callee's 5th argument), @(4,r15) is info. */
    args.s[0] = param_3;
    args.s[1] = info;
    tc_call(0x8c010f98, &args);
}
