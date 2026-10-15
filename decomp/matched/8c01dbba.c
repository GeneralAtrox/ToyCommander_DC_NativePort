#include "tc_rt.h"

u32 fn_8c01dbba(u32 param_1)
{
    TcArgs args = { { 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0 } };
    u32 a;
    u32 b;

    /* jsr 0x8c01ca2c with r4 = param_1; result kept in r0 (stored to stack) */
    args.r[0] = param_1;
    a = tc_call(0x8c01ca2cu, &args);

    /* jsr 0x8c01ca2c again with r4 = param_1 (reloaded from stack) */
    args.r[0] = param_1;
    b = tc_call(0x8c01ca2cu, &args);

    /* jsr 0x8c0208e0 with r4 = a (reloaded from stack), r5 = b */
    args.r[0] = a;
    args.r[1] = b;
    (void)tc_call(0x8c0208e0u, &args);

    return 0;
}
