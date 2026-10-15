#include "tc_rt.h"

/* Clears the register arguments and copies the guest stack words @(0,sp)..@(28,sp) into s[]. */
static void begin_args(TcArgs *args, u32 sp)
{
    u32 i;

    for (i = 0; i < 4; i++) {
        args->r[i] = 0;
    }
    for (i = 0; i < 8; i++) {
        args->fr[i] = 0.0f;
        args->s[i] = rd32(sp + 4 * i);
    }
}

void fn_8c05c49c(s32 param_r4, u32 param_r5)
{
    /* r15 in the body: 0x8cffe000 - 0x18 (r9..r13, PR pushed) - 0x34 */
    u32 sp = 0x8cffe000u - 0x4cu;
    u32 r10 = (u32)param_r4;
    u32 r9;
    u32 r11;
    u32 r2;
    u32 r3;
    f32 fa;
    f32 fb;
    f32 fr2;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 fr9;
    TcArgs a;

    wr32(sp, param_r5);                     /* 8c05c4ac: mov.l r5,@r15 */
    r3 = rd32(r10 + 0x34);                  /* 8c05c4ae */
    if (r3 == 0) {
        return;
    }
    r9 = rd32(r10 + 0x44);                  /* 8c05c4b6 */
    if (r9 == 0) {
        return;
    }

    /* LAB_8c05c4bc */
    begin_args(&a, sp);
    a.r[0] = 0x8c0fd58cu;
    tc_callf(0x8c061498u, &a);
    r11 = 0;

    for (;;) {
        /* LAB_8c05c586 */
        r3 = rd32(r10 + 0x34);
        r2 = rd32(r3 + 0x40);
        if (r11 >= r2) {
            break;
        }

        /* LAB_8c05c4e4 */
        fr9 = rdf32(r9 + 0x24);
        fr6 = rdf32(r10 + 0x24);
        fr8 = rdf32(r9 + 0x28);
        fr7 = rdf32(r10 + 0x28);
        fr5 = rdf32(r9 + 0x2c);
        fr4 = rdf32(r10 + 0x2c);
        fr9 = fr9 + fr6;
        fr8 = fr8 + fr7;
        fr5 = fr5 + fr4;
        wrf32(sp + 0x30, fr5);
        wrf32(sp + 0x2c, fr8);
        wrf32(sp + 0x28, fr9);

        begin_args(&a, sp);
        a.r[0] = sp + 0x1c;
        a.r[1] = sp + 0x28;
        tc_call(0x8c061bbc, &a);

        begin_args(&a, sp);
        a.r[0] = sp + 0x0c;
        a.r[1] = sp + 0x1c;
        tc_call(0x8c061f60, &a);

        begin_args(&a, sp);
        a.r[0] = 0x8c0fc51cu;
        tc_call(0x8c0553fc, &a);

        fa = rdf32(sp + 0x14);              /* 8c05c530: fmov.s @(0x14,r15),fr3 */
        fr2 = 1.0f;                         /* fldi1 fr2 */
        fr2 = fr2 + fr2;                    /* fadd fr2,fr2 */
        wrf32(sp + 0x04, fa);               /* fmov fr3,@(4,r15) */
        fb = rdf32(sp + 0x10);              /* fmov.s @(0x10,r15),fr3 */
        fr7 = fa + fr2;                     /* fmov fr3,fr7 ; fadd fr2,fr7 */
        wrf32(sp + 0x08, fb);               /* fmov fr3,@(8,r15) */
        fr6 = fb + fr2;                     /* fmov fr3,fr6 ; fadd fr2,fr6 */
        fr5 = rdf32(sp + 0x04);             /* fmov.s @(4,r15),fr5 */
        fr5 = fr5 + -1.0f;                  /* fldi1 fr3 ; fneg fr3 ; fadd fr3,fr5 */
        fr4 = rdf32(sp + 0x08);             /* fmov.s @(8,r15),fr4 */
        fr4 = fr4 + -1.0f;                  /* fldi1 fr3 ; fneg fr3 ; delay slot fadd fr3,fr4 */

        begin_args(&a, sp);
        a.r[0] = rd32(sp);                  /* mov.l @r15,r4 */
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.fr[2] = fr6;
        a.fr[3] = fr7;
        tc_call(0x8c0512d0u, &a);

        wr32(0x8c0a7844u, 0xff00ff00u);     /* 8c05c562..56a */
        wr32(0x8c0a7848u, 0xffffffffu);     /* 8c05c56c..572 */
        wr32(sp - 4, r11);                  /* mov.l r11,@-r15 */
        wr32(sp - 8, 0x8c0a09dcu);          /* mov.l r13,@-r15 */

        begin_args(&a, sp - 8);
        a.r[0] = 0xffffffffu;
        a.r[1] = 0x8c0a7848u;
        a.r[2] = r10 + 0x2c;
        a.r[3] = sp + 0x28;
        a.fr[1] = rdf32(sp - 8 + 0x1c);     /* fmov.s @(0x1c,r15),fr5 */
        a.fr[0] = rdf32(sp - 8 + 0x18);     /* delay slot fmov.s @(0x18,r15),fr4 */
        tc_call(0x8c0531c4u, &a);

        r9 = r9 + 0x30;
        r11 = r11 + 1;
    }
}
