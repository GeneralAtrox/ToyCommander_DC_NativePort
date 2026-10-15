#include "tc_rt.h"

static void init_args(TcArgs *a, u32 v4, u32 v5, u32 v6, u32 v7)
{
    u32 i;

    a->r[0] = v4;
    a->r[1] = v5;
    a->r[2] = v6;
    a->r[3] = v7;
    for (i = 0; i < 8u; i++) {
        a->fr[i] = 0.0f;
        a->s[i] = 0u;
    }
    for (i = 0; i < 4u; i++) {
        a->rlo[i] = 0u;
    }
}

/* s[i] = word at @(4*i, r15) at the call; sp is r15 at the call. */
static void fill_s(TcArgs *a, u32 sp)
{
    u32 i;

    for (i = 0; i < 8u; i++) {
        a->s[i] = rd32(sp + 4u * i);
    }
}

void fn_8c077286(u32 param_1)
{
    TcArgs a;
    u32 fp;
    u32 r2, r3, r4, r5, r6, r7;
    u32 r8, r9, r10, r11, r12, r13, r14;
    f32 fr0, fr1, fr2, fr3, fr4, fr5;

    /* entry values of the callee-saved registers */
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r14 = sh4_r(14);
    r5 = 0u;
    r6 = 0u;
    r7 = 0u;

    /* prologue: mov.l r13..r8,@-r15, sts.l PR,@-r15 (PR not modelled), add -152 to r15 */
    wr32(0x8cffdffcu, r13);
    wr32(0x8cffdff8u, r12);
    wr32(0x8cffdff4u, r11);
    wr32(0x8cffdff0u, r10);
    wr32(0x8cffdfecu, r9);
    wr32(0x8cffdfe8u, r8);
    fp = 0x8cffdf4cu;

    wr32(fp, param_1);                       /* mov.l r4,@r15 */
    r2 = 0x8c0fc468u;
    r3 = rd32(r2);
    init_args(&a, param_1, 0u, 0u, 0u);
    wr32(fp + 4u, tc_call(r3, &a));          /* jsr @r3 ; mov.l r0,@(4,r15) */

    fr2 = 1.0f;                              /* fldi1 fr2 */
    fr2 = fr2 + fr2;                         /* fadd fr2,fr2 */
    r3 = 0x8c0fcdf8u;
    fr3 = rdf32(r3);                         /* fmov.s @r3,fr3 */
    wrf32(fp + 8u, fr3);                     /* fmov fr3,@(8,r15) */
    r2 = 0x8c0fc430u;
    fr3 = fr3 * fr2;                         /* fmul fr2,fr3 */
    fr1 = rdf32(r2);                         /* fmov.s @r2,fr1 */
    fr0 = rdf32(0x8c077344u);                /* mova ; fmov.s @r0,fr0 */
    fr1 = fr1 / fr3;                         /* fdiv fr3,fr1 */
    r5 = 0x8c0a2794u;
    fr1 = fr1 + fr0;                         /* fadd fr0,fr1 */
    fr0 = rdf32(fp + 8u);                    /* fmov.s @(8,r15),fr0 */
    fr3 = rdf32(0x8c077348u);                /* mova ; fmov.s @r0,fr3 */
    fr1 = fr1 * fr0;                         /* fmul fr0,fr1 */
    fr0 = fr2;                               /* fmov fr2,fr0 */
    fr3 = fr0 * fr1 + fr3;                   /* fmac fr0,fr1,fr3 */
    fr1 = rdf32(fp + 8u);                    /* fmov.s @(8,r15),fr1 */
    fr3 = fr3 / fr1;                         /* fdiv fr1,fr3 */
    r6 = (u32)sh4_ftrc(fr3);                 /* ftrc fr3,FPUL ; sts FPUL,r6 */
    init_args(&a, param_1, r5, r6, 0u);
    r13 = tc_call(0x8c06e6f0u, &a);          /* jsr @r1 ; r13 = r0 */

    if (r13 != 0u) {
        r2 = rd32(r13 + 12u);                /* mov.l @(0xc,r13),r2 */
        fr3 = (f32)(s32)r2;                  /* lds r2,FPUL ; _float FPUL,fr3 */
        if ((s32)r2 < 0) {
            fr2 = 4294967296.0f;             /* 0x4f800000 via FPUL ; fsts FPUL,fr2 */
            fr3 = fr3 + fr2;                 /* fadd fr2,fr3 */
        }

        fr1 = 1.0f;                          /* fldi1 fr1 */
        fr1 = fr1 + fr1;                     /* fadd fr1,fr1 */
        fr4 = rdf32(0x8c0fcdf8u);            /* fmov.s @r1,fr4 */
        r10 = 1u;                            /* mov #1,r10 */
        fr2 = rdf32(0x8c077358u);            /* mova ; fmov.s @r0,fr2 */
        fr0 = fr4;                           /* fmov fr4,fr0 */
        fr2 = fr0 * fr3 + fr2;               /* fmac fr0,fr3,fr2 */
        fr3 = fr4;                           /* fmov fr4,fr3 */
        fr3 = fr3 * fr1;                     /* fmul fr1,fr3 */
        r4 = rd32(r13 + 8u);                 /* mov.l @(8,r13),r4 */
        r5 = 0x8c0a2790u;
        fr2 = fr2 / fr3;                     /* fdiv fr3,fr2 */
        r11 = (u32)sh4_ftrc(fr2) + 2u;       /* ftrc fr2,FPUL ; sts FPUL,r11 ; add #2,r11 */
        if (r4 > 1u) {                       /* cmp/hi r10,r4 */
            r6 = r4;
        } else {
            r6 = 0u;
        }

        /* LAB_8c077362 */
        r2 = 0xffcfcf27u;
        r9 = 0xff7b7bdbu;
        r7 = 0u;
        wr32(fp - 4u, r2);                   /* mov.l r2,@-r15 */
        r6 = r6 + 2u;                        /* add #2,r6 */
        wr32(fp - 8u, r9);                   /* mov.l r9,@-r15 */
        r4 = fp + 12u;                       /* add #0xc,r4 */
        wr32(fp - 12u, r5);                  /* mov.l r5,@-r15 */
        r5 = r11;                            /* delay slot: mov r11,r5 */
        init_args(&a, r4, r5, r6, r7);
        fill_s(&a, fp - 12u);
        tc_call(0x8c07a718u, &a);            /* jsr @r3 : call 8c07a718 */
        /* delay slot of bf/s: add #0xc,r15 -> sp = fp */

        r3 = rd32(r13 + 8u);                 /* mov.l @(8,r13),r3 */
        r8 = 0xffffff57u;                    /* mov.w 0x8c077486,r8 */
        if (r3 > 1u) {                       /* cmp/hi r10,r3 ; not taken: loop */
            r3 = rd32(r13 + 8u);
            r12 = 0u;
            r2 = r12;
            if (r2 < r3) {                   /* cmp/hs r3,r2 ; bt not taken */
                for (;;) {
                    /* LAB_8c07738e */
                    r5 = rd32(rd32(r13 + 4u) + (r12 << 2u));
                    r7 = r12 + 1u;
                    wr32(fp, r10);           /* mov.l r10,@r15 */
                    wr32(fp - 4u, r8);       /* mov.l r8,@-r15 */
                    wr32(fp - 8u, r9);       /* mov.l r9,@-r15 */
                    wr32(fp - 12u, r5);      /* mov.l r5,@-r15 */
                    wr32(fp - 16u, 0x20000040u); /* mov.l r6,@-r15 (r6 = 0x20000040) */
                    r6 = 0u;
                    r3 = rd32(fp);           /* mov.l @(0x10,r15),r3 */
                    wr32(fp - 20u, r3);      /* mov.l r3,@-r15 */
                    wr32(fp - 24u, r11);     /* mov.l r11,@-r15 */
                    r4 = fp + 12u;
                    r5 = 0u;                 /* delay slot: mov r6,r5 */
                    init_args(&a, r4, r5, r6, r7);
                    fill_s(&a, fp - 24u);
                    tc_call(0x8c07a4c8u, &a);
                    /* delay slot: add #0x18,r15 -> sp = fp */
                    r2 = rd32(r13 + 8u);     /* mov.l @(8,r13),r2 */
                    r12 = r12 + 1u;
                    if (r12 >= r2) {         /* cmp/hs r2,r12 ; bf/s not taken */
                        break;
                    }
                }
            }
        } else {
            /* LAB_8c0773c6 */
            r5 = rd32(r13 + 4u);             /* mov.l @(4,r13),r5 */
            r7 = 0x200000c0u;                /* mov.l 0x8c0774a0,r7 */
            r6 = 2u;                         /* mov #2,r6 */
            r5 = rd32(r5);                   /* mov.l @r5,r5 */
            r4 = fp + 12u;                   /* add #0xc,r4 */
            wr32(fp - 4u, r8);
            wr32(fp - 8u, r9);
            wr32(fp - 12u, r5);
            wr32(fp - 16u, r7);
            r7 = 0u;                         /* mov #0,r7 */
            wr32(fp - 20u, r6);
            r6 = r7;                         /* mov r7,r6 */
            wr32(fp - 24u, r11);
            r5 = 1u;                         /* delay slot: mov #1,r5 */
            init_args(&a, r4, r5, r6, r7);
            fill_s(&a, fp - 24u);
            tc_call(0x8c07a4c8u, &a);
            /* delay slot: add #0x18,r15 happens after the call: sp = fp */
        }

        /* LAB_8c0773ea */
        fr5 = rdf32(0x8c0774a4u);            /* mova ; fmov.s @r0,fr5 */
        fr4 = fr5;                           /* fmov fr5,fr4 */
        r4 = fp + 12u;                       /* add #0xc,r4 (delay slot of jsr) */
        init_args(&a, r4, r5, r6, r7);
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        tc_call(0x8c07c964u, &a);

        r5 = fp + 12u;                       /* mov r15,r5 ; add #0xc,r5 */
        wr32(fp + 136u, 0x8c077254u);        /* mov.l r4,@(0x7c,r5) */
        r3 = rd32(fp + 4u);                  /* mov.l @(4,r15),r3 */
        if (r3 != 0u) {                      /* tst r3,r3 ; bt not taken */
            r2 = 0x8c0fc464u;
            r3 = rd32(r2);
            r4 = 0x8c077254u;
            init_args(&a, r4, r5, r6, r7);
            tc_call(r3, &a);
        }

        /* LAB_8c077410 */
        r4 = fp + 12u;
        sh4_set_r(14, r14);                  /* 8c077c30 reads r14 (runtime state) */
        init_args(&a, r4, r5, r6, r7);
        tc_call(0x8c077c30u, &a);            /* bsr 0x8c077c30 */

        r4 = fp + 12u;
        init_args(&a, r4, r5, r6, r7);
        tc_call(0x8c07abe0u, &a);            /* jsr @r2 : call 8c07abe0 */

        r3 = rd32(fp + 4u);                  /* mov.l @(4,r15),r3 */
        if (r3 != 0u) {                      /* tst r3,r3 ; bt not taken */
            r2 = 0x8c0fc460u;
            r3 = rd32(r2);
            init_args(&a, r4, r5, r6, r7);
            tc_call(r3, &a);
        }

        /* LAB_8c07742c */
        r4 = r13;
        init_args(&a, r4, r5, r6, r7);
        tc_call(0x8c06e926u, &a);            /* jsr @r3 ; mov r13,r4 */
    }

    /* LAB_8c077432: epilogue (r15 += 152, pops restore r8..r13 and PR) */
}
