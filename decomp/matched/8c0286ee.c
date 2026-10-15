#include "tc_rt.h"

void fn_8c0286ee(u32 param_1, u32 param_2)
{
    u32 r4 = param_1;

    if (r4 == 0) {
        r4 = 0x8c0fc35cu;
    }
    wr32(r4 + 0xc, param_2);
}
