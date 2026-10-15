#include "tc_rt.h"

void fn_8c04a7ec(s32 param_1, u32 param_2)
{
    u32 r3 = (u32)param_1;
    u32 r4 = (u32)param_1;
    u32 r2 = 0x8c0d99a8u;

    r4 = r4 << 2;
    r4 = r4 << 1;
    r4 = r4 + r3;
    r4 = r4 << 2;
    r4 = r4 + r2;
    wr8(r4 + 0x21, (u8)param_2);
    wr8(r4 + 0x23, (u8)1);
}
