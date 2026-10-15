#include "tc_rt.h"

void fn_8c04aaf4(s32 param_1)
{
    TcArgs args = {{0}};
    TcArgs tail_args = {{0}};
    u32 field;

    if (param_1 == 0) {
        return;
    }
    field = rd32((u32)param_1 + 0x14u);
    if (field != 0) {
        args.r[0] = field;
        (void)tc_call(0x8c049f16u, &args);
    }
    tail_args.r[0] = (u32)param_1;
    (void)tc_call(0x8c04f102u, &tail_args);
    return;
}
