#include "tc_rt.h"

void fn_8c052ec4(u32 param_r4, s32 param_r5, u32 param_r6, u32 param_r7, f32 param_fr4, f32 param_fr5)
{
    /* sp = r15 after the 6 pushes and add #-0x58. The pushed caller registers are not written here. */
    u32 sp = 0x8cffe000u - 0x70u;
    u32 r13 = param_r7;
    u32 r8 = param_r6;
    u32 r7 = 0x8c0fc384u;
    u32 r6;
    u32 r1 = param_r4 + 0x10u;
    u32 r11 = param_r4 + 0x18u;
    u32 P;
    u32 N;
    u32 tok;
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    TcArgs args = {0};

    wrf32(sp + 0x8u, param_fr4);
    wrf32(sp + 0xcu, param_fr5);
    P = rd32(r7);
    N = rd32(P);
    if ((s32)N > 0) goto L_8c052ef4;
    if (rd32(P + 0x8u) == 0xffffffffu) goto L_8c053178;
L_8c052ef4:
    if (r13 == 0u) goto L_8c053178;
    if (rd8(r13) == 0) goto L_8c053178;

    /* lds r6,FPUL (r6 = -r5); fsca FPUL,dr0 */
    sh4_fsca(0u - (u32)param_r5, &fr0, &fr1);
    wrf32(sp + 0x54u, fr0);
    wrf32(sp + 0x50u, fr1);
    fr5 = rdf32(sp + 0x50u);
    fr6 = rdf32(P + 0x24u);
    fr4 = rdf32(sp + 0x54u);
    fr5 = fr5 * fr6;
    fr4 = fr4 * fr6;
    wrf32(sp + 0x40u, fr5);
    wrf32(sp + 0x44u, fr4);
    fr6 = rdf32(P + 0x20u);
    fr5 = rdf32(sp + 0x50u);
    fr4 = rdf32(sp + 0x54u);
    fr5 = fr5 * fr6;
    fr4 = fr4 * fr6;
    wrf32(sp + 0x38u, fr5);
    wrf32(sp + 0x3cu, fr4);
    r6 = sp + 0x38u;

    fr4 = 0.0f;
    wrf32(sp + 0x4u, fr4);
    wrf32(sp + 0x0u, fr4);
    fr3 = rdf32(sp + 0x4u);
    wrf32(param_r4, fr3);
    fr3 = rdf32(sp + 0x0u);
    wrf32(param_r4 + 0x4u, fr3);

    fr3 = rdf32(sp + 0x54u);
    fr2 = rdf32(P + 0x14u);
    fr2 = fr2 * fr3;
    fr2 = -fr2;
    wrf32(sp + 0x48u, fr2);
    fr3 = rdf32(sp + 0x50u);
    fr2 = rdf32(P + 0x14u);
    fr2 = fr2 * fr3;
    wrf32(sp + 0x4cu, fr2);
    fr2 = rdf32(sp + 0x4u);
    fr3 = rdf32(sp + 0x48u);
    fr2 = fr2 + fr3;
    wrf32(r11, fr2);
    fr2 = rdf32(sp + 0x0u);
    fr3 = rdf32(sp + 0x4cu);
    fr2 = fr2 + fr3;
    wrf32(r11 + 0x4u, fr2);

    r7 = 0x8c0fc384u;
    goto L_8c053026;

L_8c052fa8:
    /* bsr 0x8c052ac2: r4 = r13, r5 = sp+0x10 */
    args.r[0] = r13;
    args.r[1] = sp + 0x10u;
    args.r[2] = r6;
    args.r[3] = r7;
    r13 = tc_call(0x8c052ac2u, &args);
    tok = rd32(sp + 0x10u);
    if ((s32)tok <= 0x20) goto L_8c052ff6;

    /* bsr 0x8c0525ee: r4 = 0, r5 = tok, r6 = sp+0x14, r7 = 0 */
    args.r[0] = 0u;
    args.r[1] = tok;
    args.r[2] = sp + 0x14u;
    args.r[3] = 0u;
    tc_call(0x8c0525eeu, &args);
    r6 = sp + 0x14u;
    r7 = 0u;
    fr6 = rdf32(sp + 0x14u);
    fr5 = rdf32(sp + 0x50u);
    fr4 = rdf32(sp + 0x54u);
    fr5 = fr5 * fr6;
    fr4 = fr4 * fr6;
    wrf32(sp + 0x30u, fr5);
    wrf32(sp + 0x34u, fr4);
    fr3 = rdf32(sp + 0x30u);
    fr2 = rdf32(sp + 0x4u);
    fr2 = fr2 + fr3;
    wrf32(sp + 0x4u, fr2);
    fr3 = rdf32(sp + 0x34u);
    goto L_8c053008;

L_8c052ff6:
    fr3 = rdf32(sp + 0x40u);
    fr2 = rdf32(sp + 0x4u);
    fr2 = fr2 + fr3;
    wrf32(sp + 0x4u, fr2);
    fr3 = rdf32(sp + 0x44u);

L_8c053008:
    fr1 = rdf32(sp + 0x0u);
    fr1 = fr1 + fr3;
    wrf32(sp + 0x0u, fr1);
    fr3 = rdf32(sp + 0x38u);
    fr2 = rdf32(sp + 0x4u);
    fr2 = fr2 + fr3;
    wrf32(sp + 0x4u, fr2);
    fr1 = rdf32(sp + 0x0u);
    fr3 = rdf32(sp + 0x3cu);
    fr1 = fr1 + fr3;
    wrf32(sp + 0x0u, fr1);

L_8c053026:
    if (rd8(r13) != 0) goto L_8c052fa8;

    r13 = param_r4 + 0x8u;
    fr3 = rdf32(sp + 0x4u);
    wrf32(r13, fr3);
    fr3 = rdf32(sp + 0x0u);
    wrf32(r13 + 0x4u, fr3);
    fr2 = rdf32(sp + 0x4u);
    fr3 = rdf32(sp + 0x48u);
    fr2 = fr2 + fr3;
    wrf32(r1, fr2);
    fr2 = rdf32(sp + 0x0u);
    fr3 = rdf32(sp + 0x4cu);
    fr2 = fr2 + fr3;
    wrf32(r1 + 0x4u, fr2);

    fr7 = rdf32(0x8c053084u);
    fr6 = rdf32(0x8c053088u);
    fr5 = rdf32(0x8c05308cu);
    fr3 = rdf32(sp + 0x8u);
    if (!(fr3 == fr6)) goto L_8c053090;
    fr3 = rdf32(0x8c0fc430u);
    fr3 = fr3 * fr7;
    goto L_8c053096;

L_8c053090:
    if ((r8 & 1u) == 0u) goto L_8c0530ac;

L_8c053096:
    fr1 = rdf32(param_r4);
    fr2 = rdf32(r13);
    fr4 = fr3;
    fr1 = fr1 + fr2;
    fr2 = rdf32(r1);
    fr1 = fr1 + fr2;
    fr2 = rdf32(r11);
    fr1 = fr1 + fr2;
    fr1 = fr1 * fr5;
    fr4 = fr4 - fr1;
    goto L_8c0530de;

L_8c0530ac:
    if ((r8 & 4u) == 0u) goto L_8c0530dc;
    fr4 = rdf32(param_r4);
    wr32(sp + 0x2cu, r13);
    fr8 = rdf32(r13);
    if (!(fr4 > fr8)) fr4 = fr8;
    wr32(sp + 0x28u, r1);
    fr8 = rdf32(r1);
    if (!(fr4 > fr8)) fr4 = fr8;
    wr32(sp + 0x24u, r11);
    fr8 = rdf32(r11);
    if (!(fr4 > fr8)) fr4 = fr8;
    fr3 = fr4;
    fr4 = rdf32(sp + 0x8u);
    fr4 = fr4 - fr3;
    goto L_8c0530de;

L_8c0530dc:
    fr4 = fr3;

L_8c0530de:
    fr3 = rdf32(param_r4);
    fr3 = fr3 + fr4;
    wrf32(param_r4, fr3);
    fr2 = rdf32(r13);
    fr2 = fr2 + fr4;
    wrf32(r13, fr2);
    fr3 = rdf32(r1);
    fr3 = fr3 + fr4;
    wrf32(r1, fr3);
    fr2 = rdf32(r11);
    fr2 = fr2 + fr4;
    wrf32(r11, fr2);
    fr3 = rdf32(sp + 0xcu);
    if (!(fr3 == fr6)) goto L_8c053106;
    fr3 = rdf32(0x8c0fc434u);
    fr3 = fr3 * fr7;
    goto L_8c05310e;

L_8c053106:
    if ((r8 & 2u) == 0u) goto L_8c053124;

L_8c05310e:
    fr1 = rdf32(param_r4 + 0x4u);
    fr2 = rdf32(r13 + 0x4u);
    fr4 = fr3;
    fr1 = fr1 + fr2;
    fr2 = rdf32(r1 + 0x4u);
    fr1 = fr1 + fr2;
    fr2 = rdf32(r11 + 0x4u);
    fr1 = fr1 + fr2;
    fr1 = fr1 * fr5;
    fr4 = fr4 - fr1;
    goto L_8c05315e;

L_8c053124:
    if ((r8 & 8u) == 0u) goto L_8c05315c;
    fr5 = rdf32(param_r4 + 0x4u);
    wr32(sp + 0x20u, r13);
    fr4 = rdf32(r13 + 0x4u);
    if (fr5 > fr4) fr4 = fr5;
    wr32(sp + 0x1cu, r1);
    fr5 = rdf32(r1 + 0x4u);
    if (!(fr4 > fr5)) fr4 = fr5;
    wr32(sp + 0x18u, r11);
    fr5 = rdf32(r11 + 0x4u);
    if (!(fr4 > fr5)) fr4 = fr5;
    fr3 = fr4;
    fr4 = rdf32(sp + 0xcu);
    fr4 = fr4 - fr3;
    goto L_8c05315e;

L_8c05315c:
    fr4 = fr3;

L_8c05315e:
    fr3 = rdf32(param_r4 + 0x4u);
    fr3 = fr3 + fr4;
    wrf32(param_r4 + 0x4u, fr3);
    fr2 = rdf32(r13 + 0x4u);
    fr2 = fr2 + fr4;
    wrf32(r13 + 0x4u, fr2);
    fr3 = rdf32(r1 + 0x4u);
    fr3 = fr3 + fr4;
    wrf32(r1 + 0x4u, fr3);
    fr2 = rdf32(r11 + 0x4u);
    fr2 = fr2 + fr4;
    wrf32(r11 + 0x4u, fr2);

L_8c053178:
    return;
}
