#include "tc_rt.h"

void fn_8c05664c(s32 param_1)
{
    TcArgs args = {0};

    if (param_1 != 0) {
        if (rd32(0x8c0a7788u) == 2u) {
            args.r[0] = (u32)param_1;
            (void)tc_call(0x8c058d26u, &args);
        }
        args.r[0] = (u32)param_1;
        (void)tc_call(0x8c04f102u, &args);
    }
}
