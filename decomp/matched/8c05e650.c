#include "tc_rt.h"

/* Builds the integer argument registers r4..r7 of a call. Unused slots are zero. */
static TcArgs make_args(u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs a = {0};
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    return a;
}

u32 fn_8c05e650(u32 param_1, u32 param_2, u32 param_3)
{
    /* r15 is 0x8cffe000 at entry. The prologue pushes r13..r8 and PR (28 bytes)
     * and then adds -296, so fp is this function's frame base.
     * The pushed register values are not written: their entry values are not
     * available to this function. */
    u32 fp = 0x8cffe000u - 28u - 296u;
    u32 r9, r10, r11, r13, r0;
    union {
        u32 u;
        f32 f;
    } lit;
    f32 fr2, fr3, fr4, fr5;
    TcArgs a;

    wr32(fp, param_1);                                  /* mov.l r4,@r15 */
    r11 = rd32(param_3) + 4u;                           /* mov.l @r8,r11 ; add #4,r11 */
    r13 = rd32(param_2) + 4u;                           /* mov.l @r12,r13 ; add #4,r13 */
    r10 = r11;
    r9 = r13;

    a = make_args(fp + 0x14u, r13, param_2 + 4u, 0u);   /* 8c05d566 */
    tc_call(0x8c05d566u, &a);
    a = make_args(fp + 0x8u, r11, param_3 + 4u, 0u);    /* 8c05d566 */
    tc_call(0x8c05d566u, &a);

    fr4 = rdf32(r9 + 12u);                              /* fmov.s @(12,r9),fr4 */
    fr5 = rdf32(r10 + 12u);                             /* fmov.s @(12,r10),fr5 */
    a = make_args(fp + 0x14u, fp + 0x8u, 0u, 0u);
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    r0 = tc_call(0x8c07eadc, &a);                       /* 8c07eadc */
    if (r0 == 0u) {
        return 0u;
    }

    r10 = fp + 0x68u;
    wr32(fp + 4u, r10);                                 /* delay slot of the call below */
    a = make_args(r10, r13 + 0x10u, param_2 + 4u, 0u);
    tc_call(0x8c05d566u, &a);                           /* 8c05d566 */

    r9 = fp + 0xc8u;
    a = make_args(r9, r13 + 0x1cu, r13 + 0x40u, rd32(fp + 4u));
    tc_call(0x8c05d814u, &a);                           /* 8c05d814 */

    a = make_args(r10, r11 + 0x10u, param_3 + 4u, 0u);
    tc_call(0x8c05d7b8u, &a);                           /* 8c05d7b8 */

    wr32(fp + 0x20u, rd32(r13 + 0x34u));
    wr32(fp + 0x24u, rd32(r13 + 0x38u));
    wr32(fp + 0x28u, rd32(r13 + 0x3cu));
    a = make_args(fp + 0x2cu, r13 + 0x1cu, param_3 + 4u, 0u);
    tc_call(0x8c05d532u, &a);                           /* 8c05d532 */

    a = make_args(fp + 0x38u, r13 + 0x28u, param_3 + 4u, 0u);
    tc_call(0x8c05d532u, &a);                           /* 8c05d532 */

    wr32(fp + 0x44u, rd32(r13 + 0x1cu));
    wr32(fp + 0x48u, rd32(r13 + 0x20u));
    wr32(fp + 0x4cu, rd32(r13 + 0x24u));
    wr32(fp + 0x50u, rd32(r13 + 0x28u));
    wr32(fp + 0x54u, rd32(r13 + 0x2cu));
    wr32(fp + 0x58u, rd32(r13 + 0x30u));
    a = make_args(fp + 0x5cu, r13 + 0x34u, param_3 + 4u, 0u);
    tc_call(0x8c05d532u, &a);                           /* 8c05d532 */

    a = make_args(r9, r10, fp + 0x20u, r11 + 0x70u);
    r0 = tc_call(0x8c07dcca, &a);                       /* 8c07dcca */
    if (r0 == 0u) {
        return 0u;
    }

    wr32(fp - 4u, r11 + 0x70u);                         /* mov.l r2,@-r15 */
    a = make_args(rd32(fp), r9, r10, fp + 0x20u);
    a.s[0] = rd32(fp - 4u);
    tc_call(0x8c07de6c, &a);                            /* 8c07de6c */

    r0 = rd32(fp);
    lit.u = 0xb8d1b717u;                                /* literal pool, loaded into FPUL */
    fr2 = rdf32(r0 + 24u);                              /* fmov.s @(r0,r1),fr2 with r1 = 24 */
    fr3 = lit.f;                                        /* fsts FPUL,fr3 */
    return (fr2 > fr3) ? 0u : 1u;                       /* fcmp/gt ; movt ; xor #1 */
}
