#include "tc_rt.h"

f32 fn_8c039028(u32 param_r4, u32 param_r5, s32 param_r6)
{
    TcArgs a;
    TcArgs b;
    f32 fr0;
    f32 fr4;
    u32 r13;

    /* stack frame: r4 and r5 are spilled to @r15 and @(4,r15) */
    wr32(0x8cffdff0u, param_r4);
    wr32(0x8cffdff4u, param_r5);

    /* r13 = r6 + 4; call 0x8c063198(r5, r4, r13) */
    r13 = (u32)param_r6 + 4u;
    a.r[0] = param_r5;
    a.r[1] = param_r4;
    a.r[2] = r13;
    a.r[3] = 0u;
    tc_call(0x8c063198u, &a);

    /* call 0x8c0612e4(r4) */
    b.r[0] = param_r4;
    b.r[1] = 0u;
    b.r[2] = 0u;
    b.r[3] = 0u;
    fr0 = tc_callf(0x8c0612e4u, &b);

    fr0 = sh4_fsqrt_rm(fr0);
    fr4 = fr0;
    /* fmov.s @(r0,r13),fr0 with r0 = 12 */
    fr0 = rdf32(r13 + 12u);
    fr0 = fr0 * fr4;
    return fr0;
}
