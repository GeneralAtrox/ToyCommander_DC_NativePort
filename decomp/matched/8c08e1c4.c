#include "tc_rt.h"

void fn_8c08e1c4(s32 param_1)
{
    u32 r4 = (u32)param_1;

    if (r4 != 0u) {
        wr32(r4 + 0x18u, 0u);
    }
}
