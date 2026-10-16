#include "tc_rt.h"

s32 fn_8c01c6d0(u32 param_2)
{
    TcArgs a = { { param_2, 0, 0, 0 }, { 0 }, { 0 }, { 0 } };
    TcArgs b = { { 0, 0, 0, 0 }, { 0 }, { 0 }, { 0 } };
    TcArgs c = { { 0, 0, 0, 0 }, { 0 }, { 0 }, { 0 } };
    u32 r0;
    f32 fr0;

    /* sts.l PR,@-r15 writes PR at 0x8cffdffc; PR is not exposed by tc_rt.h, so that slot is not written. */
    wr32(0x8cffdff4u, param_2);            /* mov.l r4,@r15 (delay slot of bsr) */
    r0 = tc_call(0x8c01ca2cu, &a);         /* bsr 0x8c01ca2c */
    wr32(0x8cffdff8u, r0);                 /* mov.l r0,@(0x4,r15) */

    b.r[0] = rd32(0x8cffdff4u);            /* mov.l @r15,r4 (delay slot of bsr) */
    fr0 = tc_callf(0x8c01c0e8u, &b);       /* bsr 0x8c01c0e8 */

    c.r[0] = rd32(0x8c0a72bcu);            /* mov.l @r3,r4 (global 0x8c0a72bc) */
    c.r[1] = rd32(0x8cffdff8u);            /* mov.l @(0x4,r15),r5 */
    c.fr[0] = fr0;                         /* fmov fr0,fr4 */
    return (s32)tc_call(0x8c020276u, &c);              /* jmp @r2 (tail call, void result) */
}
