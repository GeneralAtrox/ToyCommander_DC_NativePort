#include "tc_rt.h"

void fn_8c05c5e6(u32 param_1)
{
    TcArgs args = {0};
    u32 r2;

    args.r[0] = rd32(param_1);
    (void)tc_call(0x8c0738ac, &args);
    r2 = rd32(param_1 + 4);
    if (r2 != 0) {
        args.r[0] = rd32(param_1 + 4);
        (void)tc_call(0x8c0566f4, &args);
    }
}
