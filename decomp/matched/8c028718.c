#include "tc_rt.h"

void fn_8c028718(u32 param_r4, u32 param_r5)
{
    TcArgs args = {{param_r4, param_r5, 0, 0}, {0}};

    (void)tc_call(0x8c067966, &args);
}
