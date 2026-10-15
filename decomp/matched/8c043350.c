#include "tc_rt.h"

void fn_8c043350(void)
{
    TcArgs args = {0};
    u32 sp = 0x8cffdfe4u;   /* r15 after the prologue: 0x8cffe000 - 0x1c */
    u32 r11 = 0x8c0c78a0u;  /* literal-pool address of the global */
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r4;
    u32 r5;
    u32 r12;
    u32 r13;
    u32 rv;
    f32 fr4;
    f32 fr5;
    f32 fr6;

    /* 0x8c04335a..0x8c043398: copy the 0x40-byte block at A into B */
    r4 = rd32(rd32(r11) + 192u);
    r12 = rd32(rd32(r11) + 204u);
    r3 = rd32(r4 + 0x34u);
    r2 = rd32(r4 + 0x38u);
    wr32(r12 + 0x24u, r3);
    wr32(r12 + 0x28u, r2);
    r3 = rd32(r4 + 0x3cu);
    wr32(r12 + 0x2cu, r3);
    r1 = r4 + 0x40u;
    r3 = rd32(r1);
    r2 = rd32(r1 + 4u);
    wr32(r12 + 0x30u, r3);
    wr32(r12 + 0x34u, r2);
    r3 = rd32(r1 + 8u);
    wr32(r12 + 0x38u, r3);
    r3 = rd32(r4 + 0x1cu);
    r2 = rd32(r4 + 0x20u);
    wr32(r12 + 0x0cu, r3);
    wr32(r12 + 0x10u, r2);
    r3 = rd32(r4 + 0x24u);
    wr32(r12 + 0x14u, r3);
    r1 = rd32(r4 + 0x28u);
    r3 = rd32(r4 + 0x2cu);
    wr32(r12 + 0x18u, r1);
    wr32(r12 + 0x1cu, r3);
    r1 = rd32(r4 + 0x30u);
    r5 = sp;
    fr4 = 0.0f;             /* fldi0 fr4 */
    wr32(r12 + 0x20u, r1);
    r2 = rd32(r4 + 0x4cu);
    wr32(r12 + 0x3cu, r2);
    r3 = rd32(r4 + 0x50u);
    wr32(r12 + 0x40u, r3);
    r2 = rd32(r4 + 0x54u);
    wr32(r12 + 0x44u, r2);

    /* stack locals at sp+0, sp+8, sp+4 */
    wrf32(r5, fr4);
    r4 = r5 + 8u;
    wrf32(r4, fr4);
    r4 = r4 - 4u;
    wrf32(r4, fr4);

    /* call 0x8c0342a6: r4 = B+0x5c (delay slot), r5 = sp, fr4..fr6 from B */
    fr6 = rdf32(r12 + 0x2cu);
    fr5 = rdf32(r12 + 0x28u);
    fr4 = rdf32(r12 + 0x24u);
    r4 = r12 + 0x5cu;
    args.r[0] = r4;
    args.r[1] = r5;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    (void)tc_callf(0x8c0342a6u, &args);

    /* 0x8c0433d6..0x8c043404: products and the three words at B+0, B+4, B+8 */
    r2 = rd32(r12 + 0x3cu);
    r3 = rd32(r12 + 0x40u);
    r1 = rd32(r12 + 0x44u);
    r13 = r2 * r3;          /* mul.l r3,r2 ; sts MACL,r13 */
    r4 = 172u;              /* mov.w 0x8c04347a: 0x000000ac */
    r5 = 0u;
    wr32(r12, r5);
    r4 = r4 + r12;
    wr32(r12 + 4u, r5);
    wr32(r12 + 8u, r5);
    r13 = r1 * r13;         /* mul.l r1,r13 ; sts MACL,r13 */
    r3 = r13;
    r13 = r13 << 1;
    r13 = r13 + r3;
    r13 = r13 << 2;
    r13 = r13 + r4;
    wr32(r12 + 0x54u, r13);
    wr32(r12 + 0x4cu, r13);

    /* call 0x8c067d18: r0 = 12 (delay slot), r1 = rd32(G+204) + rd32(G+208) - r13 */
    r1 = rd32(r11);
    r3 = rd32(r1 + 208u);
    r1 = rd32(r1 + 204u);
    r1 = r1 + r3;
    r1 = r1 - r13;
    r2 = rd32(r12 + 0x3cu);
    args.r[0] = r4;
    args.r[1] = r5;
    args.rlo[0] = 12u;
    args.rlo[1] = r1;
    args.rlo[2] = r2;
    args.rlo[3] = 0x8c067d18u;
    rv = tc_call(0x8c067d18u, &args);

    /* 0x8c04341c..0x8c043436: store the result at B+0x48 and compute B+0x50 */
    wr32(r12 + 0x48u, rv);
    r3 = rd32(r12 + 0x48u);
    r1 = rd32(r12 + 0x4cu);
    r2 = r3;
    r3 = r3 << 1;
    r3 = r3 + r2;
    r3 = r3 << 2;
    r3 = r3 + r1;
    wr32(r12 + 0x50u, r3);
    wr32(r12 + 0x58u, r5);

    /* call 0x8c04eed8: r4 = B+0xac, r5 = 12 * (B+0x3c * B+0x40 * B+0x44) */
    r3 = rd32(r12 + 0x40u);
    r2 = rd32(r12 + 0x44u);
    r1 = rd32(r12 + 0x3cu);
    r5 = r3 * r2;           /* mul.l r3,r2 ; sts MACL,r5 */
    r5 = r1 * r5;           /* mul.l r1,r5 ; sts MACL,r5 */
    r3 = r5;
    r5 = r5 << 1;
    r5 = r5 + r3;
    r5 = r5 << 2;
    args.r[0] = r4;
    args.r[1] = r5;
    tc_call(0x8c04eed8u, &args);

    /* call 0x8c04eed8 again: r4 = r13, r5 = 12 * rd32(B+0x48) */
    r5 = rd32(r12 + 0x48u);
    r3 = r5;
    r5 = r5 << 1;
    r5 = r5 + r3;
    r5 = r5 << 2;
    args.r[0] = r13;
    args.r[1] = r5;
    tc_call(0x8c04eed8u, &args);
}
