#include "tc_rt.h"

s32 fn_8c06de2c(s32 param_1)
{
    u32 p = (u32)param_1;
    u32 b;

    if (p == 0) {
        return -2;
    }
    b = (u32)rd8(p + 7);
    if ((b & 0x80u) == 0) {
        return -1;
    }
    if ((b & 0x8u) != 0) {
        return 1;
    }
    return 0;
}
