#include "tc_rt.h"

u32 fn_8c0435d4(s32 param_1, u32 param_2)
{
    TcArgs args = {0};
    u32 r12;

    if (rd32((u32)param_1 + 0x34) == 0) {
        return 0;
    }
    r12 = rd32((u32)param_1 + 0x3c);
    if (r12 == 0) {
        args.r[0] = 0x8c09ff48;
        args.r[1] = 0xa4;
        args.s[0] = 0x8c09ff54;
        (void)tc_call(0x8c0163e6, &args);
    }
    args.r[0] = r12;
    args.r[1] = (u32)param_1 + 0x24;
    args.r[2] = param_2;
    return tc_call(0x8c043490, &args);
}
