#include "tc_rt.h"

/* Calls a guest function whose arguments are all in r4..r7 (no stack arguments). */
static u32 call_r4567(u32 target, u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs args = { { 0, 0, 0, 0 }, { 0 }, { 0 } };

    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    return tc_call(target, &args);
}

void fn_8c035bb8(s32 param_r4)
{
    /* Caller values of r8..r13 and PR are not inputs of this function; the save area gets 0. */
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0;
    u32 r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0;
    u32 r15 = 0x8cffe000u;
    u32 pr = 0;
    f32 fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f;

    /* 8c035bb8: push r13..r8 and PR, reserve 0x50 bytes. */
    r15 -= 4;
    wr32(r15, r13);
    r15 -= 4;
    wr32(r15, r12);
    r15 -= 4;
    wr32(r15, r11);
    r15 -= 4;
    wr32(r15, r10);
    r15 -= 4;
    wr32(r15, r9);
    r15 -= 4;
    wr32(r15, r8);
    r15 -= 4;
    wr32(r15, pr);
    r15 -= 0x50;

    r10 = (u32)param_r4;
    r2 = rd32(r10 + 0x64);
    r8 = 1;
    r9 = 0;
    if ((r2 & 0x06600000u) != 0) goto L_8c035bdc;
    goto L_8c035f82;

L_8c035bdc:
    r2 = rd32(r10 + 0x108);
    wr32(r15, r2);
    r1 = rd32(r10 + 0x64);
    r2 = 0x00200000u;
    if ((r1 & r2) == 0) goto L_8c035ce6;

    /* 8c035bec */
    r5 = rd32(r10 + 0x98);
    r4 = r15 + 0x44;
    call_r4567(0x8c033f30u, r4, r5, 0, 0);
    r2 = rd32(r15);
    r3 = rd32(r2 + 0x30);
    if ((r3 & r8) == 0) goto L_8c035c78;

    r13 = rd32(r15);
    r3 = rd32(r13 + 0x34);
    if (r3 == 0) goto L_8c035c4c;
    if ((rd8(r13 + 0x30) & 1) == 0) goto L_8c035c4c;

    /* 8c035c14 */
    r6 = rd32(r13 + 0x34) + 0xc;
    call_r4567(0x8c062d38u, r15 + 0x38, r13, r6, 0);
    r6 = r13 + 0x24;
    r4 = r15 + 0x38;
    r5 = r6;
    fr5 = rdf32(r5);
    r5 += 4;
    fr9 = rdf32(r4);
    r4 += 4;
    r3 = 0xfffffffeu;
    fr6 = rdf32(r5);
    r5 += 4;
    fr8 = rdf32(r4);
    r4 += 4;
    fr5 = fr5 - fr9;
    fr7 = rdf32(r5);
    fr4 = rdf32(r4);
    fr6 = fr6 - fr8;
    fr7 = fr7 - fr4;
    wrf32(r5, fr7);
    r5 -= 4;
    wrf32(r5, fr6);
    wrf32(r6, fr5);
    r2 = rd32(r13 + 0x30);
    r2 = r2 & r3;
    wr32(r13 + 0x30, r2);

L_8c035c4c:
    r4 = r8;
    goto L_8c035c7a;
L_8c035c78:
    r4 = r9;
L_8c035c7a:
    r2 = r15 + 0x44;
    r1 = rd32(r2);
    r3 = rd32(r15);
    r0 = rd32(r2 + 4);
    wr32(r3 + 0x24, r1);
    wr32(r3 + 0x28, r0);
    r1 = rd32(r2 + 8);
    wr32(r3 + 0x2c, r1);
    if (r4 == 0) goto L_8c035cdc;

    r13 = rd32(r15);
    r3 = rd32(r13 + 0x34);
    if (r3 == 0) goto L_8c035cdc;
    if ((rd8(r13 + 0x30) & 1) == 1) goto L_8c035cdc;

    /* 8c035ca6 */
    r6 = rd32(r13 + 0x34) + 0xc;
    call_r4567(0x8c062d38u, r15 + 0x38, r13, r6, 0);
    r6 = r13 + 0x24;
    r4 = r15 + 0x38;
    r5 = r6;
    fr7 = rdf32(r5);
    r5 += 4;
    fr8 = rdf32(r4);
    r4 += 4;
    fr6 = rdf32(r5);
    r5 += 4;
    fr9 = rdf32(r4);
    r4 += 4;
    fr7 = fr7 + fr8;
    fr5 = rdf32(r5);
    fr4 = rdf32(r4);
    fr6 = fr6 + fr9;
    fr5 = fr5 + fr4;
    wrf32(r5, fr5);
    r5 -= 4;
    wrf32(r5, fr6);
    wrf32(r6, fr7);
    r0 = rd32(r13 + 0x30);
    r0 = r0 | 1;
    wr32(r13 + 0x30, r0);

L_8c035cdc:
    r2 = rd32(r10 + 0x68);
    r2 = r2 | 0x20;
    wr32(r10 + 0x68, r2);

L_8c035ce6:
    r3 = 0x00400000u;
    r2 = rd32(r10 + 0x64);
    if ((r2 & r3) == 0) goto L_8c035d5e;

    /* 8c035cf2 */
    r2 = rd32(r15);
    r1 = rd32(r10 + 0x94);
    r0 = rd32(r1 + 4);
    r3 = rd32(r1);
    wr32(r2, r3);
    wr32(r2 + 4, r0);
    r0 = rd32(r1 + 0xc);
    r3 = rd32(r1 + 8);
    wr32(r2 + 8, r3);
    wr32(r2 + 0xc, r0);
    r0 = rd32(r1 + 0x14);
    r3 = rd32(r1 + 0x10);
    wr32(r2 + 0x10, r3);
    wr32(r2 + 0x14, r0);
    r0 = rd32(r1 + 0x1c);
    r3 = rd32(r1 + 0x18);
    wr32(r2 + 0x18, r3);
    wr32(r2 + 0x1c, r0);
    r3 = rd32(r1 + 0x20);
    wr32(r2 + 0x20, r3);
    r0 = rd32(r10 + 0x90);
    r0 = rd32(r0 + 0x64);
    if ((r0 & 0x80) == 0) goto L_8c035d54;

    /* 8c035d28 */
    r4 = call_r4567(0x8c0104feu, r10, 0, 0, 0);
    if (r4 == 0) goto L_8c035d54;

    /* 8c035d32 */
    r3 = r4 + 0x18;
    wr32(r15 + 4, r3);
    r4 = call_r4567(0x8c0104feu, rd32(r10 + 0x90), 0, 0, 0) + 0x18;
    r3 = rd32(r15 + 4);
    wr16(r3 + 0xc, rd16(r4 + 0xc));
    wr16(r3 + 0xe, rd16(r4 + 0xe));
    wr16(r3 + 0x10, rd16(r4 + 0x10));
    wr16(r3 + 0x12, rd16(r4 + 0x12));

L_8c035d54:
    r2 = rd32(r10 + 0x68);
    r2 = r2 | 0x20;
    wr32(r10 + 0x68, r2);

L_8c035d5e:
    r3 = 0x02000000u;
    r2 = rd32(r10 + 0x64);
    if ((r2 & r3) != 0) goto L_8c035d6e;
    goto L_8c035ea8;

    /* 8c035d6e */
L_8c035d6e:
    r5 = rd32(r10 + 0xa0);
    r4 = r15 + 0x44;
    call_r4567(0x8c033f30u, r4, r5, 0, 0);
    r3 = rd32(r15);
    r2 = rd32(r3 + 0x30);
    if ((r2 & r8) == 0) goto L_8c035df4;

    /* 8c035d82 */
    r13 = rd32(r15);
    r3 = rd32(r13 + 0x34);
    if (r3 == 0) goto L_8c035df0;
    if ((rd8(r13 + 0x30) & 1) == 0) goto L_8c035df0;

    /* 8c035d96 */
    r6 = rd32(r13 + 0x34) + 0xc;
    call_r4567(0x8c062d38u, r15 + 0x38, r13, r6, 0);
    r6 = r13 + 0x24;
    r4 = r15 + 0x38;
    r5 = r6;
    fr5 = rdf32(r5);
    r5 += 4;
    fr8 = rdf32(r4);
    r4 += 4;
    fr7 = rdf32(r5);
    r5 += 4;
    fr9 = rdf32(r4);
    r4 += 4;
    fr5 = fr5 - fr8;
    fr6 = rdf32(r5);
    fr4 = rdf32(r4);
    fr7 = fr7 - fr9;
    fr6 = fr6 - fr4;
    wrf32(r5, fr6);
    r5 -= 4;
    wrf32(r5, fr7);
    wrf32(r6, fr5);
    r2 = rd32(r13 + 0x30);
    r3 = 0xfffffffeu;
    r2 = r2 & r3;
    wr32(r13 + 0x30, r2);

L_8c035df0:
    r4 = r8;
    goto L_8c035df6;
L_8c035df4:
    r4 = r9;
L_8c035df6:
    r2 = r15 + 0x44;
    r1 = rd32(r2);
    r3 = rd32(r15);
    r0 = rd32(r2 + 4);
    wr32(r3 + 0x24, r1);
    wr32(r3 + 0x28, r0);
    r1 = rd32(r2 + 8);
    wr32(r3 + 0x2c, r1);
    if (r4 == 0) goto L_8c035e58;

    /* 8c035e0c */
    r13 = rd32(r15);
    r3 = rd32(r13 + 0x34);
    if (r3 == 0) goto L_8c035e58;
    if ((rd8(r13 + 0x30) & 1) == 1) goto L_8c035e58;

    /* 8c035e22 */
    r6 = rd32(r13 + 0x34) + 0xc;
    call_r4567(0x8c062d38u, r15 + 0x38, r13, r6, 0);
    r6 = r13 + 0x24;
    r4 = r15 + 0x38;
    r5 = r6;
    fr5 = rdf32(r5);
    r5 += 4;
    fr9 = rdf32(r4);
    r4 += 4;
    fr6 = rdf32(r5);
    r5 += 4;
    fr8 = rdf32(r4);
    r4 += 4;
    fr5 = fr5 + fr9;
    fr7 = rdf32(r5);
    fr4 = rdf32(r4);
    fr6 = fr6 + fr8;
    fr7 = fr7 + fr4;
    wrf32(r5, fr7);
    r5 -= 4;
    wrf32(r5, fr6);
    wrf32(r6, fr5);
    r0 = rd32(r13 + 0x30);
    r0 = r0 | 1;
    wr32(r13 + 0x30, r0);

L_8c035e58:
    r0 = rd32(r10 + 0xa0);
    r0 = rd32(r0 + 0x64);
    if ((r0 & 0x80) == 0) goto L_8c035e94;

    /* 8c035e64 */
    r13 = rd32(r10 + 0x10c);
    r5 = rd32(r15) + 0x24;
    call_r4567(0x8c04efa8u, 0x1bc + r13, r5, 0xc, 0);
    r5 = rd32(r15) + 0x24;
    call_r4567(0x8c04efa8u, 0x1ec + r13, r5, 0xc, 0);
    r5 = 0xd8 + r13;
    call_r4567(0x8c04efa8u, 0x1f8 + r13, r5, 0xc, 0);
    fr3 = rdf32(r13 + 0xe4);
    wrf32(r13 + 0x204, fr3);

L_8c035e94:
    r2 = rd32(r10 + 0x64);
    r2 = r2 & 0xfdffffffu;
    wr32(r10 + 0x64, r2);
    r1 = rd32(r10 + 0x68);
    r1 = r1 | 0x20;
    wr32(r10 + 0x68, r1);

L_8c035ea8:
    r0 = rd32(r10 + 0x64);
    if ((r0 & 0x04000000u) == 0) goto L_8c035f46;

    /* 8c035eb2 */
    r2 = rd32(r15);
    r4 = rd32(r10 + 0x9c);
    r4 = rd32(r4 + 0x108);
    r0 = rd32(r4 + 4);
    r1 = rd32(r4);
    wr32(r2, r1);
    wr32(r2 + 4, r0);
    r0 = rd32(r4 + 0xc);
    r1 = rd32(r4 + 8);
    wr32(r2 + 8, r1);
    wr32(r2 + 0xc, r0);
    r0 = rd32(r4 + 0x14);
    r1 = rd32(r4 + 0x10);
    wr32(r2 + 0x10, r1);
    wr32(r2 + 0x14, r0);
    r0 = rd32(r4 + 0x1c);
    r1 = rd32(r4 + 0x18);
    wr32(r2 + 0x18, r1);
    wr32(r2 + 0x1c, r0);
    r1 = rd32(r4 + 0x20);
    wr32(r2 + 0x20, r1);
    r0 = rd32(r10 + 0x9c);
    r0 = rd32(r0 + 0x64);
    if ((r0 & 0x80) == 0) goto L_8c035f30;

    /* 8c035eec */
    r4 = call_r4567(0x8c0104feu, r10, 0, 0, 0);
    if (r4 == 0) goto L_8c035f18;

    /* 8c035ef6 */
    r2 = r4 + 0x18;
    wr32(r15 + 4, r2);
    r4 = call_r4567(0x8c0104feu, rd32(r10 + 0x9c), 0, 0, 0) + 0x18;
    r3 = rd32(r15 + 4);
    wr16(r3 + 0xc, rd16(r4 + 0xc));
    wr16(r3 + 0xe, rd16(r4 + 0xe));
    wr16(r3 + 0x10, rd16(r4 + 0x10));
    wr16(r3 + 0x12, rd16(r4 + 0x12));

L_8c035f18:
    r13 = rd32(r10 + 0x10c);
    r5 = rd32(r15);
    call_r4567(0x8c04efa8u, 0x198 + r13, r5, 0x24, 0);
    r5 = rd32(r15);
    call_r4567(0x8c04efa8u, 0x1c8 + r13, r5, 0x24, 0);

L_8c035f30:
    r2 = rd32(r10 + 0x64);
    r2 = r2 & 0xfbffffffu;
    wr32(r10 + 0x64, r2);
    r1 = rd32(r10 + 0x68);
    r1 = r1 | 0x80;
    wr32(r10 + 0x68, r1);

L_8c035f46:
    r0 = rd32(r10 + 0x64);
    if ((r0 & 0x10) != 0) goto L_8c035f82;
    call_r4567(0x8c04472au, r10 + 0xa4, 0, 0, 0);

L_8c035f82:
    r2 = rd32(r10 + 0x64);
    if ((r2 & 0x00080000u) != 0) goto L_8c035f90;
    goto L_8c0360bc;

    /* 8c035f90 */
L_8c035f90:
    r7 = rd32(r10 + 0x10c);
    r4 = 0x50 + r7;
    r0 = rd32(0x8c0c78a0u);
    r4 = rd32(r4);
    r0 = rd32(r0 + 0x1c8);
    r4 = r4 - 1;
    r4 = r4 << 2;
    r4 = rd32(r0 + r4);
    r5 = rd32(r4 + 0x108);
    r0 = rd32(r4 + 0x64);
    if ((r0 & 2) == 0) goto L_8c035fd4;

    /* 8c035fb4 */
    r4 = rd32(r10 + 0x10c);
    fr4 = 0.0f;
    wrf32(r4 + 0x15c, fr4);
    wrf32(r4 + 0x160, fr4);
    wr32(r7 + 0x50, r9);
    r2 = rd32(r10 + 0x64);
    r2 = r2 & 0xfff7ffffu;
    wr32(r10 + 0x64, r2);
    goto L_8c0360bc;

    /* 8c035fd4 */
L_8c035fd4:
    r13 = rd32(r10 + 0x108);
    r6 = r15 + 0x44;
    r12 = r15;
    r4 = r6 + 0x8;
    fr5 = rdf32(r13 + 0x20);
    fr4 = rdf32(r13 + 0x14);
    fr6 = rdf32(r13 + 0x8);
    r12 = r12 + 0x38;
    wrf32(r4, fr5);
    r4 -= 4;
    wrf32(r4, fr4);
    r4 = r5;
    wrf32(r6, fr6);
    r6 = r13;
    r4 = r4 + 0x24;
    r5 = r12;
    r6 = r6 + 0x24;
    fr9 = rdf32(r4);
    r4 += 4;
    fr7 = rdf32(r6);
    r6 += 4;
    r5 = r5 + 0x8;
    fr8 = rdf32(r4);
    r4 += 4;
    fr6 = rdf32(r6);
    r6 += 4;
    fr9 = fr9 - fr7;
    fr5 = rdf32(r4);
    fr4 = rdf32(r6);
    fr8 = fr8 - fr6;
    fr5 = fr5 - fr4;
    wrf32(r5, fr5);
    r5 -= 4;
    wrf32(r5, fr8);
    wrf32(r12, fr9);
    r0 = rd32(r10 + 0x64);
    if ((r0 & 0x80) == 0) goto L_8c036042;

    /* 8c036022 */
    r0 = rd32(r10 + 0x100);
    r0 = rd32(r0);
    r7 = (r0 == 0x0au) ? r9 : r8;
    r5 = r15 + 0x44;
    r6 = r15 + 0x38;
    call_r4567(0x8c035af0u, r10, r5, r6, r7);
    goto L_8c0360bc;

L_8c036042:
    if ((r0 & 0x20) == 0) goto L_8c03606c;

    /* 8c036046 */
    r2 = rd32(r10 + 0x10c);
    r3 = r15 + 0x38;
    wr32(r15 + 4, r2);
    r15 -= 4;
    wr32(r15, r3);
    r3 = 0xd8u;
    r5 = r15;
    r7 = rd32(r15 + 8);
    r6 = r15;
    r4 = r15;
    r5 = r15 + 0x10;
    r7 = r7 + r3;
    r6 = r15 + 0x48;
    r4 = r15 + 0xc;
    {
        TcArgs args = { { 0, 0, 0, 0 }, { 0 }, { 0 } };

        args.r[0] = r4;
        args.r[1] = r5;
        args.r[2] = r6;
        args.r[3] = r7;
        args.s[0] = rd32(r15);
        tc_call(0x8c0126ecu, &args);
    }
    r15 += 4;
    goto L_8c0360bc;

    /* 8c03606c */
L_8c03606c:
    r2 = rd32(r7 + 0x4c);
    if (r2 != 0) goto L_8c036098;
    fr3 = 1.0f;
    goto L_8c03609c;
L_8c036098:
    fr3 = rdf32(0x8c036184u);
L_8c03609c:
    r5 = r15;
    r4 = r15;
    wrf32(r15 + 0x10, fr3);
    call_r4567(0x8c063182u, r15 + 0x14, r15 + 0x38, 0, 0);
    fr4 = rdf32(r15 + 0x10);
    {
        TcArgs args = { { 0, 0, 0, 0 }, { 0 }, { 0 } };

        args.r[0] = r13;
        args.r[1] = r13;
        args.r[2] = r15 + 0x14;
        args.fr[0] = fr4;
        tc_call(0x8c063f34u, &args);
    }

L_8c0360bc:
    return;
}
