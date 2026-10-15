#include "tc_rt.h"

void fn_8c057a86(s32 param_1)
{
    TcArgs a = {{0, 0, 0, 0}, {0}};
    u32 r;

    if (param_1 != 0) {
        wr32(0x8c0a76d4, rd32(0x8c0a76d4) + 1);
        tc_call(0x8c073536, &a);
        tc_call(0x8c054d78, &a);
    }
    tc_call(0x8c0579ce, &a);
    a.r[0] = (u32)(param_1 == 0);
    r = tc_call(0x8c06cc48, &a);
    wr32(0x8c0fcec4, r);
    a.r[0] = 0x8c0a79d4;
    tc_call(0x8c06ca60, &a);
}
