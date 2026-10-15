#include "tc_rt.h"

void fn_8c0552ec(s32 param_1, u32 param_r5)
{
    TcArgs args = {0};
    u32 base = (u32)param_1;

    /* bsr 0x8c05518e: r4 and r5 are still the entry values (delay slot only copies r4 to r13) */
    args.r[0] = (u32)param_1;
    args.r[1] = param_r5;
    (void)tc_call(0x8c05518eu, &args);

    /* mov.b @(0x7,r13) / or #0x4 / mov.b store */
    wr8(base + 0x7u, (u8)(rd8(base + 0x7u) | 0x4u));

    /* mov.b @(0xa,r13) / or #0x10 / mov.b store */
    wr8(base + 0xau, (u8)(rd8(base + 0xau) | 0x10u));

    /* mov.b @(0xa,r13) / and #0xf7 / mov.b store */
    wr8(base + 0xau, (u8)(rd8(base + 0xau) & 0xf7u));
}
