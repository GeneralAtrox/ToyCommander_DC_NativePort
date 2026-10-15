#include "tc_rt.h"

u32 fn_8c05d628(s32 param_3, u32 param_4, u32 param_5)
{
    TcArgs args = { { 0 }, { 0 }, { 0 }, { 0 } };
    u32 p = (u32)param_3;
    u32 r0;
    f32 fr5;
    f32 fr6;
    f32 fr7;

    /* r15 at entry is 0x8cffe000; the frame is at and below it (sp = r15 - 0x14 after the prologue). */
    wr32(0x8cffdff4u, param_5);         /* mov.l r6,@(0x8,r15) */
    wr32(0x8cffdff0u, param_4);         /* mov.l r5,@(0x4,r15) */
    wr32(0x8cffdfecu, 0x8c05e932u);     /* mov.l r3,@r15 */

    args.r[0] = p;                      /* r4 = r13 = param_3 */
    args.r[1] = param_5;                /* r5 = @(0x8,r15) */
    args.r[2] = param_4;                /* r6 = @(0x4,r15) */
    args.s[0] = 0x8c05e932u;
    args.s[1] = param_4;
    args.s[2] = param_5;

    r0 = tc_call(0x8c05e932u, &args);   /* jsr @r2 */
    if (r0 == 0) {
        return 0;                       /* LAB_8c05d646: r4 = 0, r0 = r4 */
    }

    /* LAB_8c05d64a: negate the three floats at +0xc, +0x10, +0x14 */
    fr6 = rdf32(p + 0xcu);
    fr5 = rdf32(p + 0x10u);
    fr7 = rdf32(p + 0x14u);
    fr6 = -fr6;
    fr5 = -fr5;
    fr7 = -fr7;
    wrf32(p + 0x14u, fr7);
    wrf32(p + 0x10u, fr5);
    wrf32(p + 0xcu, fr6);
    return 1;                           /* mov #0x1,r4; mov r4,r0 */
}
