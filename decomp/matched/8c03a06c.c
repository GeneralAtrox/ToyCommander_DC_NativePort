#include "tc_rt.h"

void fn_8c03a06c(f32 param_1, s32 param_2)
{
    /* r15 after the prologue: 7 saves and add #-8,r15. The saved registers are not modelled. */
    u32 sp = 0x8cffdfdc;
    TcArgs args = {0};
    u32 r13;
    u32 r11;
    u32 r9;
    u32 r12;
    u32 r4;
    u32 r0;
    u32 iv;
    u32 addr;
    s32 ftr;
    f32 f1;
    f32 f2;
    f32 f3;

    wrf32(sp, param_1);                             /* fmov.s fr4,@r15 */
    r13 = rd32((u32)param_2 + 0x10c);               /* mov.l @(r0,r4),r13 */
    r11 = rd32(r13 + 0x20c);                        /* mov.l @(r0,r13),r11 */
    if (r11 == 0) {
        return;
    }
    if (rd32(r11) == 0) {
        return;
    }

    args.r[0] = (u32)param_2;
    r9 = tc_call(0x8c0104fe, &args);                /* jsr @r3 (8c0104fe), r0 -> r9 */
    r4 = rd32(r13 + 0x210);                         /* mov.l @(r0,r13),r4 */
    r13 = rd32(r11 + 0x4);                          /* mov.l @(0x4,r11),r13 */
    r11 = rd32(r11);                                /* mov.l @r11,r11 */
    r12 = rd32(r4);                                 /* mov.l @r4,r12 */
    f3 = rdf32(sp);                                 /* fmov.s @r15,fr3 */
    wrf32(sp + 0x4, f3);                            /* bf/s delay slot: fmov fr3,@(r0,r15) */
    if ((s32)r11 <= 0) {
        return;
    }

    do {
        iv = rd32(r13);                             /* mov.l @r13,r2 */
        addr = r9 + iv * 0x18 + 0x26;               /* r1 = r9 + 0x18 + 0xe + iv*0x18 */
        wr32(sp - 0x4, addr);                       /* mov.l r1,@-r15 */
        args.r[0] = r12;                            /* _mov r12,r4 */
        args.s[0] = addr;                           /* stack argument at @(0,r15) */
        r0 = tc_call(0x8c014aec, &args);            /* jsr @r3 (8c014aec) */
        wr16(rd32(sp - 0x4), (u16)r0);              /* mov.l @r15+,r3; mov.w r0,@r3 */

        f3 = 0.0f;                                  /* fldi0 fr3 */
        f2 = rdf32(sp);                             /* fmov.s @r15,fr2 */
        if (0.0f > f2) {                            /* fcmp/gt fr2,fr3 */
            iv = rd32(r13 + 0x4);                   /* mov.l @(0x4,r13),r2 */
            f1 = rdf32(sp + 0x4);                   /* fmov.s @(r0,r15),fr1 */
            f2 = (f32)(s32)iv;                      /* lds r2,FPUL; float FPUL,fr2 */
            f2 = f2 * f1;                           /* fmul fr1,fr2 */
        } else {
            iv = rd32(r13 + 0x8);                   /* mov.l @(0x8,r13),r2 */
            f1 = rdf32(sp);                         /* fmov.s @r15,fr1 */
            f2 = (f32)(s32)iv;                      /* lds r2,FPUL; float FPUL,fr2 */
            f2 = f2 * f1;                           /* fmul fr1,fr2 */
            f2 = -f2;                               /* fneg fr2 */
        }

        ftr = sh4_ftrc(f2);                         /* ftrc fr2,FPUL */
        args.r[0] = r12;                            /* mov r12,r4 */
        args.r[1] = 0x8000;                         /* mov r10,r5 */
        args.r[2] = (u32)(s32)(s16)ftr;             /* sts FPUL,r6; exts.w r6,r6 */
        tc_call(0x8c014a74, &args);                 /* jsr @r8 (8c014a74) */

        r11 = r11 - 1;                              /* add #-0x1,r11 */
        r13 = r13 + 0xc;                            /* add #0xc,r13 */
        r12 = r12 + 0x14;                           /* bt/s delay slot: add #0x14,r12 */
    } while ((s32)r11 > 0);
}
