#include "tc_rt.h"

void fn_8c055756(u32 param_1, u32 param_2, u32 param_3)
{
    u32 r4 = param_3;

    if (r4 == 0) {
        r4 = 0x8c0fc5dc;
    }
    wr32(r4 + 0x81c, param_1);
    wr32(r4 + 0x820, param_2);
}
