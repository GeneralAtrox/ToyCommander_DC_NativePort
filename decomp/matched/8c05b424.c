#include "tc_rt.h"

u32 fn_8c05b424(u32 param_1)
{
    u32 r4;
    u32 r0;

    r0 = rd8(param_1);
    r4 = param_1;
    if (r0 == 0x0) {
        r4 = param_1 + 0x50;
    } else if (r0 == 0x1) {
        r4 = param_1 + 0x14;
    } else if (r0 == 0x2) {
        r4 = param_1 + 0x34;
    } else if (r0 == 0x3) {
        r4 = param_1 + 0x4 + 0xb8;
    }
    return r4;
}
