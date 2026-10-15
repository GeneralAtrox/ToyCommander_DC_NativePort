#include "tc_rt.h"

u32 fn_8c04993c(u32 param_1, s32 param_2)
{
    TcArgs args;
    u32 base = (u32)param_2;
    s32 count = (s32)rd32(base + 0x48);
    u32 cursor = base + 0x4c;

    while (count > 0) {
        args.r[0] = param_1;
        args.r[1] = base + 0xc;
        args.r[2] = cursor;
        if (tc_call(0x8c05dbc2, &args) != 0) {
            return 1;
        }
        args.r[0] = cursor;
        cursor = tc_call(0x8c05b424, &args);
        count = count - 1;
    }
    return 0;
}
