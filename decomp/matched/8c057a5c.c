#include "tc_rt.h"

void fn_8c057a5c(void)
{
    TcArgs args = {0};
    u32 r0;

    wr32(0x8c0a76d4, rd32(0x8c0a76d4) + 1);
    (void)tc_call(0x8c073536, &args);
    (void)tc_call(0x8c054d78, &args);
    sh4_set_r(14, sh4_r(14));
    (void)tc_call(0x8c0579ce, &args);
    args.r[0] = 0;
    r0 = tc_call(0x8c06cc48, &args);
    wr32(0x8c0fcec4, r0);
    args.r[0] = 0x8c0a79d4;
    (void)tc_call(0x8c06ca60, &args);
}
