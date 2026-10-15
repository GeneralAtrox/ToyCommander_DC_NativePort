#include "tc_rt.h"

void fn_8c05bdd2(s32 param_1, u32 param_2)
{
    TcArgs args = {0};
    u32 base = (u32)param_1;
    u32 cur = base;
    u32 idx = 1;

    do {
        args.r[0] = cur;
        args.r[1] = base + (idx & 0xf) * 12;
        args.r[2] = param_2;
        (void)tc_call(0x8c054958, &args);

        idx += 1;
        args.r[1] = base + (idx & 0xf) * 12;
        cur += 12;
        args.r[0] = cur;
        args.r[2] = param_2;
        (void)tc_call(0x8c054958, &args);

        idx += 1;
        cur += 12;
    } while ((s32)idx < 17);
}
