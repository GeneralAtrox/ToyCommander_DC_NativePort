#include "tc_rt.h"

u32 fn_8c04c6e4(s32 param_1)
{
    u32 r2;
    u32 r3;

    r2 = 0x8c04c230;
    r3 = 0x8c04c22c;
    wr32((u32)param_1 + 0x28, r3);
    wr32((u32)param_1 + 0x2c, r2);
    r2 = 0x8c04c4aa;
    r3 = 0x8c04c688;
    wr32((u32)param_1 + 0x24, r3);
    wr32((u32)param_1 + 0x30, r2);
    return 0;
}
