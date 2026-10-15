#include "tc_rt.h"

void fn_8c023464(s32 param_1, u32 param_2, u32 param_3, s32 param_4)
{
    TcArgs args;
    u32 base;
    u32 ptr;
    u32 ret;
    u32 value;

    if (param_1 >= 10 || param_1 < 0) {
        return;
    }

    base = 0x8c0cbe48u + (u32)param_1 * 20u;
    ptr = base;
    wr32(ptr, param_2);

    args.r[0] = param_3;
    args.r[1] = ptr + 4u;
    args.r[2] = param_3;
    args.r[3] = (u32)param_4;
    tc_call(0x8c0225eeu, &args);

    if (param_4 > 0) {
        args.r[0] = (u32)param_4;
        ret = tc_call(0x8c040faeu, &args);
        wr32(base + 8u, ret);
    } else {
        wr32(base + 8u, 0u);
    }

    value = rd32(0x8c0a5b7cu + (u32)param_1 * 4u);
    wr32(base + 0xcu, value);
}
