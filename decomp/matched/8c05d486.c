#include "tc_rt.h"

u32 fn_8c05d486(s32 param_1)
{
    TcArgs args = {{0}};

    args.r[0] = (u32)param_1;
    if (rd32((u32)param_1 + 0x34) != 0) {
        if (tc_call(0x8c05d050, &args) != 0) {
            args.r[0] = (u32)param_1;
            (void)tc_call(0x8c05cf50, &args);
            return 1;
        }
    }
    return 0;
}
