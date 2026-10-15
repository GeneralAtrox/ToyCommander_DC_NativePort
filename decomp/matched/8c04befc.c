#include "tc_rt.h"

void fn_8c04befc(s32 param_1)
{
    u32 base = (u32)param_1;
    u16 v = rd16(base + 0x8);

    if (v == 0x2) {
        wr16(base + 0x8, (u16)0x1);
    }
}
