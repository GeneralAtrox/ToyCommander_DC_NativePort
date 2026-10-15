#include "tc_rt.h"

void fn_8c03632e(s32 param_2)
{
    TcArgs args = { { 0, 0, 0, 0 }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    u32 base = (u32)param_2;
    u32 saved_r3;
    u32 r12;
    u32 r5;
    u32 r6;
    f32 fr0;

    /* mov.w #0x108,r0; mov.l @(r0,r13),r3; saved to @r15 for the delay slot below */
    saved_r3 = rd32(base + 0x108);
    /* mov.w #0x10c,r0; mov.l @(r0,r13),r12 */
    r12 = rd32(base + 0x10c);
    /* add r12,r4 (r4 = 0x174) ; jsr fn_8c01491e */
    args.r[0] = 0x174 + r12;
    fr0 = tc_callf(0x8c01491e, &args);
    /* mov #0x64,r0; mov.l @(r0,r13),r6; and r3(0x8000),r6 */
    r6 = rd32(base + 0x64) & 0x8000;
    /* mov.w #0x2c0,r0; mov.l @(r0,r12),r5 */
    r5 = rd32(r12 + 0x2c0);
    /* fmov fr0,fr4 ; mov.l @r15,r4 (delay slot) ; jsr fn_8c014318 */
    args.fr[0] = fr0;
    args.r[0] = saved_r3;
    args.r[1] = r5;
    args.r[2] = r6;
    (void)tc_call(0x8c014318, &args);
    /* mov r13,r4 ; bra fn_8c0362ee (tail call) */
    args.r[0] = base;
    (void)tc_call(0x8c0362ee, &args);
}
