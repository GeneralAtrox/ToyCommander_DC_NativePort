#include "tc_rt.h"

static TcArgs mk_args(u32 a0, u32 a1, u32 a2, u32 a3, u32 s0, u32 s1)
{
    TcArgs t;
    t.r[0] = a0;
    t.r[1] = a1;
    t.r[2] = a2;
    t.r[3] = a3;
    t.fr[0] = 0.0f;
    t.fr[1] = 0.0f;
    t.fr[2] = 0.0f;
    t.fr[3] = 0.0f;
    t.fr[4] = 0.0f;
    t.fr[5] = 0.0f;
    t.fr[6] = 0.0f;
    t.fr[7] = 0.0f;
    t.s[0] = s0;
    t.s[1] = s1;
    t.s[2] = 0u;
    t.s[3] = 0u;
    t.s[4] = 0u;
    t.s[5] = 0u;
    t.s[6] = 0u;
    t.s[7] = 0u;
    t.rlo[0] = 0u;
    t.rlo[1] = 0u;
    t.rlo[2] = 0u;
    t.rlo[3] = 0u;
    return t;
}

s32 fn_8c0905f0(u32 param_1, u32 param_2, u32 param_3)
{
    u32 r0 = 0u;
    u32 r1 = 0u;
    u32 r2 = 0u;
    u32 r3 = 0u;
    u32 r4 = param_1;
    u32 r5 = param_2;
    u32 r6 = 0u;
    u32 r7 = param_3;
    u32 r8 = 0u;
    u32 r9 = 0u;
    u32 r10 = 0u;
    u32 r11 = 0u;
    u32 r12 = 0u;
    u32 r13 = 0u;
    u32 macl = 0u;
    u32 fr4 = 0u;
    u32 fp = 0x8cffdfa4u;
    TcArgs a;

    wr32(fp + 8u, r5);
    r11 = r4;
    r5 = 0x8c0a37a8u;
    r6 = 4u;
    r4 = r11 + 0x58u;
    a = mk_args(r4, r5, r6, r7, 0u, 0u);
    r0 = tc_call(0x8c068330u, &a);
    if (r0 != 0u) goto L812;

    r0 = 0x64u;
    r2 = 0x300u;
    r3 = rd16(r11 + r0);
    if (r3 != r2) goto L812;

    r6 = rd32(r11);
    r0 = 4u;
    r5 = 0x00ff0000u;
    r1 = r6;
    r2 = r6;
    r1 &= r5;
    r4 = 0x0000ff00u;
    r2 >>= 16;
    r3 = r6;
    r1 >>= 8;
    r2 >>= 8;
    r2 |= r1;
    r1 = r6;
    r1 &= r4;
    r3 <<= 16;
    r1 <<= 8;
    r3 <<= 8;
    r2 |= r1;
    r2 |= r3;
    wr32(r11, r2);
    fr4 = rd32(r11 + r0);
    r0 = 0x2cu;
    wr32(fp + r0, fr4);
    r6 = rd32(fp + r0);
    r1 = r6;
    r3 = r6;
    r1 &= r5;
    r3 >>= 16;
    r3 >>= 8;
    r1 >>= 8;
    r3 |= r1;
    r1 = r6;
    r2 = r6;
    r1 &= r4;
    r1 <<= 8;
    r2 <<= 16;
    r3 |= r1;
    r2 <<= 8;
    r3 |= r2;
    wr32(fp + r0, r3);
    fr4 = rd32(fp + r0);
    r0 = 4u;
    wr32(r11 + r0, fr4);

    r0 = 0x5cu;
    r6 = rd16(r11 + r0);
    r3 = r6;
    r1 = r6 & 0xffu;
    r3 &= r4;
    r1 <<= 8;
    r3 = (u32)((s32)r3 >> 8);
    r3 |= r1;
    wr16(r11 + r0, (u16)r3);

    r0 = 0x5eu;
    r6 = rd16(r11 + r0);
    r3 = r6;
    r1 = r6 & 0xffu;
    r3 &= r4;
    r1 <<= 8;
    r3 = (u32)((s32)r3 >> 8);
    r3 |= r1;
    wr16(r11 + r0, (u16)r3);

    r0 = 0x60u;
    fr4 = rd32(r11 + r0);
    r0 = 0x2cu;
    r8 = fp + 0x30u;
    wr32(fp + r0, fr4);

    r0 = 0x2cu;
    r6 = rd32(fp + r0);
    r9 = 0u;
    r3 = r6;
    r5 &= r6;
    r3 >>= 16;
    r2 = r6;
    r4 &= r6;
    r5 >>= 8;
    r3 >>= 8;
    r4 <<= 8;
    r2 <<= 16;
    r3 |= r5;
    r2 <<= 8;
    r3 |= r4;
    r3 |= r2;
    wr32(fp + 0x2cu, r3);
    r3 = r11 + 0x68u;
    fr4 = rd32(fp + r0);
    r0 = 0x60u;
    wr32(r11 + r0, fr4);
    wr32(r8, r3);
    wr32(fp + 0x14u, r9);

    r3 = rd32(r8);
    r2 = rd8(r3);
    if (r2 == 0u) goto L70C;

L6EC:
    r4 = rd32(fp + 0x14u);
    r4 <<= 2;
    r4 += r8;
    r3 = rd32(r4);
    r3 += 4u;
    wr32(r4 + 4u, r3);
    r2 = rd32(fp + 0x14u);
    r2 += 1u;
    wr32(fp + 0x14u, r2);
    r0 = r2;
    r0 <<= 2;
    r3 = rd32(r8 + r0);
    r1 = rd8(r3);
    if (r1 != 0u) goto L6EC;

L70C:
    wr32(fp + 4u, r9);
    r3 = rd32(fp + 8u);
    if (r3 == 0u) goto L71E;
    r4 = rd32(fp + 8u);
    wr32(r4 + 0xcu, r9);
    wr32(r4 + 0x10u, r9);
    wr32(r4 + 0x14u, r9);
    wr32(r4 + 8u, r9);

L71E:
    r3 = rd32(fp + 0x14u);
    r4 = r9;
    r5 = 8u;
    if ((s32)r3 < 0) goto L7DC;

L728:
    r0 = r4;
    r0 <<= 2;
    r0 = rd32(r8 + r0);
    r0 = rd8(r0 + 1u);
    if (r0 != 8u) goto L812;
    r2 = 1u;
    if ((s32)r4 > (s32)r2) goto L812;
    r0 = r4;
    r0 <<= 2;
    r0 = rd32(r8 + r0);
    r0 = rd8(r0 + 3u);
    if ((r0 & 0x80u) == 0u) goto L774;
    r2 = rd32(fp + 8u);
    if (r2 == 0u) goto L76E;
    r3 = rd32(fp + 8u);
    wr32(r3 + 0xcu, r5);
L76E:
    r3 = rd32(fp + 4u);
    r3 += 1u;
    wr32(fp + 4u, r3);

L774:
    r0 = r4;
    r0 <<= 2;
    r0 = rd32(r8 + r0);
    r0 = rd8(r0 + 3u);
    if ((r0 & 0x40u) == 0u) goto L794;
    r2 = rd32(fp + 8u);
    if (r2 == 0u) goto L78E;
    r3 = rd32(fp + 8u);
    wr32(r3 + 0x10u, r5);
L78E:
    r3 = rd32(fp + 4u);
    r3 += 1u;
    wr32(fp + 4u, r3);

L794:
    r0 = r4;
    r0 <<= 2;
    r0 = rd32(r8 + r0);
    r0 = rd8(r0 + 3u);
    if ((r0 & 0x20u) == 0u) goto L7B4;
    r2 = rd32(fp + 8u);
    if (r2 == 0u) goto L7AE;
    r3 = rd32(fp + 8u);
    wr32(r3 + 0x14u, r5);
L7AE:
    r3 = rd32(fp + 4u);
    r3 += 1u;
    wr32(fp + 4u, r3);

L7B4:
    r0 = r4;
    r0 <<= 2;
    r0 = rd32(r8 + r0);
    r0 = rd8(r0 + 3u);
    if ((r0 & 0x10u) == 0u) goto L7D4;
    r2 = rd32(fp + 8u);
    if (r2 == 0u) goto L7CE;
    r3 = rd32(fp + 8u);
    wr32(r3 + 8u, r5);
L7CE:
    r3 = rd32(fp + 4u);
    r3 += 1u;
    wr32(fp + 4u, r3);

L7D4:
    r3 = rd32(fp + 0x14u);
    r4 += 1u;
    if (!((s32)r4 > (s32)r3)) goto L728;

L7DC:
    r0 = rd32(fp + 0x14u);
    r0 <<= 2;
    r12 = rd32(r8 + r0);
    r0 = 0x5cu;
    r3 = rd16(r11 + r0);
    r0 = 0x5eu;
    r2 = rd16(r11 + r0);
    r12 += 4u;
    macl = (r2 & 0xffffu) * (r3 & 0xffffu);
    r3 = 0x8c04f0ccu;
    r4 = macl;
    r4 <<= 2;
    a = mk_args(r4, r5, r6, r7, 0u, 0u);
    r0 = tc_call(r3, &a);
    r10 = r0;
    if (r10 != 0u) goto L830;

    r2 = 0x8c0dfb50u;
    r3 = 1u;
    r1 = 0x8c0a37ccu;
    wr32(r2, r3);
    r4 = 0x8c0dfb54u;
    r2 = 0x8c06829cu;
    r3 = 0x8c0a37b0u;
    wr32(fp - 4u, r1);
    wr32(fp - 8u, r3);
    a = mk_args(r4, r5, r6, r7, r3, r1);
    (void)tc_call(r2, &a);
    goto L812;

L830:
    r0 = 0x5cu;
    r3 = rd16(r11 + r0);
    r0 = 0x5eu;
    r2 = rd16(r11 + r0);
    macl = (r2 & 0xffffu) * (r3 & 0xffffu);
    r3 = 0x8c04eed8u;
    r5 = macl;
    r5 <<= 2;
    r4 = r10;
    a = mk_args(r4, r5, r6, r7, 0u, 0u);
    (void)tc_call(r3, &a);
    r0 = 0x5eu;
    wr32(fp + 0xcu, r9);
    r3 = rd16(r11 + r0);
    r4 = r9;
    if ((s32)r3 > 0) goto L856;
    goto Laec;

L856:
    wr32(fp + 0x18u, r9);
    r3 = rd32(fp + 0x14u);
    if ((s32)r3 < 0) goto Lad8;

L862:
    r0 = rd32(fp + 0x18u);
    r0 <<= 2;
    r0 = rd32(r8 + r0);
    r0 = rd8(r0 + 2u);
    if ((r0 & 2u) != 0u) goto L874;
    goto L9FA;

L874:
    r0 = 0x5cu;
    r5 = rd32(fp + 0xcu);
    r6 = rd16(r11 + r0);
    macl = r5 * r6;
    r3 = r6;
    wr32(fp + 0x1cu, r6);
    r13 = rd32(fp + 0x18u);
    r5 = macl;
    r13 <<= 2;
    r5 <<= 2;
    r13 += r8;
    if ((s32)r3 > 0) goto L894;
    goto Lac8;

L894:
    r0 = r4;
    r3 = rd8(r12 + r0);
    r2 = 0x80u;
    if (r3 >= r2) goto L928;
    r0 = r4;
    r6 = rd8(r12 + r0);
    r4 += 1u;
    r6 += 1u;
    wr32(fp, r9);
    if ((s32)r6 > 0) goto L8B8;
    goto L9E8;

L8B8:
    r0 = rd32(r13);
    r0 = rd8(r0 + 3u);
    if ((r0 & 0x80u) == 0u) goto L8D0;
    r2 = r5 + r10;
    r0 = rd8(r12 + r4);
    r4 += 1u;
    wr8(r2 + 2u, (u8)r0);

L8D0:
    r0 = rd32(r13);
    r0 = rd8(r0 + 3u);
    if ((r0 & 0x40u) == 0u) goto L8E8;
    r2 = r5 + r10;
    r0 = rd8(r12 + r4);
    r4 += 1u;
    wr8(r2 + 1u, (u8)r0);

L8E8:
    r0 = rd32(r13);
    r0 = rd8(r0 + 3u);
    if ((r0 & 0x20u) == 0u) goto L900;
    r0 = r5;
    r3 = rd8(r12 + r4);
    r4 += 1u;
    wr8(r10 + r0, (u8)r3);

L900:
    r0 = rd32(r13);
    r0 = rd8(r0 + 3u);
    if ((r0 & 0x10u) == 0u) goto L918;
    r2 = r5 + r10;
    r0 = rd8(r12 + r4);
    r4 += 1u;
    wr8(r2 + 3u, (u8)r0);

L918:
    r3 = rd32(fp);
    r5 += 4u;
    r3 += 1u;
    wr32(fp, r3);
    if ((s32)r3 < (s32)r6) goto L8B8;
    goto L9E8;

L928:
    r0 = r4;
    r3 = rd8(r12 + r0);
    if (r3 != r2) goto L95C;
    r4 += 1u;
    r0 = r4;
    r3 = rd8(r12 + r0);
    r4 += 1u;
    r6 = r3;
    r6 <<= 8;
    wr32(fp, r3);
    r0 = r4;
    r1 = rd8(r12 + r0);
    r4 += 1u;
    r6 += r1;
    goto L968;

L95C:
    r0 = r4;
    r6 = rd8(r12 + r0);
    r4 += 1u;
    r6 -= 0x7fu;

L968:
    r3 = r4 + r12;
    r2 = r3 + 1u;
    wr32(fp + 0x20u, r9);
    wr32(fp, r3);
    wr32(fp + 0x24u, r2);
    r1 = rd32(fp);
    r1 += 2u;
    wr32(fp + 0x28u, r1);
    if ((s32)r6 <= 0) goto L9E6;

L980:
    r0 = rd32(r13);
    r0 = rd8(r0 + 3u);
    r7 = r9;
    if ((r0 & 0x80u) == 0u) goto L998;
    r0 = rd32(fp);
    r2 = r5 + r10;
    r0 = rd8(r0);
    r7 += 1u;
    wr8(r2 + 2u, (u8)r0);

L998:
    r3 = r5 + r10;
    wr32(fp + 0x10u, r3);
    r0 = rd32(r13);
    r0 = rd8(r0 + 3u);
    if ((r0 & 0x40u) == 0u) goto L9B2;
    r0 = rd32(fp + 0x24u);
    r7 += 1u;
    r2 = rd32(fp + 0x10u);
    r0 = rd8(r0);
    wr8(r2 + 1u, (u8)r0);

L9B2:
    r0 = rd32(r13);
    r0 = rd8(r0 + 3u);
    if ((r0 & 0x20u) == 0u) goto L9C6;
    r3 = rd32(fp + 0x28u);
    r7 += 1u;
    r2 = rd32(fp + 0x10u);
    r1 = rd8(r3);
    wr8(r2, (u8)r1);

L9C6:
    r0 = rd32(r13);
    r0 = rd8(r0 + 3u);
    r5 += 4u;
    if ((r0 & 0x10u) == 0u) goto L9DC;
    r0 = rd32(fp);
    r7 += 1u;
    r2 = rd32(fp + 0x10u);
    r0 = rd8(r0);
    wr8(r2 + 3u, (u8)r0);

L9DC:
    r3 = rd32(fp + 0x20u);
    r3 += 1u;
    wr32(fp + 0x20u, r3);
    if ((s32)r3 < (s32)r6) goto L980;

L9E6:
    r4 += r7;

L9E8:
    r3 = rd32(fp + 0x1cu);
    r3 -= r6;
    wr32(fp + 0x1cu, r3);
    if ((s32)r3 > 0) goto L894;
    goto Lac8;

L9FA:
    r0 = 0x5cu;
    r13 = rd32(fp + 0x18u);
    r3 = rd16(r11 + r0);
    r5 = r9;
    r13 <<= 2;
    r13 += r8;
    if ((s32)r3 <= 0) goto Lac8;

LA0C:
    r0 = rd32(r13);
    r0 = rd8(r0 + 3u);
    r6 = r5;
    if ((r0 & 0x80u) == 0u) goto LA3E;
    r0 = 0x5cu;
    r3 = rd32(fp + 0xcu);
    r2 = rd16(r11 + r0);
    r1 = rd32(fp + 4u);
    macl = r3 * r2;
    r2 = macl;
    macl = r2 * r1;
    r2 = macl;
    r0 = r5;
    r0 <<= 2;
    r2 += r0;
    r2 += r10;
    r0 = r4;
    r0 = rd8(r12 + r0);
    r4 += 1u;
    wr8(r2 + 2u, (u8)r0);

LA3E:
    r0 = rd32(r13);
    r0 = rd8(r0 + 3u);
    r6 <<= 2;
    if ((r0 & 0x40u) == 0u) goto LA6A;
    r0 = 0x5cu;
    r3 = rd32(fp + 0xcu);
    r2 = rd16(r11 + r0);
    r1 = rd32(fp + 4u);
    macl = r3 * r2;
    r2 = macl;
    macl = r2 * r1;
    r2 = macl;
    r2 += r6;
    r2 += r10;
    r0 = r4;
    r0 = rd8(r12 + r0);
    r4 += 1u;
    wr8(r2 + 1u, (u8)r0);

LA6A:
    r0 = rd32(r13);
    r0 = rd8(r0 + 3u);
    if ((r0 & 0x20u) == 0u) goto LA92;
    r0 = 0x5cu;
    r3 = rd32(fp + 0xcu);
    r0 = rd16(r11 + r0);
    r1 = r4;
    r2 = rd32(fp + 4u);
    r1 = r4 + r12;
    r1 = rd8(r1);
    macl = r3 * r0;
    r4 += 1u;
    r0 = macl;
    macl = r2 * r0;
    r0 = macl;
    r0 += r6;
    wr8(r10 + r0, (u8)r1);

LA92:
    r0 = rd32(r13);
    r0 = rd8(r0 + 3u);
    r5 += 1u;
    if ((r0 & 0x10u) == 0u) goto LABE;
    r0 = 0x5cu;
    r3 = rd32(fp + 0xcu);
    r2 = rd16(r11 + r0);
    r1 = rd32(fp + 4u);
    macl = r3 * r2;
    r2 = macl;
    macl = r2 * r1;
    r2 = macl;
    r2 += r6;
    r2 += r10;
    r0 = r4;
    r0 = rd8(r12 + r0);
    r4 += 1u;
    wr8(r2 + 3u, (u8)r0);

LABE:
    r0 = 0x5cu;
    r3 = rd16(r11 + r0);
    if ((s32)r5 >= (s32)r3) goto Lac8;
    goto LA0C;

Lac8:
    r2 = rd32(fp + 0x18u);
    r2 += 1u;
    wr32(fp + 0x18u, r2);
    r3 = rd32(fp + 0x14u);
    if ((s32)r2 > (s32)r3) goto Lad8;
    goto L862;

Lad8:
    r0 = 0x5eu;
    r2 = rd32(fp + 0xcu);
    r2 += 1u;
    wr32(fp + 0xcu, r2);
    r3 = rd16(r11 + r0);
    if ((s32)r2 >= (s32)r3) goto Laec;
    goto L856;

Laec:
    r2 = rd32(fp + 8u);
    if (r2 == 0u) goto Lb06;
    r0 = 0x5cu;
    r3 = rd32(fp + 8u);
    r2 = rd16(r11 + r0);
    r0 = 0x5eu;
    wr32(r3, r2);
    r2 = rd16(r11 + r0);
    r3 = rd32(fp + 8u);
    wr32(r3 + 4u, r2);

Lb06:
    return (s32)r10;

L812:
    return 0;
}
