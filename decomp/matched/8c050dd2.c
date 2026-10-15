#include "tc_rt.h"

/* mov.w @rN,rM: 16-bit load, sign-extended into the 32-bit register */
static u32 ld16s(u32 addr)
{
    return (u32)(s32)(s16)rd16(addr);
}

/* lds rM,FPUL; float FPUL,FRn: integer register to float */
static f32 int_to_f32(u32 v)
{
    return (f32)(s32)v;
}

void fn_8c050dd2(u32 param_r4, u32 param_r5, u32 param_r6, f32 param_fr4)
{
    u32 r15;
    u32 r13;
    u32 r12;
    u32 r7;
    u32 r3;
    u32 r2;
    u32 r1;
    u32 r0;
    f32 fr0;
    f32 fr2;
    f32 fr3;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 fr9;
    f32 fr10;

    /* Entry values of r13 and r12 are not parameters; they are only saved and restored here. */
    r13 = 0u;
    r12 = 0u;

    r15 = 0x8cffe000u;
    r15 -= 4u;
    wr32(r15, r13);                 /* mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);                 /* mov.l r12,@-r15 */
    r15 -= 0x1cu;                   /* add #-0x1c,r15 */

    r7 = param_r5;                  /* mov r5,r7 */
    fr6 = rdf32(r7);                /* fmov.s @r7+,fr6 */
    r7 += 4u;
    fr8 = param_fr4;                /* fmov fr4,fr8 */
    r12 = r15;                      /* mov r15,r12 */
    fr7 = rdf32(r7);                /* fmov.s @r7+,fr7 */
    r7 += 4u;
    fr6 = fr6 * fr8;                /* fmul fr8,fr6 */
    r12 += 0x10u;                   /* add #0x10,r12 */
    fr3 = 1.0f;                     /* fldi1 fr3 */
    fr5 = rdf32(r7);                /* fmov.s @r7,fr5 */
    fr7 = fr7 * fr8;                /* fmul fr8,fr7 */
    r13 = r12;                      /* mov r12,r13 */
    r7 = param_r6;                  /* mov r6,r7 */
    fr5 = fr5 * fr8;                /* fmul fr8,fr5 */
    r13 += 8u;                      /* add #0x8,r13 */
    fr3 = fr3 - param_fr4;          /* fsub fr4,fr3 */
    r2 = r15;                       /* mov r15,r2 */
    wrf32(r13, fr5);                /* fmov.s fr5,@r13 */
    r13 -= 4u;
    wrf32(r13, fr7);                /* fmov.s fr7,@-r13 */
    r13 = param_r4;                 /* mov r4,r13 */
    wrf32(r12, fr6);                /* fmov.s fr6,@r12 */
    r13 += 8u;                      /* add #0x8,r13 */
    r12 = param_r4;                 /* mov r4,r12 */
    wrf32(r15, fr3);                /* fmov.s fr3,@r15 */
    fr6 = rdf32(r7);                /* fmov.s @r7+,fr6 */
    r7 += 4u;
    fr7 = rdf32(r7);                /* fmov.s @r7+,fr7 */
    r7 += 4u;
    fr6 = fr6 * fr3;                /* fmul fr3,fr6 */
    fr5 = rdf32(r7);                /* fmov.s @r7,fr5 */
    fr7 = fr7 * fr3;                /* fmul fr3,fr7 */
    fr5 = fr5 * fr3;                /* fmul fr3,fr5 */
    wrf32(r13, fr5);                /* fmov.s fr5,@r13 */
    r13 -= 4u;
    wrf32(r13, fr7);                /* fmov.s fr7,@-r13 */
    wrf32(r12, fr6);                /* fmov.s fr6,@r12 */
    r7 = r12;                       /* mov r12,r7 */
    r1 = r12;                       /* mov r12,r1 */
    r13 = r12;                      /* mov r12,r13 */
    r2 += 0x10u;                    /* add #0x10,r2 */
    r12 = r2;                       /* mov r2,r12 */
    fr2 = param_fr4;                /* fmov fr4,fr2 */
    r13 += 8u;                      /* add #0x8,r13 */
    wr32(r15 + 4u, r2);             /* mov.l r2,@(0x4,r15) */
    fr10 = rdf32(r7);               /* fmov.s @r7+,fr10 */
    r7 += 4u;
    fr8 = rdf32(r12);               /* fmov.s @r12+,fr8 */
    r12 += 4u;
    fr9 = rdf32(r7);                /* fmov.s @r7+,fr9 */
    r7 += 4u;
    fr7 = rdf32(r12);               /* fmov.s @r12+,fr7 */
    r12 += 4u;
    fr10 = fr10 + fr8;              /* fadd fr8,fr10 */
    fr6 = rdf32(r7);                /* fmov.s @r7,fr6 */
    r7 = param_r5 + 0xcu;           /* mov r5,r7; add #0xc,r7 */
    fr5 = rdf32(r12);               /* fmov.s @r12,fr5 */
    fr9 = fr9 + fr7;                /* fadd fr7,fr9 */
    fr6 = fr6 + fr5;                /* fadd fr5,fr6 */
    fr5 = param_fr4;                /* fmov fr4,fr5 */
    wrf32(r13, fr6);                /* fmov.s fr6,@r13 */
    r13 -= 4u;
    wrf32(r13, fr9);                /* fmov.s fr9,@-r13 */
    r13 = r15 + 8u;                 /* mov r15,r13; add #0x8,r13 */
    wrf32(r1, fr10);                /* fmov.s fr10,@r1 */
    r3 = ld16s(r7);                 /* mov.w @r7,r3 */
    fr3 = int_to_f32(r3);           /* lds r3,FPUL; float FPUL,fr3 */
    fr2 = fr2 * fr3;                /* fmul fr3,fr2 */
    r3 = (u32)sh4_ftrc(fr2);        /* ftrc fr2,FPUL; sts FPUL,r3 */
    wr16(r13, (u16)r3);             /* mov.w r3,@r13 */
    r0 = ld16s(r7 + 2u);            /* mov.w @(0x2,r7),r0 */
    fr2 = fr5;                      /* fmov fr5,fr2 */
    r3 = r0;                        /* mov r0,r3 */
    fr3 = int_to_f32(r3);           /* lds r3,FPUL; float FPUL,fr3 */
    fr2 = fr2 * fr3;                /* fmul fr3,fr2 */
    r0 = (u32)sh4_ftrc(fr2);        /* ftrc fr2,FPUL */
    fr2 = fr5;                      /* fmov fr5,fr2 */
    wr16(r13 + 2u, (u16)r0);        /* sts FPUL,r0; mov.w r0,@(0x2,r13) */
    r0 = ld16s(r7 + 4u);            /* mov.w @(0x4,r7),r0 */
    r7 = param_r6 + 0xcu;           /* mov r6,r7; add #0xc,r7 */
    r3 = r0;                        /* mov r0,r3 */
    fr3 = int_to_f32(r3);           /* lds r3,FPUL; float FPUL,fr3 */
    fr2 = fr2 * fr3;                /* fmul fr3,fr2 */
    r0 = (u32)sh4_ftrc(fr2);        /* ftrc fr2,FPUL; sts FPUL,r0 */
    wr16(r13 + 4u, (u16)r0);        /* mov.w r0,@(0x4,r13) */
    r13 = param_r4;                 /* mov r4,r13 */
    r3 = ld16s(r7);                 /* mov.w @r7,r3 */
    r13 += 0xcu;                    /* add #0xc,r13 */
    fr2 = rdf32(r15);               /* fmov.s @r15,fr2 */
    fr3 = int_to_f32(r3);           /* lds r3,FPUL; float FPUL,fr3 */
    fr2 = fr2 * fr3;                /* fmul fr3,fr2 */
    r3 = (u32)sh4_ftrc(fr2);        /* ftrc fr2,FPUL; sts FPUL,r3 */
    wr16(r13, (u16)r3);             /* mov.w r3,@r13 */
    r0 = ld16s(r7 + 2u);            /* mov.w @(0x2,r7),r0 */
    r3 = r0;                        /* mov r0,r3 */
    r12 = r15;                      /* mov r15,r12 */
    fr2 = rdf32(r15);               /* fmov.s @r15,fr2 */
    r12 += 8u;                      /* add #0x8,r12 */
    fr3 = int_to_f32(r3);           /* lds r3,FPUL; float FPUL,fr3 */
    fr2 = fr2 * fr3;                /* fmul fr3,fr2 */
    r0 = (u32)sh4_ftrc(fr2);        /* ftrc fr2,FPUL; sts FPUL,r0 */
    wr16(r13 + 2u, (u16)r0);        /* mov.w r0,@(0x2,r13) */
    r0 = ld16s(r7 + 4u);            /* mov.w @(0x4,r7),r0 */
    r7 = param_r4;                  /* mov r4,r7 */
    fr2 = rdf32(r15);               /* fmov.s @r15,fr2 */
    r7 += 0xcu;                     /* add #0xc,r7 */
    r3 = r0;                        /* mov r0,r3 */
    fr3 = int_to_f32(r3);           /* lds r3,FPUL; float FPUL,fr3 */
    fr2 = fr2 * fr3;                /* fmul fr3,fr2 */
    r0 = (u32)sh4_ftrc(fr2);        /* ftrc fr2,FPUL; sts FPUL,r0 */
    wr16(r13 + 4u, (u16)r0);        /* mov.w r0,@(0x4,r13) */
    r13 = param_r4;                 /* mov r4,r13 */
    r13 += 0xcu;                    /* add #0xc,r13 */
    r3 = ld16s(r12);                /* mov.w @r12,r3 */
    r2 = ld16s(r13);                /* mov.w @r13,r2 */
    r2 = r3 + r2;                   /* add r3,r2 */
    wr16(r7, (u16)r2);              /* mov.w r2,@r7 */
    r0 = ld16s(r12 + 2u);           /* mov.w @(0x2,r12),r0 */
    r3 = r0;                        /* mov r0,r3 */
    r0 = ld16s(r13 + 2u);           /* mov.w @(0x2,r13),r0 */
    r0 = r0 + r3;                   /* add r3,r0 */
    wr16(r7 + 2u, (u16)r0);         /* mov.w r0,@(0x2,r7) */
    r0 = ld16s(r12 + 4u);           /* mov.w @(0x4,r12),r0 */
    r3 = r0;                        /* mov r0,r3 */
    r0 = ld16s(r13 + 4u);           /* mov.w @(0x4,r13),r0 */
    r0 = r0 + r3;                   /* add r3,r0 */
    wr16(r7 + 4u, (u16)r0);         /* mov.w r0,@(0x4,r7) */
    r0 = 0x14u;                     /* mov #0x14,r0 */
    fr3 = rdf32(param_r6 + r0);     /* fmov.s @(r0,r6),fr3 */
    fr0 = rdf32(r15);               /* fmov.s @r15,fr0 */
    fr2 = rdf32(param_r5 + r0);     /* fmov.s @(r0,r5),fr2 */
    fr3 = fr3 * fr0;                /* fmul fr0,fr3 */
    fr0 = fr5;                      /* fmov fr5,fr0 */
    fr3 = fr3 + fr0 * fr2;          /* fmac fr0,fr2,fr3 */
    wrf32(param_r4 + r0, fr3);      /* fmov fr3,@(r0,r4) */
    r15 += 0x1cu;                   /* add #0x1c,r15 */
    r12 = rd32(r15);                /* mov.l @r15+,r12 */
    r15 += 4u;
    r13 = rd32(r15);                /* rts; _mov.l @r15+,r13 */
    r15 += 4u;
}
