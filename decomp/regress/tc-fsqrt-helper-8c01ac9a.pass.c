#include "tc_rt.h"

/* fsqrt fr4 is sh4_fsqrt_rm (FPSCR.RM as the game sets it). Batch-6 fixture: the matched C of batch 5 with its own
 * round-to-nearest square root replaced by the helper. */
void fn_8c01ac9a(u32 param_1, u32 param_2)
{
    /* r15 at entry is 0x8cffe000. sts.l PR,@-r15 then add #-0x20,r15 give the frame base. */
    u32 r15 = 0x8cffe000u - 0x24u;
    u32 fpul;
    u32 i;
    TcArgs args = {0};
    f32 fr0 = 0.0f;
    f32 fr1 = 0.0f;
    f32 fr2 = 0.0f;
    f32 fr3 = 0.0f;
    f32 fr4 = 0.0f;
    f32 fr5 = 0.0f;

    /* mov.l r4,@(0x14,r15); mov.l r5,@(0x10,r15) */
    wr32(r15 + 0x14, param_1);
    wr32(r15 + 0x10, param_2);
    /* fmov.s @r3,fr3 with r3 = param_1; fmov fr3,@(0x1c,r15) */
    fr3 = rdf32(param_1);
    wrf32(r15 + 0x1c, fr3);
    /* fmov.s @r3,fr3 with r3 = param_2; fmov fr3,@(0x18,r15) */
    fr3 = rdf32(param_2);
    wrf32(r15 + 0x18, fr3);
    /* r3 = r4 = r15 + 0x18; mov.l r3,@r15 */
    wr32(r15, r15 + 0x18);
    fr3 = 1.0f; /* fldi1 */
    fr5 = rdf32(r15 + 0x18); /* fmov.s @r4+,fr5 */
    fr5 = fr5 * fr5; /* fmul fr5,fr5 */
    fr4 = rdf32(r15 + 0x1c); /* fmov.s @r4,fr4 */
    fr0 = fr4; /* fmov fr4,fr0 */
    fr5 = fr0 * fr4 + fr5; /* fmac fr0,fr4,fr5 */
    fr4 = fr5; /* fmov fr5,fr4 */
    fr4 = sh4_fsqrt_rm(fr4); /* fsqrt fr4 */
    fr2 = fr4; /* fmov fr4,fr2 */
    wrf32(r15 + 4, fr4); /* bf/s delay slot: fmov fr4,@(r0,r15) with r0 = 4 */
    if (1.0f > fr2) {
        /* LAB_8c01acd4 */
        wr32(r15, r15 + 0x18); /* mov.l r2,@r15 */
        fr4 = rdf32(r15 + 0x18); /* fmov.s @r4+,fr4 */
        fr5 = rdf32(r15 + 0x1c); /* jsr delay slot: fmov.s @r4,fr5 */
        args.r[0] = r15 + 0x1c; /* r4 at the jsr */
        args.r[1] = param_2; /* r5 is not written before the jsr */
        args.fr[0] = fr4;
        args.fr[1] = fr5;
        for (i = 0; i < 8; i++) {
            args.s[i] = rd32(r15 + 4 * i);
        }
        fr0 = tc_callf(0x8c067fe0u, &args); /* jsr @r3 (r3 = 0x8c067fe0) */

        fr3 = rdf32(0x8c01adb8u); /* mova 0x8c01adb8,r0; fmov.s @r0,fr3 */
        fr0 = fr0 * fr3; /* fmul fr3,fr0 */
        fpul = (u32)sh4_ftrc(fr0); /* ftrc fr0,FPUL; sts FPUL,r3 */
        wr32(r15, fpul); /* mov.l r3,@r15 */
        fr5 = rdf32(r15 + 4); /* fmov.s @(r0,r15),fr5 with r0 = 4 */
        fr3 = fr5; /* fmov fr5,fr3 */
        fr3 = fr3 * fr5; /* fmul fr5,fr3 */
        fr0 = rdf32(0x8c01adbcu); /* mova 0x8c01adbc,r0; fmov.s @r0,fr0 */
        fr2 = fr5; /* fmov fr5,fr2 */
        /* lds r1,FPUL: r1 is the value just stored at @r15, so FPUL = fpul */
        fr3 = fr3 * fr5; /* fmul fr5,fr3 */
        fr2 = fr0 * fr3 + fr2; /* fmac fr0,fr3,fr2 */
        fr3 = rdf32(0x8c01adc0u); /* mova 0x8c01adc0,r0; fmov.s @r0,fr3 */
        sh4_fsca(fpul, &fr0, &fr1); /* fsca FPUL,dr0 */
        fr4 = fr2; /* fmov fr2,fr4 */
        fr4 = fr4 * fr3; /* fmul fr3,fr4 */
        wrf32(r15 + 8, fr0); /* fmov.s fr0,@r2 with r2 = r15 + 8 */
        wrf32(r15 + 0xc, fr1); /* fmov.s fr1,@r3 with r3 = r15 + 0xc */
        fr2 = rdf32(r15 + 0xc); /* fmov.s @(r0,r15),fr2 with r0 = 0xc */
        fr1 = fr4; /* fmov fr4,fr1 */
        fr1 = fr1 * fr2; /* fmul fr2,fr1 */
        wrf32(rd32(r15 + 0x14), fr1); /* mov.l @(0x14,r15),r3; fmov.s fr1,@r3 */
        fr2 = rdf32(r15 + 8); /* fmov.s @(r0,r15),fr2 with r0 = 8 */
        fr4 = fr4 * fr2; /* fmul fr2,fr4 */
        wrf32(rd32(r15 + 0x10), fr4); /* mov.l @(0x10,r15),r3; fmov.s fr4,@r3 */
    }
}
