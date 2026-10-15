#include "tc_rt.h"

void fn_8c04d53a(s32 param_1)
{
    TcArgs args = {0};
    u32 target;
    u32 ret;

    if (param_1 != -0x17 && param_1 != -0x21) {
        return;
    }
    if (rd32(0x8c0a7590) == 0) {
        return;
    }
    if (rd32(0x8c0a759c) != 0) {
        return;
    }
    wr32(0x8c0a759c, 1);
    target = rd32(0x8c0a7590);
    ret = tc_call(target, &args);
    if (ret == 1) {
        wr32(0x8c0fc0c4, rd32(0x8c0fc0c4) | 2);
        args.r[0] = 0;
        tc_call(0x8c04ea24, &args);
    }
    wr32(0x8c0a759c, 0);
}
