#include "tc_rt.h"

u32 fn_8c01d4bc(u32 param_1)
{
    TcArgs args = {0};
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    u32 e;
    u32 f;

    /* Six calls to 8c01ca2c, each with r4 = param_1. Results are spilled to the
     * frame in the original; here they stay in locals a..f. */
    args.r[0] = param_1;
    a = tc_call(0x8c01ca2cu, &args);
    b = tc_call(0x8c01ca2cu, &args);
    c = tc_call(0x8c01ca2cu, &args);
    d = tc_call(0x8c01ca2cu, &args);
    e = tc_call(0x8c01ca2cu, &args);
    f = tc_call(0x8c01ca2cu, &args);

    /* 8c01fec4(r4=a, r5=b, r6=c, r7=d, s0=e, s1=f). */
    args.r[0] = a;
    args.r[1] = b;
    args.r[2] = c;
    args.r[3] = d;
    args.s[0] = e;
    args.s[1] = f;
    (void)tc_call(0x8c01fec4u, &args);

    return 0;
}
