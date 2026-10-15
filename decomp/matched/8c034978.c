#include "tc_rt.h"

u32 fn_8c034978(u32 param_2, s32 param_3, u32 param_4)
{
    u32 sp = 0x8cffe000u;       /* r15 on entry (before the pushes) */
    u32 frame = sp - 0x1c;      /* r15 after the prologue */
    TcArgs args = {0};
    f32 fr0;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;

    wr32(frame + 4, param_2);           /* mov.l r4,@(0x4,r15) */
    wr32(frame, param_4);               /* mov.l r6,@r15 */
    fr6 = rdf32((u32)param_3 + 0x1c);   /* fmov.s @(r0,r13),fr6 */
    fr5 = rdf32((u32)param_3 + 0x10);   /* fmov.s @(r0,r13),fr5 */
    fr4 = rdf32((u32)param_3 + 0x4);    /* fmov.s @(r0,r13),fr4 */

    args.r[0] = frame + 8;              /* mov r15,r4; add #0x8,r4 */
    args.r[1] = (u32)param_3;           /* r5 = r13 */
    args.r[2] = param_4;                /* r6 unchanged */
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    (void)tc_call(0x8c033ebe, &args);   /* bsr 0x8c033ebe */

    args.r[0] = frame + 8;              /* mov r15,r4; add #0x8,r4 */
    args.r[1] = rd32(frame + 4);        /* mov.l @(0x4,r15),r5 */
    fr0 = tc_callf(0x8c0612cc, &args);  /* jsr @r3 (8c0612cc) */

    wrf32(frame - 4, fr0);              /* fmov.s fr0,@-r15 */
    args.r[0] = rd32(frame);            /* mov.l @(0x4,r15),r4 (r15 = frame - 4) */
    fr0 = tc_callf(0x8c0611c8, &args);  /* jsr @r3 (8c0611c8) */

    fr3 = rdf32(frame - 4);             /* fmov.s @r15+,fr3 */
    if (fr0 > fr3) {                    /* fcmp/gt fr3,fr0; bt */
        return 0;
    }
    return 1;
}
