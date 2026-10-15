#include "tc_rt.h"

s32 fn_8c041156(s32 param_1)
{
    TcArgs args = { { 0, 0, 0, 0 }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    u32 ret;
    u32 sum;

    args.r[0] = (u32)param_1;
    ret = tc_call(0x8c04f0cc, &args);
    wr32(0x8c0d6474, ret);
    if (ret == 0) {
        return 0;
    }
    wr32(0x8c0d644c, ret);
    sum = rd32(0x8c0d6474) + (u32)param_1;
    wr32(0x8c0d6450, sum);
    return param_1;
}
