#include "tc_rt.h"

void fn_8c02c156(void)
{
    TcArgs args;
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r7;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;

    /* sts.l PR,@-r15 ; add #-4,r15 : stack frame, not modelled (no r15 in the API) */

    /* bsr 0x8c02bbc2 (no arguments) */
    args.r[0] = 0;
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    args.fr[0] = 0.0f;
    args.fr[1] = 0.0f;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    args.s[0] = 0;
    args.s[1] = 0;
    args.s[2] = 0;
    args.s[3] = 0;
    args.s[4] = 0;
    args.s[5] = 0;
    args.s[6] = 0;
    args.s[7] = 0;
    (void)tc_call(0x8c02bbc2u, &args);

    /* r5 = 0, r6 = 1, r7 = 0xffff6600 */
    r5 = 0;
    r6 = 1;
    r7 = 0xffff6600u;
    fr7 = rdf32(0x8c02c2f4u);
    fr6 = rdf32(0x8c02c2f8u);
    fr5 = rdf32(0x8c02c2fcu);

    /* r4 = (*(u32 *)0x8c0a729c << 4) + 0x8c0d3f60 + 9 */
    r4 = rd32(0x8c0a729cu);
    r4 = r4 << 2;
    r4 = r4 << 2;
    r4 = r4 + 0x8c0d3f60u;
    r4 = r4 + 9;

    /* fldi1 fr4 (delay slot), then jsr 0x8c02872c
     * stack words: s0 = 0xff11429e (pushed at -16(r15)), s1 = 1 (pushed at -12(r15)) */
    fr4 = 1.0f;
    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    args.fr[3] = fr7;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    args.s[0] = 0xff11429eu;
    args.s[1] = 1;
    args.s[2] = 0;
    args.s[3] = 0;
    args.s[4] = 0;
    args.s[5] = 0;
    args.s[6] = 0;
    args.s[7] = 0;
    (void)tc_call(0x8c02872cu, &args);

    /* delay slot of jsr 0x8c02855e: mov.l r3,@(8,r15) with r3 = 0x7fffffff.
     * Value kept in r4 (mov.l @(8,r15),r4 reads it back below). */
    r4 = 0x7fffffffu;

    /* jsr 0x8c02855e (no arguments) */
    args.r[0] = 0;
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    args.fr[0] = 0.0f;
    args.fr[1] = 0.0f;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    args.s[0] = 0;
    args.s[1] = 0;
    args.s[2] = 0;
    args.s[3] = 0;
    args.s[4] = 0;
    args.s[5] = 0;
    args.s[6] = 0;
    args.s[7] = 0;
    (void)tc_call(0x8c02855eu, &args);

    /* fr8, fr7, fr6, fr5, fr4 from the literal pool */
    fr8 = rdf32(0x8c02c314u);
    fr7 = rdf32(0x8c02c318u);
    fr6 = rdf32(0x8c02c31cu);
    fr5 = rdf32(0x8c02c320u);
    fr4 = rdf32(0x8c02c2e4u);

    /* add #0xc,r15 ; _lds.l @r15+,PR ; jmp 0x8c0511a2 (tail call) */
    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    args.fr[3] = fr7;
    args.fr[4] = fr8;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    args.s[0] = 0;
    args.s[1] = 0;
    args.s[2] = 0;
    args.s[3] = 0;
    args.s[4] = 0;
    args.s[5] = 0;
    args.s[6] = 0;
    args.s[7] = 0;
    (void)tc_call(0x8c0511a2u, &args);
}
