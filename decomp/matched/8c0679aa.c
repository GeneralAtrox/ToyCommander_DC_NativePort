#include "tc_rt.h"

s32 fn_8c0679aa(s32 param_1, u32 param_r5)
{
    u32 off = (u32)param_1 * 0x5c;
    u32 base = 0x8c0ff0e4 + off;
    TcArgs args = {0};
    s32 ret;
    u16 v;

    args.r[0] = rd32(base);
    args.r[1] = param_r5;
    ret = (s32)tc_call(0x8c0b10a8, &args);
    if (ret < 0) {
        return 0;
    }
    v = rd16(base + 0x44);
    return (s32)((u32)ret * (u32)v);
}
