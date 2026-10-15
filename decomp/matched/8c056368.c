#include "tc_rt.h"

u32 fn_8c056368(s32 param_1, u32 param_2, u32 param_3)
{
    TcArgs args = {0};
    u32 saved;
    u32 result;

    saved = rd32(0x8c0fce00);
    wr32(0x8c0fce00, 1);

    result = 0;
    if (param_1 != 0 && rd32(0x8c0a7788) == 2) {
        args.r[0] = (u32)param_1;
        args.r[1] = param_2;
        args.r[2] = param_3;
        result = tc_call(0x8c0589cc, &args);
    }

    wr32(0x8c0fce00, saved);
    return result;
}
