#include "tc_rt.h"

void fn_8c01fb06(s32 param_1, u32 param_2)
{
    TcArgs args = {0};
    u8 flags;

    tc_call(0x8c04b23c, &args);

    wr8(0x8c0a4130, 0);
    flags = rd8(0x8c0a4130);
    if (param_1 == 0) {
        flags = (u8)(flags | 2);
    }
    else {
        flags = (u8)(flags | 1);
    }
    wr8(0x8c0a4130, flags);
    wr32(0x8c0a5adc, param_2);
}
