#include "tc_rt.h"

static u32 callB(u32 target, u32 a4, u32 a5, u32 a6)
{
    TcArgs a;
    u32 i;
    for (i = 0; i < 4; i++) {
        a.r[i] = 0;
        a.rlo[i] = 0;
    }
    for (i = 0; i < 8; i++) {
        a.fr[i] = 0.0f;
        a.s[i] = 0;
    }
    a.r[0] = a4;
    a.r[1] = a5;
    a.r[2] = a6;
    return tc_call(target, &a);
}

static u32 callA(u32 target, u32 a4, u32 a5, u32 a6, u32 a0, u32 a1)
{
    TcArgs a;
    u32 i;
    for (i = 0; i < 4; i++) {
        a.r[i] = 0;
        a.rlo[i] = 0;
    }
    for (i = 0; i < 8; i++) {
        a.fr[i] = 0.0f;
        a.s[i] = 0;
    }
    a.r[0] = a4;
    a.r[1] = a5;
    a.r[2] = a6;
    a.rlo[0] = a0;
    a.rlo[1] = a1;
    return tc_call(target, &a);
}

u32 fn_8c098388(u32 param_1, u32 param_2)
{
    const u32 F = 0x8cffdfacu;
    u32 r14 = param_1;
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0;
    u32 r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0;
    u32 ret = 0;

    r4 = r14;
    r5 = param_2;
    (void)callB(0x8c097c58u, r4, r5, 0u);
    r12 = r5;
    r0 = 0xb8u;
    r2 = rd32(r14);
    r3 = rd32(r2 + r0);
    wr32(F + 0x0cu, r3);
    r0 = 0x17cu;
    r2 = rd32(r14 + r0);
    if (r2 != 0u) {
        return 0;
    }
    r5 = 0x800u;
    r8 = 0;
    if ((s32)r12 >= (s32)r5) {
        goto L_83fc;
    }
    if (r12 != 0u) {
        return 0;
    }
    r12 = rd32(r14 + 0x58u);
    r0 = 0x5cu;
    r3 = rd32(r14 + 0x5cu);
    if (r3 != 0u) {
        r4 = 0x8c0b0230u;
        r3 = rd32(r4);
        r3 = r3 + 1u;
        wr32(r4, r3);
        r3 = r3 - 1u;
        r2 = rd32(r14 + 0x5cu);
        if ((s32)r3 >= (s32)r2) {
            r12 = r12 + r5;
            wr32(r4, r8);
        }
    }
    goto L_841a;

L_83fc:
    r4 = 0x400u;
    r3 = r12;
    if ((r4 & r3) != 0u) {
        r5 = 0x8c0b0234u;
        r12 = r12 - r4;
        r0 = rd32(r5);
        r0 = (r0 == 0u) ? 1u : 0u;
        wr32(r5, r0);
        if (r0 == 0u) {
            r12 = r12 - r4;
        } else {
            r12 = r12 + r4;
        }
    }

L_841a:
    r0 = 0x180u;
    r11 = 0x7ffu;
    r4 = rd32(r14 + r0);
    if (r4 == 0u) {
        goto L_890c;
    }
    r0 = rd32(r14 + 0x10u);
    r5 = r0;
    if (r0 != 5u && r0 != 7u) {
        goto L_8448;
    }
    {
        r0 = 0x48u;
        r2 = F + 0x24u;
        wr32(F, r2);
        r3 = rd32(r14 + 0x48u);
        if (r3 == 0u) {
            wr32(F + 4u, r8);
        }
    }

L_8448:
    r0 = 0x68u;
    r3 = rd32(r14 + 0x68u) + r4;
    wr32(r14 + 0x68u, r3);
    r0 = 0x60u;
    r2 = rd32(r14 + 0x60u);
    r3 = rd32(r14 + 0x14u);
    r4 = r4 + r2;
    if (r4 > r3) {
        r0 = 0x68u;
        r3 = 0x8c081b74u;
        r4 = rd32(r14 + 0x68u);
        r1 = r4;
        r0 = rd32(r14 + 0x14u);
        ret = callA(0x8c081b74u, r4, r5, r6, r0, r1);
        r0 = ret;
        r2 = r4 - r0;
        wr32(F + 8u, r2);
    } else {
        wr32(F + 8u, r8);
    }
    r0 = 0x68u;
    r1 = rd32(r14 + 0x68u);
    r0 = rd32(r14 + 0x14u);
    ret = callA(0x8c081b74u, r4, r5, r6, r0, r1);
    r0 = ret;
    wr32(r14 + 0x60u, r0);
    r0 = rd32(r14 + 0x10u);
    r4 = r0;
    if (r0 == 5u) {
        r0 = 0x1a8u;
        wr32(F + 0x18u, r8);
        wr32(F + 0x1cu, r8);
    } else {
        r0 = r4;
        if (r0 == 7u) {
            r0 = 0x1a8u;
            wr32(F + 0x18u, r8);
            wr32(F + 0x1cu, r8);
        } else {
            r0 = 0x44u;
        }
    }
    r4 = rd32(r14 + r0);
    r0 = 0x48u;
    r13 = rd32(r14 + 0x48u);
    r9 = 0x30u;
    r2 = rd32(r14 + 0x38u);
    r3 = r13;
    r13 = r13 << 1;
    r13 = r13 + r3;
    r3 = r4;
    r4 = r4 << 1;
    r4 = r4 + r3;
    r4 = r4 << 2;
    r13 = r13 << 2;
    wr32(F + 0x14u, r4);
    r13 = r13 + r2;
    r10 = 1u;
    goto L_889a;

L_8898:
    r13 = r13 + 12u;

L_889a:
    r2 = rd32(r14 + 0x38u);
    r3 = rd32(F + 0x14u);
    r2 = r2 + r3;
    if (r13 > r2) {
        goto L_88a8;
    }

    /* loop body (84d0) */
    r0 = rd32(r14 + 0x10u);
    r4 = r0;
    if (r0 != 5u) {
        r0 = r4;
        if (r0 != 7u) {
            goto L_8686;
        }
    }
    if (rd32(r13) != 0u) {
        goto L_8686;
    }
    if (rd32(r13 + 4u) != 0u) {
        goto L_8686;
    }
    r4 = rd32(F + 0x18u);
    if (r4 != 0u) {
        r2 = rd32(F + 0x1cu);
        if (r2 != 0u) {
            r5 = rd32(F + 0x1cu);
            r3 = r5 & r10;
            r4 = r4 + r5;
            r4 = r4 + r3;
            r4 = r4 + 4u;
            wr32(F + 4u, r4);
        }
    }
    /* 8512 */
    r0 = 0x44u;
    r3 = rd32(r14 + 0x44u);
    r0 = 0x1a8u;
    r2 = rd32(r14 + 0x1a8u);
    if (r2 == r3) {
        r3 = rd32(r14 + 0x44u);
        wr32(r14 + 0x1a8u, r3);
        r3 = rd32(r14 + 0x48u) + 1u;
        wr32(r14 + 0x48u, r3);
        return 0;
    }
L_8530:
    /* 8530 */
    r2 = rd32(F + 8u);
    if (r2 == 0u) {
        goto L_8558;
    }
    r2 = rd32(F + 4u);
    r3 = rd32(r14 + 0x20u);
    r1 = rd32(F + 8u);
    r2 = r2 + r3;
    if (!(r2 >= r1)) {
        goto L_8558;
    }
    r1 = rd32(F + 4u);
    r3 = rd32(r14 + 0x20u);
    r4 = rd32(r14 + 0x14u);
    r1 = r1 + r3;
    r0 = r4;
    ret = callA(0x8c081b74u, r4, r5, r6, r0, r1);
    r0 = ret;
    r2 = rd32(r14 + 0x1cu);
    r0 = r0 + r2;
    r0 = r0 + r4;
    goto L_8568;

L_8558:
    r1 = rd32(F + 4u) + rd32(r14 + 0x20u);
    r0 = rd32(r14 + 0x14u);
    ret = callA(0x8c081b74u, r4, r5, r6, r0, r1);
    r0 = ret + rd32(r14 + 0x1cu);

L_8568:
    r5 = r0;
    wr32(F + 0x10u, r0);
    r5 = r5 - 4u;
    r6 = 0x10u;
    r4 = rd32(F);
    (void)callB(0x8c094850u, r4, r5, r6);
    r2 = rd32(F);
    r1 = rd32(r2 + 8u);
    if (r1 != 0x20636572u) {
        goto L_85dc;
    }
    r0 = rd32(r14 + 0x1a0u);
    if (r0 == 0u) {
        goto L_859c;
    }
    wr32(F + 4u, rd32(r14 + 0x1a4u) + rd32(r14 + 0x194u) + 8u);
    r0 = 0x1a0u;
    wr32(r14 + 0x1a0u, r8);
    goto L_85b8;

L_859c:
    r4 = 0x190u + r14;
    r6 = 0x10u;
    r5 = rd32(F);
    (void)callB(0x8c094850u, r4, r5, r6);
    wr32(r14 + 0x1a0u, r10);
    wr32(r14 + 0x1a4u, rd32(F + 4u));
    wr32(F + 4u, rd32(F + 4u) + 0xcu);

L_85b8:
    r3 = rd32(F);
    r0 = 0x1acu;
    r2 = rd32(r3 + 8u);
    wr32(r14 + 0x1acu, r2);
    goto L_8662;

L_85dc:
    r4 = rd32(F);
    r4 = rd32(r4);
    r4 = r4 & 0xffu;
    if ((s32)r4 < (s32)r9) {
        goto L_864e;
    }
    if (r4 > 0x39u) {
        goto L_864e;
    }
    r2 = rd32(F);
    r3 = rd32(r2 + 4u);
    wr32(r13 + 4u, r3);
    r2 = rd32(r13);
    if (r2 == 0u) {
        r2 = rd32(F + 4u) + 4u;
        wr32(r13, r2);
    }
    r0 = 0x50u;
    r1 = rd32(r13 + 4u);
    r3 = rd32(r14 + 0x50u);
    if (r1 > r3) {
        r3 = rd32(r13 + 4u);
        wr32(r14 + 0x50u, r3);
    }
    r4 = rd32(F);
    r4 = rd32(r4);
    r0 = 0xd0u + r4;
    r2 = r4;
    r3 = r0;
    r0 = r0 << 2;
    r0 = r0 + r3;
    r2 = r2 >> 8;
    r0 = r0 << 1;
    r0 = r0 + r2;
    r2 = 0xd0u;
    r0 = r0 + r2;
    wr8(r13 + 8u, (u8)r0);
    r3 = rd32(F);
    r0 = 0x1acu;
    r1 = rd32(r3);
    wr32(r14 + 0x1acu, r1);
    r0 = 0x188u;
    r1 = rd32(r14 + 0x188u) + rd32(r13 + 4u);
    wr32(r14 + 0x188u, r1);
    r0 = (u32)rd8(r13 + 8u);
    r3 = rd32(F + 0x0cu);
    if (r0 == r3) {
        r3 = rd32(r14 + 0x18cu) + 1u;
        wr32(r14 + 0x18cu, r3);
    }
    goto L_8662;

L_864e:
    r1 = rd32(F);
    r0 = 0x1acu;
    r3 = rd32(r1 + 4u);
    wr32(r13 + 4u, r3);
    r2 = rd32(F + 4u) + 4u;
    wr32(r13, r2);
    r3 = rd32(F);
    r2 = rd32(r3);
    wr32(r14 + 0x1acu, r2);

L_8662:
    r0 = 0x1acu;
    r3 = 0x20636572u;
    r1 = rd32(r14 + 0x1acu);
    if (r1 == r3) {
        goto L_8530;
    }
    r4 = (u32)rd8(r14 + 0x1acu);
    if ((s32)r4 >= (s32)r9 && r4 <= 0x39u) {
        r2 = rd32(r14 + 0x44u) + 1u;
        wr32(r14 + 0x44u, r2);
    }

L_8686:
    r0 = 0x68u;
    r1 = rd32(r13);
    r3 = rd32(r14 + 0x20u);
    r2 = rd32(r14 + 0x68u);
    r1 = r1 + r3;
    if (r1 > r2) {
        goto L_88a8;
    }
    r0 = rd32(r14 + 0x10u);
    r4 = r0;
    if (r0 == 5u || r0 == 7u) {
        r4 = 0x16u;
    } else {
        r4 = r8;
    }
    r2 = rd32(r13);
    r0 = 0x68u;
    r3 = rd32(r14 + 0x20u);
    r1 = rd32(r13 + 4u);
    r2 = r2 + r3;
    r3 = rd32(r14 + 0x68u);
    r2 = r2 + r1;
    r3 = r3 - r4;
    if (r2 >= r3) {
        goto L_87fe;
    }
    /* 86d2 */
    r0 = rd32(r14 + 0x10u);
    r4 = r0;
    if (r0 != 5u && r0 != 7u) {
        goto L_8788;
    }
    /* 86e2 */
    r0 = 0x1acu;
    r4 = (u32)rd8(r14 + 0x1acu);
    if ((s32)r4 < (s32)r9 || r4 > 0x39u) {
        goto L_8770;
    }
    /* 86f2 */
    r3 = rd32(r14);
    r2 = 0xb8u;
    r0 = (u32)rd8(r13 + 8u);
    r2 = r3 + r2;
    r2 = rd32(r2);
    if (r0 != r2) {
        goto L_8740;
    }
    /* 8702 */
    r0 = 0x74u;
    r1 = rd32(r14 + 0x74u);
    if (r1 == 0u) {
        wr32(r14 + 0x74u, r10);
    }
    /* 870c */
    r1 = rd32(r14);
    r3 = rd32(r13);
    r1 = rd32(r1);
    r1 = r1 - r3;
    r3 = rd32(r14 + 0x74u);
    r3 = r3 - 1u;
    wr32(r14 + 0x74u, r3);
    r3 = r3 + 1u;
    r0 = r3;
    ret = callA(0x8c067d18u, r4, r5, r6, r0, r1);
    r4 = ret + r11;
    r4 = (r4 >> 11) << 11;
    r0 = 0x58u;
    r2 = rd32(r14 + 0x58u);
    if ((s32)r4 > (s32)r2) {
        wr32(r14 + 0x58u, r4);
    }

L_8740:
    r0 = (u32)rd8(r13 + 9u) | 1u;
    wr8(r13 + 9u, (u8)r0);
    r3 = rd32(F + 8u);
    if (r3 != 0u) {
        r2 = rd32(r13);
        r3 = rd32(r14 + 0x20u);
        r1 = rd32(F + 8u);
        r2 = r2 + r3;
        if (r2 >= r1) {
            wr8(r13 + 9u, (u8)((u32)rd8(r13 + 9u) | 4u));
        }
    }
    /* 875e */
    r3 = rd32(r14 + 0x48u) + 1u;
    wr32(r14 + 0x48u, r3);
    r2 = rd32(r13);
    wr32(F + 0x18u, r2);
    r3 = rd32(r13 + 4u);
    wr32(F + 0x1cu, r3);
    goto L_8898;

L_8770:
    r1 = rd32(r13);
    wr32(F + 0x18u, r1);
    r3 = rd32(r13 + 4u);
    wr32(F + 0x1cu, r3);
    wr32(r13 + 4u, r8);
    wr32(r13, r8);
    r13 = r13 - 12u;
    goto L_8898;

L_8788:
    r3 = rd32(r14);
    r2 = 0xb8u;
    r2 = r3 + r2;
    r2 = rd32(r2);
    r0 = (u32)rd8(r13 + 8u);
    if (r0 != r2) {
        goto L_87d6;
    }
    /* 8798 */
    r0 = 0x74u;
    r1 = rd32(r14 + 0x74u);
    if (r1 == 0u) {
        wr32(r14 + 0x74u, r10);
    }
    r1 = rd32(r14);
    r3 = rd32(r13);
    r1 = rd32(r1);
    r1 = r1 - r3;
    r3 = rd32(r14 + 0x74u);
    r3 = r3 - 1u;
    wr32(r14 + 0x74u, r3);
    r3 = r3 + 1u;
    r0 = r3;
    ret = callA(0x8c067d18u, r4, r5, r6, r0, r1);
    r4 = ret + r11;
    r4 = (r4 >> 11) << 11;
    r0 = 0x58u;
    r2 = rd32(r14 + 0x58u);
    if ((s32)r4 > (s32)r2) {
        wr32(r14 + 0x58u, r4);
    }

L_87d6:
    wr8(r13 + 9u, (u8)((u32)rd8(r13 + 9u) | 1u));
    r3 = rd32(F + 8u);
    if (r3 != 0u) {
        r2 = rd32(r13);
        r3 = rd32(r14 + 0x20u);
        r1 = rd32(F + 8u);
        r2 = r2 + r3;
        if (r2 >= r1) {
            wr8(r13 + 9u, (u8)((u32)rd8(r13 + 9u) | 4u));
        }
    }
    /* 87f4 */
    r3 = rd32(r14 + 0x48u) + 1u;
    wr32(r14 + 0x48u, r3);
    goto L_8898;

L_87fe:
    r1 = rd32(r13) + rd32(r14 + 0x20u);
    r4 = rd32(r14 + 0x14u);
    r0 = r4;
    ret = callA(0x8c081b74u, r4, r5, r6, r0, r1);
    r0 = ret + rd32(r13 + 4u);
    if (r0 < r4) {
        goto L_8848;
    }
    /* 8818 */
    r6 = rd32(r13);
    r5 = rd32(r14 + 0x20u);
    r4 = rd32(r14 + 0x14u);
    r1 = r6 + r5;
    r0 = r4;
    ret = callA(0x8c081b74u, r4, r5, r6, r0, r1);
    r0 = ret + rd32(r14 + 0x68u);
    r0 = r0 - r6;
    r0 = r0 - r5;
    if (r0 >= r4) {
        wr32(r14 + 0x60u, rd32(r14 + 0x60u) + rd32(r14 + 0x14u));
    }
    goto L_88a8;

L_8848:
    r0 = rd32(F + 8u);
    if (r0 == 0u) {
        goto L_88a8;
    }
    r1 = rd32(r13) + rd32(r14 + 0x20u);
    r2 = rd32(F + 8u);
    if (r1 < r2) {
        goto L_88a8;
    }
    /* 885a */
    r0 = 0x68u;
    r1 = rd32(r13);
    wr32(F + 0x0cu, r1);
    r6 = rd32(r14 + 0x68u);
    r3 = rd32(r14 + 0x20u);
    r6 = r6 - r1;
    wr32(F, r3);
    r6 = r6 - r3;
    r1 = rd32(F + 0x0cu) + r3;
    r0 = rd32(r14 + 0x14u);
    wr32(F + 4u, r0);
    ret = callA(0x8c081b74u, r4, r5, r6, r0, r1);
    r8 = rd32(r14 + 0x1cu);
    r5 = rd32(F + 4u);
    r8 = r8 + ret;
    r5 = r5 + r8;
    r4 = r8;
    (void)callB(0x8c08ed94u, r4, r5, r6);
    goto L_88a8;

L_88a8:
    r3 = rd32(r14 + 0x44u);
    r2 = rd32(r14 + 0x48u);
    if ((s32)r2 < (s32)r3) {
        goto L_890c;
    }
    r0 = rd32(r14 + 0x10u);
    r4 = r0;
    if (r0 != 5u) {
        r0 = r4;
        if (r0 != 7u) {
            goto L_88d8;
        }
    }
    r4 = (u32)rd8(r14 + 0x1acu);
    if ((s32)r4 < 0x30 || r4 > 0x39u) {
        goto L_890c;
    }
    return 0;

L_88d8:
    r0 = rd32(r14 + 0x10u);
    if (r0 != 1u) {
        return 0;
    }
    r5 = rd32(r14);
    r6 = 0;
    wr32(F + 0x0cu, r5);
    r3 = rd32(r14 + 0x38u);
    r5 = rd32(r5 + 0xc4u);
    r3 = rd32(r3);
    r4 = rd32(F + 0x0cu);
    r5 = r5 + r3;
    r5 = (r5 >> 11) << 11;
    r4 = rd32(r4 + 0x6cu);
    (void)callB(0x8c09733au, r4, r5, r6);
    wr32(r14 + 0x17cu, r10);
    return 0;

L_890c:
    r0 = rd32(r14 + 0x10u);
    r4 = r0;
    if (r0 != 5u) {
        r0 = r4;
        if (r0 != 7u) {
            goto L_894e;
        }
    }
    r0 = 0x18cu;
    r3 = 0;
    r2 = rd32(r14 + 0x18cu);
    if (r2 == 0u) {
        goto L_8946;
    }
    r0 = 0x188u;
    r1 = rd32(r14 + 0x188u);
    r0 = 0x18cu;
    r0 = rd32(r14 + 0x18cu);
    ret = callA(0x8c067d18u, r4, r5, r6, r0, r1);
    r0 = ret + r11;
    r0 = (r0 >> 11) << 11;
    wr32(r14 + 0x54u, r0);

L_8946:
    r3 = rd32(r14 + 0x54u);
    wr32(r14 + 0x58u, r3);

L_894e:
    r0 = 0x68u;
    r4 = rd32(r14 + 0x14u);
    r3 = rd32(r14 + 0x68u);
    r0 = 0x64u;
    r2 = rd32(r14 + 0x64u);
    r0 = 0x60u;
    r4 = r4 - r3;
    r3 = rd32(r14 + 0x60u);
    r4 = r4 + r2;
    r2 = rd32(r14 + 0x18u);
    r3 = r3 + r4;
    if (r3 > r2) {
        r4 = rd32(r14 + 0x18u);
        r3 = rd32(r14 + 0x60u);
        r4 = r4 - r3;
    }
    if ((s32)r4 > (s32)r12) {
        r13 = r12;
    } else {
        r4 = (u32)(((s32)r4) >> 11);
        r13 = r4 << 11;
    }
    if ((s32)r13 > (s32)r12) {
        r13 = r12;
    }
    if (!((s32)r13 > 0)) {
        goto L_89e6;
    }
    r2 = rd32(r14 + 0x60u) + r13;
    r3 = rd32(r14 + 0x18u);
    if (r2 > r3) {
        return 0xffffff9du;
    }
    r0 = rd32(r14 + 0x10u);
    r4 = r0;
    if (r0 != 6u) {
        r0 = r4;
        if (r0 != 7u) {
            goto L_89c4;
        }
    }
    r4 = rd32(r14);
    r4 = rd32(r4 + 0x6cu);
    (void)callB(0x8c097114u, r4, 1u, 0u);

L_89c4:
    r0 = 0x60u;
    r5 = rd32(r14 + 0x1cu);
    r3 = rd32(r14 + 0x60u);
    r6 = r13;
    r4 = rd32(r14);
    r5 = r5 + r3;
    r4 = rd32(r4 + 0x6cu);
    ret = callB(0x8c097186u, r4, r5, r6);
    r13 = ret;
    if ((s32)r13 >= 0) {
        goto L_89e6;
    }
    return r13;

L_89e6:
    wr32(r14 + 0x180u, r13);
    return r13;
}
