#include "tc_rt.h"

u32 fn_8c01e74c(u32 param_2)
{
    /* r15 at entry is 0x8cffe000; the prologue pushes r13 and PR (8 bytes) and then
     * subtracts 0x14 for locals, so the frame base is entry r15 - 0x1c. */
    u32 frame = 0x8cffe000u - 0x1cu;
    TcArgs call_args = { { param_2, 0, 0, 0 }, { 0 }, { 0 }, { 0 } };
    TcArgs g_args = { { 0, 0, 0, 0 }, { 0 }, { 0 }, { 0 } };
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    u32 e;
    f32 fr0;

    a = tc_call(0x8c01ca2cu, &call_args);
    wr32(frame, a);
    b = tc_call(0x8c01ca2cu, &call_args);
    wr32(frame + 4u, b);
    c = tc_call(0x8c01ca2cu, &call_args);
    wr32(frame + 8u, c);
    d = tc_call(0x8c01ca2cu, &call_args);
    wr32(frame + 0xcu, d);
    e = tc_call(0x8c01ca2cu, &call_args);
    wr32(frame + 0x10u, e);

    /* fr0 is needed afterwards (fmov fr0,fr4), so this call is made through tc_callf. */
    fr0 = tc_callf(0x8c01c0e8u, &call_args);

    /* mov.l r2,@-r15: the stack argument of the final call, at frame - 4. */
    wr32(frame - 4u, e);

    g_args.r[0] = a;
    g_args.r[1] = b;
    g_args.r[2] = c;
    g_args.r[3] = d;
    g_args.fr[0] = fr0;
    g_args.s[0] = e;
    (void)tc_call(0x8c025b54u, &g_args);

    return 0;
}
