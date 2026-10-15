#include "tc_rt.h"

u32 fn_8c04f60c(u32 param_1)
{
    TcArgs args = {{0, 0, 0, 0}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    u32 r1;
    u32 r4;
    u32 b4;
    u32 b5;
    u32 b6;

    r1 = rd32(0x8c0fc100) + 1000;
    r4 = rd32(0x8c0a76c4);
    args.r[1] = 0x8c0fc100;
    if (r4 > r1) {
        wr32(0x8c0fc100, r4);
        args.r[0] = r4;
        (void)tc_call(0x8c0b427c, &args);
        args.r[0] = 0x8c0fc0f4;
        (void)tc_call(0x8c0b42a6, &args);
    }

    /* Bytes at 0x8c0fc0f4 + 4..6 are pushed as stack arguments of the format call,
       in the order 6, 5, 4 (so @(0,r15) = fmt, @(4) = b4, @(8) = b5, @(12) = b6). */
    b6 = rd8(0x8c0fc0fa);
    b5 = rd8(0x8c0fc0f9);
    b4 = rd8(0x8c0fc0f8);
    args.r[0] = param_1;
    args.s[0] = 0x8c0a0514;
    args.s[1] = b4;
    args.s[2] = b5;
    args.s[3] = b6;
    (void)tc_call(0x8c06829c, &args);
    return param_1;
}
