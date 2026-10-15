#include "tc_rt.h"

void fn_8c021cac(s32 param_1)
{
    TcArgs args = { { (u32)param_1 }, { 0 } };

    if ((u32)param_1 == 0) {
        return;
    }
    (void)tc_call(0x8c04b202u, &args);
}
