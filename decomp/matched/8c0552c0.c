#include "tc_rt.h"

void fn_8c0552c0(u32 param_1, u32 param_r5)
{
    TcArgs args = { { param_1, param_r5 }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };

    tc_call(0x8c05514c, &args);
    wr8(param_1, (u8)(rd8(param_1) | 0x2));
    wr8(param_1 + 0x7, (u8)(rd8(param_1 + 0x7) | 0x4));
    wr8(param_1 + 0xa, (u8)(rd8(param_1 + 0xa) | 0x10));
    wr8(param_1 + 0xa, (u8)(rd8(param_1 + 0xa) & 0xf7));
}
