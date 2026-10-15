#include "tc_rt.h"

/* jsr @r12 (0x8c058360). r4 = r15+0x50 is set in the delay slot, r5/r6/r7 as the original has them.
 * fr4..fr7 are the current float registers; fr8..fr11 are not set by the original. */
static void call_8c058360(u32 sp, u32 r5, u32 r6, u32 r7, f32 fr4, f32 fr5, f32 fr6, f32 fr7)
{
    TcArgs a = { { sp + 0x50, r5, r6, r7 }, { fr4, fr5, fr6, fr7, 0.0f, 0.0f, 0.0f, 0.0f }, { 0 } };
    u32 i;

    for (i = 0; i < 8; i++) {
        a.s[i] = rd32(sp + 4 * i);
    }
    (void)tc_call(0x8c058360u, &a);
}

void fn_8c029034(u32 param_r4, u32 param_r5, u32 param_r6, u32 param_r7, f32 param_fr4, f32 param_fr5)
{
    /* r15 = 0x8cffe000 at entry; 7 pushes (0x1c) and add #-0x80 leave the frame base here.
     * The saved-register pushes are not modeled: their entry values are not inputs. */
    u32 sp = 0x8cffe000u - 0x9cu;
    u32 r9 = param_r4;
    u32 r8 = 0;
    s32 r10;
    f32 fr0 = 0.0f;
    f32 fr1 = 0.0f;
    f32 fr2 = 0.0f;
    f32 fr3 = 0.0f;
    f32 fr4 = param_fr4;
    f32 fr5 = param_fr5;
    f32 fr6 = 0.0f;
    f32 fr7 = 0.0f;

    /* 8c029048..8c02905a */
    wrf32(sp + 0x04, fr4);
    wrf32(sp + 0x00, fr5);
    wr32(sp + 0x4c, param_r5);
    wr32(sp + 0x08, param_r6);
    wr32(sp + 0x0c, param_r7);

    /* 8c02905e..8c02909e */
    fr3 = rdf32(sp + 0x04);
    wrf32(sp + 0x68, fr3);
    fr3 = 0.0f;
    wrf32(sp + 0x6c, fr3);
    fr7 = rdf32(r9);
    fr5 = rdf32(sp + 0x68);
    fr4 = rdf32(r9 + 4);
    fr6 = rdf32(sp + 0x6c);
    fr5 = fr5 + fr7;
    fr6 = fr6 + fr4;
    wrf32(sp + 0x68, fr5);
    wrf32(sp + 0x6c, fr6);
    fr3 = rdf32(sp + 0x00);
    wrf32(sp + 0x60, fr3);
    fr3 = 0.0f;
    wrf32(sp + 0x64, fr3);
    fr7 = rdf32(r9);
    fr6 = rdf32(sp + 0x60);
    fr4 = rdf32(r9 + 4);
    fr5 = rdf32(sp + 0x64);
    fr6 = fr6 + fr7;
    fr5 = fr5 + fr4;
    wrf32(sp + 0x60, fr6);
    wrf32(sp + 0x64, fr5);

    /* bra 0x8c029294, delay slot mov #0x24,r10 */
    r10 = 0x24;
    while (r10 > 0) {
        /* 8c0290a4..8c0290d2: angle step, fsca, copy and store sin/cos */
        r8 = r8 + 0x71c;
        sh4_fsca(r8, &fr0, &fr1);
        wr32(sp + 0x70, rd32(sp + 0x68));
        wr32(sp + 0x74, rd32(sp + 0x6c));
        wrf32(sp + 0x7c, fr0);
        wrf32(sp + 0x78, fr1);

        /* 8c0290d4..8c029102 */
        fr5 = rdf32(sp + 0x78);
        fr6 = rdf32(sp + 0x04);
        fr4 = rdf32(sp + 0x7c);
        fr5 = fr5 * fr6;
        fr4 = fr4 * fr6;
        wrf32(sp + 0x68, fr5);
        wrf32(sp + 0x6c, fr4);
        fr7 = rdf32(r9);
        fr6 = rdf32(sp + 0x68);
        fr4 = rdf32(r9 + 4);
        fr5 = rdf32(sp + 0x6c);
        fr6 = fr6 + fr7;
        fr5 = fr5 + fr4;
        wrf32(sp + 0x68, fr6);
        wrf32(sp + 0x6c, fr5);

        /* 8c029108..8c02912c: literal pool float at 0x8c02926c is read like the original's fmov.s @r0 */
        fr3 = rdf32(0x8c02926cu);
        wrf32(sp + 0x38, fr3);
        fr3 = rdf32(r9 + 4);
        wrf32(sp + 0x34, fr3);
        fr3 = rdf32(r9);
        wrf32(sp + 0x44, fr3);
        fr3 = 0.0f;
        wrf32(sp + 0x50, fr3);
        fr2 = rdf32(sp + 0x44);
        wrf32(sp + 0x54, fr2);
        fr3 = rdf32(sp + 0x34);
        wrf32(sp + 0x58, fr3);
        fr3 = rdf32(sp + 0x38);
        wrf32(sp + 0x5c, fr3);
        call_8c058360(sp, param_r5, 0xe0000000u, param_r7, fr4, fr5, fr6, fr7);

        /* 8c029144..8c02917c */
        fr3 = rdf32(0x8c02926cu);
        wrf32(sp + 0x2c, fr3);
        fr3 = rdf32(sp + 0x74);
        wrf32(sp + 0x10, fr3);
        fr3 = rdf32(sp + 0x70);
        wrf32(sp + 0x30, fr3);
        fr3 = 0.0f;
        wrf32(sp + 0x50, fr3);
        fr2 = rdf32(sp + 0x30);
        wrf32(sp + 0x54, fr2);
        fr3 = rdf32(sp + 0x10);
        wrf32(sp + 0x58, fr3);
        fr3 = rdf32(sp + 0x2c);
        wrf32(sp + 0x5c, fr3);
        call_8c058360(sp, param_r6, 0xe0000000u, param_r7, fr4, fr5, fr6, fr7);

        /* 8c029184..8c0291be */
        fr3 = rdf32(0x8c02926cu);
        wrf32(sp + 0x20, fr3);
        fr3 = rdf32(sp + 0x6c);
        wrf32(sp + 0x24, fr3);
        fr3 = rdf32(sp + 0x68);
        wrf32(sp + 0x28, fr3);
        fr3 = 0.0f;
        wrf32(sp + 0x50, fr3);
        fr2 = rdf32(sp + 0x28);
        wrf32(sp + 0x54, fr2);
        fr3 = rdf32(sp + 0x24);
        wrf32(sp + 0x58, fr3);
        fr3 = rdf32(sp + 0x20);
        wrf32(sp + 0x5c, fr3);
        call_8c058360(sp, param_r6, 0xe0000000u, param_r7, fr4, fr5, fr6, fr7);

        /* 8c0291c6..8c029200 */
        fr3 = rdf32(0x8c02926cu);
        wrf32(sp + 0x1c, fr3);
        fr3 = rdf32(sp + 0x64);
        wrf32(sp + 0x18, fr3);
        fr3 = rdf32(sp + 0x60);
        wrf32(sp + 0x14, fr3);
        fr3 = 0.0f;
        wrf32(sp + 0x50, fr3);
        fr2 = rdf32(sp + 0x14);
        wrf32(sp + 0x54, fr2);
        fr3 = rdf32(sp + 0x18);
        wrf32(sp + 0x58, fr3);
        fr3 = rdf32(sp + 0x1c);
        wrf32(sp + 0x5c, fr3);
        call_8c058360(sp, param_r7, 0xe0000000u, param_r7, fr4, fr5, fr6, fr7);

        /* 8c02920c..8c029262 */
        fr5 = rdf32(sp + 0x78);
        fr6 = rdf32(sp + 0x00);
        fr4 = rdf32(sp + 0x7c);
        fr5 = fr5 * fr6;
        fr4 = fr4 * fr6;
        wrf32(sp + 0x60, fr5);
        wrf32(sp + 0x64, fr4);
        fr7 = rdf32(r9);
        fr6 = rdf32(sp + 0x60);
        fr4 = rdf32(r9 + 4);
        fr5 = rdf32(sp + 0x64);
        fr6 = fr6 + fr7;
        fr5 = fr5 + fr4;
        wrf32(sp + 0x60, fr6);
        wrf32(sp + 0x64, fr5);
        fr3 = rdf32(0x8c02926cu);
        wrf32(sp + 0x48, fr3);
        fr3 = rdf32(sp + 0x64);
        wrf32(sp + 0x40, fr3);
        fr3 = rdf32(sp + 0x60);
        wrf32(sp + 0x3c, fr3);
        fr3 = 0.0f;
        wrf32(sp + 0x50, fr3);
        fr2 = rdf32(sp + 0x3c);
        wrf32(sp + 0x54, fr2);

        /* 8c029278..8c02928e */
        fr3 = rdf32(sp + 0x40);
        wrf32(sp + 0x58, fr3);
        fr3 = rdf32(sp + 0x48);
        wrf32(sp + 0x5c, fr3);
        call_8c058360(sp, param_r7, 0xf0000000u, param_r7, fr4, fr5, fr6, fr7);

        r10 = r10 - 1;
    }
}
