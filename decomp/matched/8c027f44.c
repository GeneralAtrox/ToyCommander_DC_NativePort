#include "tc_rt.h"

void fn_8c027f44(void)
{
    /* r15 after the prologue (0x8cffe000 - 3 pushes - 0x18). Locals live at f+0..f+0x17. */
    const u32 f = 0x8cffdfdc;
    TcArgs a = {0};
    u32 rv;
    f32 fr1, fr2, fr3, fr4, fr5, fr6, fr7;

    /* Prologue saves r13, r12, PR. Their entry values are not visible from C; written as 0. */
    wr32(f + 0x20, 0);
    wr32(f + 0x1c, 0);
    wr32(f + 0x18, 0);

    fr4 = 1.0f;
    fr4 = -fr4;                                   /* fldi1 fr4; fneg fr4 */
    fr3 = (f32)(s32)rd32(0x8c0d220c);             /* mov.l @r1,r2; lds r2,FPUL; float FPUL,fr3 */
    wrf32(f + 4, fr3);                            /* fmov fr3,@(4,r15) */
    fr2 = (f32)(s32)rd32(0x8c0d2210);             /* mov.l @r2,r3; lds r3,FPUL; float FPUL,fr2 */
    wrf32(f, fr2);                                /* fmov.s fr2,@r15 */
    fr2 = rdf32(0x8c0fc430);                      /* fmov.s @r4,fr2 */
    fr3 = (f32)(s32)rd32(0x8c0d2214);             /* mov.l @r0,r3; lds r3,FPUL; float FPUL,fr3 */
    fr2 = fr2 - fr3;                              /* fsub fr3,fr2 */
    fr2 = fr2 + fr4;                              /* fadd fr4,fr2 */
    wrf32(f + 8, fr2);                            /* fmov fr2,@(8,r15) */
    fr2 = rdf32(0x8c0fc434);                      /* fmov.s @(r0,r4),fr2 with r0=4 */
    fr3 = (f32)(s32)rd32(0x8c0d2218);             /* mov.l @r1,r3; lds r3,FPUL; float FPUL,fr3 */
    fr2 = fr2 - fr3;                              /* fsub fr3,fr2 */
    fr2 = fr2 + fr4;                              /* fadd fr4,fr2 */
    wrf32(f + 0x10, fr2);                         /* delay slot of jsr @r13 */
    a.r[0] = 0x4000000b;
    rv = tc_call(0x8c040e98, &a);

    /* call 8c015644 #1 */
    fr4 = rdf32(f + 4);                           /* fmov.s @(4,r15),fr4 */
    fr5 = rdf32(f);                               /* fmov.s @r15,fr5 */
    fr6 = rdf32(0x8c0280bc);                      /* mova; delay slot fmov.s @r0,fr6 */
    a.r[0] = 0x8c0c6c0c;
    a.r[1] = rv;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    (void)tc_call(0x8c015644, &a);

    fr5 = rdf32(f);                               /* fmov.s @r15,fr5 */
    fr3 = rdf32(0x8c0280c0);                      /* mova; fmov.s @r0,fr3 */
    fr5 = fr5 + fr3;                              /* fadd fr3,fr5 */
    wrf32(f - 4, fr5);                            /* fmov.s fr5,@-r15 (r15 = f-4) */
    fr3 = rdf32(0x8c0280c4);                      /* mova; fmov.s @r0,fr3 */
    fr2 = rdf32(f + 4);                           /* fmov.s @(8,r15),fr2 with r15 = f-4 */
    fr2 = fr2 + fr3;                              /* fadd fr3,fr2 */
    wrf32(f + 0x14, fr2);                         /* fmov fr2,@(0x18,r15) with r15 = f-4 */
    wrf32(f - 8, fr2);                            /* delay slot fmov.s fr2,@-r15 (r15 = f-8) */
    a.r[0] = 0x4000000c;
    rv = tc_call(0x8c040e98, &a);

    /* call 8c015644 #2 */
    fr4 = rdf32(f - 8);                           /* fmov.s @r15+,fr4 (r15 -> f-4) */
    a.r[1] = rv;
    a.r[0] = 0x8c0c6c0c;
    fr5 = rdf32(f - 4);                           /* fmov.s @r15+,fr5 (r15 -> f) */
    fr6 = rdf32(0x8c0280cc);                      /* mova; delay slot fmov.s @r0,fr6 */
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    (void)tc_call(0x8c015644, &a);

    fr5 = rdf32(f);                               /* fmov.s @r15,fr5 */
    fr3 = rdf32(0x8c0280d0);                      /* mova; fmov.s @r0,fr3 */
    fr5 = fr5 + fr3;                              /* fadd fr3,fr5 */
    wrf32(f - 4, fr5);                            /* delay slot fmov.s fr5,@-r15 (r15 = f-4) */
    a.r[0] = 0x4000000d;
    rv = tc_call(0x8c040e98, &a);

    /* call 8c015644 #3 */
    a.r[1] = rv;
    fr4 = rdf32(f + 0x14);                        /* fmov.s @(0x18,r15),fr4 with r15 = f-4 */
    fr5 = rdf32(f - 4);                           /* fmov.s @r15+,fr5 (r15 -> f) */
    a.r[0] = 0x8c0c6c0c;
    fr6 = rdf32(0x8c0280cc);                      /* mova; delay slot fmov.s @r0,fr6 */
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    (void)tc_call(0x8c015644, &a);

    fr3 = rdf32(0x8c0280d8);                      /* mova; fmov.s @r0,fr3 */
    wrf32(0x8c0a77a0, fr3);                       /* fmov.s fr3,@r3 (r3 = 0x8c0a77a0) */
    fr5 = rdf32(f);                               /* fmov.s @r15,fr5 */
    fr7 = 1.0f;                                   /* fldi1 fr7 */
    fr6 = 1.0f;                                   /* fldi1 fr6 */
    fr4 = rdf32(f + 4);                           /* delay slot fmov.s @(4,r15),fr4 */
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    (void)tc_call(0x8c015a0a, &a);

    fr3 = rdf32(0x8c0280e4);                      /* mova; fmov.s @r0,fr3 */
    wrf32(0x8c0a77a0, fr3);                       /* delay slot fmov.s fr3,@r3 */
    a.r[0] = 0x4000000e;
    rv = tc_call(0x8c040e98, &a);

    a.r[0] = rv;                                  /* mov r0,r4 */
    fr5 = rdf32(f);                               /* fmov.s @r15,fr5 */
    fr4 = rdf32(f + 8);                           /* delay slot fmov.s @(8,r15),fr4 */
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    (void)tc_call(0x8c01592a, &a);

    fr3 = rdf32(0x8c0280f0);                      /* mova; fmov.s @r0,fr3 */
    fr2 = rdf32(f + 0x10);                        /* fmov.s @(0x10,r15),fr2 */
    fr2 = fr2 + fr3;                              /* fadd fr3,fr2 */
    wrf32(f + 0xc, fr2);                          /* fmov fr2,@(0xc,r15) */
    fr1 = rdf32(0x8c0280c4);                      /* mova; fmov.s @r0,fr1 */
    fr4 = rdf32(f + 4);                           /* fmov.s @(4,r15),fr4 */
    fr5 = fr2;                                    /* fmov fr2,fr5 */
    fr4 = fr4 + fr1;                              /* delay slot fadd fr1,fr4 */
    a.r[0] = 0x15;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    (void)tc_call(0x8c03ef3e, &a);

    fr3 = rdf32(0x8c0280f8);                      /* mova; fmov.s @r0,fr3 */
    fr2 = rdf32(f + 0xc);                         /* fmov.s @(0xc,r15),fr2 */
    fr2 = fr2 - fr3;                              /* fsub fr3,fr2 */
    wrf32(f + 0xc, fr2);                          /* delay slot fmov fr2,@(0xc,r15) */
    a.r[0] = 0x4000000f;
    rv = tc_call(0x8c040e98, &a);

    a.r[0] = rv;                                  /* mov r0,r4 */
    fr5 = rdf32(f + 0xc);                         /* fmov.s @(0xc,r15),fr5 */
    fr4 = rdf32(f + 4);                           /* delay slot fmov.s @(4,r15),fr4 */
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    (void)tc_call(0x8c015912, &a);

    fr3 = rdf32(0x8c028104);                      /* mova; fmov.s @r0,fr3 */
    a.r[0] = 0x40000010;
    fr4 = rdf32(f + 8);                           /* fmov.s @(8,r15),fr4 */
    fr2 = rdf32(0x8c028108);                      /* mova; fmov.s @r0,fr2 */
    fr5 = rdf32(f + 0x10);                        /* fmov.s @(0x10,r15),fr5 */
    fr4 = fr4 + fr3;                              /* fadd fr3,fr4 */
    a.r[1] = 0xffffffffu;
    fr5 = fr5 + fr2;                              /* fadd fr2,fr5 */
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    /* jmp @r3 to 8c015df6: tail call, so the callee's result is the function's result */
    (void)tc_call(0x8c015df6, &a);
    return;
}
