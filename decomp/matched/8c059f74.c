#include "tc_rt.h"

static TcArgs mk_args(u32 sp, u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs a;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = 0.0f;
    a.fr[1] = 0.0f;
    a.fr[2] = 0.0f;
    a.fr[3] = 0.0f;
    a.fr[4] = 0.0f;
    a.fr[5] = 0.0f;
    a.fr[6] = 0.0f;
    a.fr[7] = 0.0f;
    a.s[0] = rd32(sp);
    a.s[1] = rd32(sp + 4u);
    a.s[2] = rd32(sp + 8u);
    a.s[3] = rd32(sp + 12u);
    a.s[4] = rd32(sp + 16u);
    a.s[5] = rd32(sp + 20u);
    a.s[6] = rd32(sp + 24u);
    a.s[7] = rd32(sp + 28u);
    a.rlo[0] = 0u;
    a.rlo[1] = 0u;
    a.rlo[2] = 0u;
    a.rlo[3] = 0u;
    return a;
}

static u32 call4(u32 target, u32 sp, u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs a = mk_args(sp, r4, r5, r6, r7);
    return tc_call(target, &a);
}

s32 fn_8c059f74(s32 param_1, u32 param_2, u32 param_3, s32 param_4, u32 param_5, u32 param_6, u32 param_7, u32 param_8, u32 param_9, s32 param_10, s32 param_11)
{
    TcArgs a;
    u32 r0, r1, r2, r3, r4, r5, r6, r7;
    u32 r8, r9, r10, r11, r12, r13;
    u32 r15;
    u32 ret;
    f32 fr1, fr2, fr3;

    r15 = 0x8cffe000u;
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r4 = (u32)param_1;
    r5 = param_2;
    r6 = param_3;
    r7 = (u32)param_4;
    r0 = 0u;
    r1 = 0u;
    r2 = 0u;
    r3 = 0u;
    fr1 = 0.0f;
    fr2 = 0.0f;
    fr3 = 0.0f;

    /* prologue: push r13..r8, PR (PR value is not visible here; stored as 0) */
    r15 -= 4; wr32(r15, r13);
    r15 -= 4; wr32(r15, r12);
    r15 -= 4; wr32(r15, r11);
    r15 -= 4; wr32(r15, r10);
    r15 -= 4; wr32(r15, r9);
    r15 -= 4; wr32(r15, r8);
    r15 -= 4; wr32(r15, 0u);
    r15 -= 0x20;

    wr32(r15, r5);
    r12 = r4;
    wr32(r15 + 0x1cu, r6);
    wr32(r15 + 0x10u, r7);
    r9 = param_7;
    r3 = (u32)param_10;
    wr32(r15 + 8u, r3);

    ret = call4(0x8c0591c8u, r15, 0u, 0u, 0u, 0u);
    r13 = ret;
    if (r13 == 0u) {
        return 0;
    }

    r5 = param_9;
    r2 = 0x10u;
    r6 = 0xffu;
    r9 |= r2;
    call4(0x8c068370u, r15, r13, r5, r6, r7);

    r6 = 0x400u;
    r2 = 0u;
    r5 = 0x8c0fcf0cu;
    r7 = r2;
    r6 = r6 + r13;
    r15 -= 4; wr32(r15, r2);
    call4(0x8c04cc28u, r15, r13, r5, r6, r7);
    r15 += 4;

    r0 = call4(0x8c04ca3cu, r15, r13, 0u, 0u, 0u);
    r1 = r0;
    r0 = r13 + 0x300u;
    a = mk_args(r15, r13, r5, r6, r7);
    a.rlo[0] = r0;
    a.rlo[1] = r1;
    tc_call(0x8c067e88u, &a);

    r0 = 0x5a0u;
    r2 = rd32(r15);
    r11 = 0x8c068320u;
    r4 = r13 + 0x400u;
    wr32(r13 + r0, r2);
    r0 = call4(r11, r15, r4, 0u, 0u, 0u);
    if (!(r0 > 2u)) {
        goto L_8c05a016;
    }

    /* LAB_8c059fea */
    r0 = r13 + 0x400u;
    wr32(r15, r0);
    r15 -= 4; wr32(r15, r0);
    r4 = rd32(r15 + 4u);
    r0 = call4(r11, r15, r4, 0u, 0u, 0u);
    r3 = rd32(r15);
    r15 += 4;
    r0 = r0 + r3;
    r0 = r0 - 1u;
    if ((s32)(s8)rd8(r0) != 0x5c) {
        goto L_8c05a016;
    }

    /* LAB_8c05a002 */
    r2 = r13 + 0x400u;
    wr32(r15, r2);
    r15 -= 4; wr32(r15, r2);
    r4 = rd32(r15 + 4u);
    r0 = call4(r11, r15, r4, 0u, 0u, 0u);
    r3 = rd32(r15);
    r15 += 4;
    r2 = 0u;
    r0 = r0 + r3;
    r0 = r0 - 1u;
    wr8(r0, 0);

L_8c05a016:
    r1 = 0x8c0a758cu;
    r3 = rd32(r1);
    if (r3 != 0u) {
        goto L_8c05a034;
    }

    /* LAB_8c05a01e */
    r6 = 0x400u;
    r3 = 0u;
    r5 = 0x8c0fcf0cu;
    r7 = r3;
    r6 = r6 + r13;
    r15 -= 4; wr32(r15, r3);
    wr32(r15 + 4u, r6);
    r4 = r6;
    call4(0x8c04ce18u, r15, r4, r5, r6, r7);
    r15 += 4;

L_8c05a034:
    call4(0x8c05926au, r15, r13, 0u, 0u, 0u);
    r0 = 0x48u;
    r1 = param_8;
    a = mk_args(r15, r13, r5, r6, r7);
    a.rlo[0] = r13 + 0x200u;
    a.rlo[1] = r1;
    tc_call(0x8c067e88u, &a);

    r2 = 0x1002u;
    r11 = 1u;
    r3 = 0x8c0a09c4u;
    r7 = r11;
    r8 = 0xffffff57u;
    r6 = 3u;
    r10 = 0xff7b7bdbu;
    r4 = r12;
    r0 = 0x550u;
    r5 = 0x70000010u;
    wr32(r13 + r0, r12);
    r0 = r0 + 0x4cu;
    wr32(r13 + r0, r9);
    wr32(r15 + 4u, r3);
    wr32(r15, r2);
    r15 -= 4; wr32(r15, r8);
    r15 -= 4; wr32(r15, r10);
    r3 = rd32(r15 + 0xcu);
    r15 -= 4; wr32(r15, r3);
    r2 = rd32(r15 + 0xcu);
    r3 = 0x8c07989cu;
    r15 -= 4; wr32(r15, r2);
    r15 -= 4; wr32(r15, r7);
    r15 -= 4; wr32(r15, r6);
    r6 = 0u;
    sh4_set_r(8, r8);
    call4(0x8c07989cu, r15, r4, r5, r6, r7);

    r2 = 0x100u;
    r3 = r13;
    r7 = r11;
    r6 = 0x1du;
    wr32(r15 + 0x24u, r2);
    r4 = r12;
    r2 = 0x80000100u;
    wr32(r15 + 0x1cu, r3);
    wr32(r15 + 0x18u, r2);
    r15 -= 4; wr32(r15, r8);
    r15 -= 4; wr32(r15, r10);
    r3 = rd32(r15 + 0x2cu);
    r5 = 0x7000000cu;
    r15 -= 4; wr32(r15, r3);
    r2 = rd32(r15 + 0x28u);
    r15 -= 4; wr32(r15, r2);
    r3 = rd32(r15 + 0x28u);
    r15 -= 4; wr32(r15, r3);
    r3 = 0x8c07a0b0u;
    r15 -= 4; wr32(r15, r7);
    r15 -= 4; wr32(r15, r6);
    r6 = 3u;
    call4(0x8c07a0b0u, r15, r4, r5, r6, r7);
    r6 = 3u;
    r3 = 0x20001042u;
    r2 = 0x8c0a09ccu;
    r7 = r11;
    r5 = 0x70000011u;
    wr32(r15 + 0x38u, r2);
    wr32(r15 + 0x34u, r3);

    /* LAB_8c05a114 */
    r15 -= 4; wr32(r15, r8);
    r0 = 0x40u;
    r15 -= 4; wr32(r15, r10);
    r4 = r12;
    r3 = rd32(r15 + 0x40u);
    r0 = 0x40u;
    r15 -= 4; wr32(r15, r3);
    r2 = rd32(r15 + 0x40u);
    r3 = 0x8c07989cu;
    r15 -= 4; wr32(r15, r2);
    r15 -= 4; wr32(r15, r7);
    r7 = 2u;
    r15 -= 4; wr32(r15, r6);
    r6 = 0u;
    sh4_set_r(8, r8);
    call4(0x8c07989cu, r15, r4, r5, r6, r7);
    r15 += 0x4c;

    r2 = 0x80u;
    r4 = 0x7000000du;
    r5 = 0x1cu;
    if ((r9 & r2) == 0u) {
        goto L_8c05a178;
    }

    /* LAB_8c05a13e */
    r1 = r13 + 0x200u;
    wr32(r15 + 4u, r1);
    wr32(r15, r11);
    r2 = rd32(r15 + 8u);
    r7 = 2u;
    if (r2 == 0u) {
        r3 = 0u;
    } else {
        r3 = r11;
    }
    r15 -= 4; wr32(r15, r8);
    r6 = r5;
    r15 -= 4; wr32(r15, r10);
    r6 = r6 - r3;
    r3 = rd32(r15 + 0xcu);
    r5 = r4;
    r4 = r12;
    r15 -= 4; wr32(r15, r3);
    r15 -= 4; wr32(r15, r7);
    r7 = 2u;
    r3 = rd32(r15 + 0x10u);
    r15 -= 4; wr32(r15, r3);
    r3 = 0x8c07989cu;
    r15 -= 4; wr32(r15, r6);
    r6 = 3u;
    sh4_set_r(8, r8);
    call4(0x8c07989cu, r15, r4, r5, r6, r7);
    r15 += 0x18;
    goto L_8c05a1cc;

L_8c05a178:
    r2 = r13 + 0x200u;
    r3 = 0x100u;
    wr32(r15 + 0xcu, r3);
    wr32(r15 + 4u, r2);
    r3 = 0x80000000u;
    wr32(r15, r3);
    r2 = rd32(r15 + 8u);
    r7 = r11;
    if (r2 == 0u) {
        r3 = 0u;
    } else {
        r3 = r11;
    }
    r15 -= 4; wr32(r15, r8);
    r6 = r5;
    r15 -= 4; wr32(r15, r10);
    r6 = r6 - r3;
    r3 = rd32(r15 + 0x14u);
    r5 = r4;
    r4 = r12;
    r15 -= 4; wr32(r15, r3);
    r2 = rd32(r15 + 0x10u);
    r15 -= 4; wr32(r15, r2);
    r3 = rd32(r15 + 0x10u);
    r15 -= 4; wr32(r15, r3);
    r15 -= 4; wr32(r15, r7);
    r7 = 2u;
    r3 = 0x8c07a0b0u;
    r15 -= 4; wr32(r15, r6);
    r6 = 3u;
    call4(0x8c07a0b0u, r15, r4, r5, r6, r7);
    r15 += 0x1c;

L_8c05a1cc:
    r2 = 0x10u & r9;
    wr32(r15, r2);
    r3 = rd32(r15 + 8u);
    if (r3 == 0u) {
        goto L_8c05a208;
    }

    /* LAB_8c05a1da */
    r1 = 0x8c0a0970u;
    r3 = 0x84800020u;
    wr32(r15 + 0xcu, r1);
    r6 = r11;
    wr32(r15 + 4u, r3);
    r7 = r11;
    r15 -= 4; wr32(r15, r8);
    r7 = 2u;
    r15 -= 4; wr32(r15, r10);
    r4 = r12;
    r3 = rd32(r15 + 0x14u);
    r5 = 0x7000000bu;
    r15 -= 4; wr32(r15, r3);
    r2 = rd32(r15 + 0x10u);
    r3 = 0x8c07989cu;
    r15 -= 4; wr32(r15, r2);
    r15 -= 4; wr32(r15, r6);
    r15 -= 4; wr32(r15, r6);
    r6 = 0x1eu;
    sh4_set_r(8, r8);
    call4(0x8c07989cu, r15, r4, r5, r6, r7);
    r15 += 0x18;

L_8c05a208:
    r2 = 0x8u & r9;
    r4 = 0x14u;
    wr32(r15 + 4u, r2);
    if (r2 != 0u) {
        r1 = rd32(r15);
        r4 = 0x16u;
        if (r1 != 0u) {
            r4 = 0x17u;
        }
    }

    /* LAB_8c05a21e */
    r3 = 0xff0000ffu;
    r0 = 0x54u;
    r1 = r13 + 0x400u;
    r6 = 0u;
    r15 -= 4; wr32(r15, r3);
    r15 -= 4; wr32(r15, r10);
    r15 -= 4; wr32(r15, r4);
    r2 = rd32(r15 + 0x54u);
    r0 = 0x12u;
    r5 = 0x70000008u;
    r15 -= 4; wr32(r15, r2);
    r2 = 0x80114000u;
    r15 -= 4; wr32(r15, r1);
    r15 -= 4; wr32(r15, r2);
    r2 = 0x10u;
    r1 = rd32(r15 + 0x28u);
    r3 = 0x8c07656cu;
    r0 = r0 - r1;
    wr32(r15 + 0x24u, r0);
    r15 -= 4; wr32(r15, r0);
    r15 -= 4; wr32(r15, r2);
    r7 = rd32(r15 + 0x30u);
    r4 = r12;
    ret = call4(0x8c07656cu, r15, r4, r5, r6, r7);
    r0 = ret;
    wr32(r13 + 0x560u, r0);
    r0 = 0x560u;
    r3 = rd32(r13 + r0);
    r15 += 0x20;
    if (r3 == 0u) {
        goto L_8c05a690;
    }

    /* LAB_8c05a264 */
    call4(0x8c077a96u, r15, r12, 0x70000008u, r13, r7);
    fr3 = 1.0f;
    fr3 = fr3 + fr3;
    r0 = 0x570u;
    r3 = 0x10u;
    r1 = 0x8c0a09b4u;
    wr32(r13 + r0, r3);
    r0 = r0 + 4u;
    wrf32(r13 + r0, fr3);
    r0 = 0x57cu;
    r3 = rd32(r15 + 0x10u);
    r4 = 0x500u;
    wr32(r13 + r0, r3);
    r0 = r0 - 0x1cu;
    r2 = rd32(r13 + r0);
    r0 = 0x200u;
    r3 = rd32(r2 + r0);
    r15 -= 4; wr32(r15, r3);
    r15 -= 4; wr32(r15, r1);
    r4 = r4 + r13;
    call4(0x8c06829cu, r15, r4, 0u, 0u, 0u);
    r15 += 8;
    r5 = 0x300u + r13;
    r0 = 0x560u;
    r4 = rd32(r13 + r0);
    call4(0x8c07612cu, r15, r4, r5, 0u, 0u);
    r0 = 0x560u;
    r1 = 0x230u;
    r0 = rd32(r13 + r0);
    r0 = rd32(r0 + r1);
    r0 = rd32(r0 + 0x10u);
    if (r0 == 0xffffffffu) {
        /* LAB_8c05a2b4 */
        call4(0x8c07607cu, r15, rd32(r13 + 0x560u), 0u, 0u, 0u);
        r0 = call4(0x8c07647cu, r15, rd32(r13 + 0x560u), 0u, 0u, 0u);
        r1 = r0;
        r0 = r13 + 0x300u;
        a = mk_args(r15, r13, r5, r6, r7);
        a.rlo[0] = r0;
        a.rlo[1] = r1;
        tc_call(0x8c067e88u, &a);
        call4(0x8c05926au, r15, r13, 0u, 0u, 0u);
    }

    /* LAB_8c05a2d6 */
    if (rd32(r15 + 4u) != 0u) {
        goto L_8c05a388;
    }

    /* LAB_8c05a2dc */
    r3 = rd32(r15);
    r4 = 0x12u;
    if (r3 != 0u) {
        r4 = 0x13u;
    }

    /* LAB_8c05a33e */
    r3 = 0x20u;
    if ((r9 & r3) != 0u) {
        r1 = 0x20u;
        r4 = r4 | r1;
    }

    /* LAB_8c05a348 */
    r3 = 0xff0000ffu;
    r0 = 0x54u;
    r1 = 0x400u + r13;
    r15 -= 4; wr32(r15, r3);
    r15 -= 4; wr32(r15, r10);
    r15 -= 4; wr32(r15, r4);
    r2 = rd32(r15 + 0x54u);
    r5 = 0x70000009u;
    r15 -= 4; wr32(r15, r2);
    r2 = 0x80104000u;
    r15 -= 4; wr32(r15, r1);
    r15 -= 4; wr32(r15, r2);
    r1 = rd32(r15 + 0x24u);
    r3 = 0x8c07656cu;
    r15 -= 4; wr32(r15, r1);
    r1 = 0x10u;
    r15 -= 4; wr32(r15, r1);
    r6 = r1;
    r7 = rd32(r15 + 0x30u);
    r4 = r12;
    ret = call4(0x8c07656cu, r15, r4, r5, r6, r7);
    r0 = ret;
    wr32(r13 + 0x564u, r0);
    r0 = 0x564u;
    r3 = rd32(r13 + r0);
    r15 += 0x20;
    if (r3 == 0u) {
        goto L_8c05a690;
    }

L_8c05a388:
    r2 = 0x500u + r13;
    r3 = 3u;
    r7 = r11;
    r5 = 0x7000000fu;
    wr32(r15 + 4u, r2);
    r4 = r12;
    r6 = 0x20u;
    wr32(r15, r3);
    r15 -= 4; wr32(r15, r8);
    r15 -= 4; wr32(r15, r10);
    r3 = rd32(r15 + 0xcu);
    r15 -= 4; wr32(r15, r3);
    r2 = rd32(r15 + 0xcu);
    r3 = 0x8c07989cu;
    r15 -= 4; wr32(r15, r2);
    r15 -= 4; wr32(r15, r7);
    r7 = 0x12u;
    r15 -= 4; wr32(r15, r6);
    r6 = 0u;
    sh4_set_r(8, r8);
    call4(0x8c07989cu, r15, r4, r5, r6, r7);
    r2 = 0x40u;
    r15 += 0x18;
    if ((r9 & 0x40u) != 0u) {
        goto L_8c05a3f6;
    }

    /* LAB_8c05a3ba */
    r0 = 0x560u;
    r6 = 0x20u;
    r3 = 0x21cu;
    r7 = r11;
    r2 = rd32(r13 + r0);
    r4 = r12;
    r1 = 0x20000000u;
    r3 = r3 + r2;
    r2 = 0x8c0a09d4u;
    wr32(r15 + 0x14u, r3);
    wr32(r15 + 0xcu, r2);
    wr32(r15 + 4u, r1);
    wr32(r15, r11);
    r15 -= 4; wr32(r15, r8);
    r15 -= 4; wr32(r15, r10);
    r15 -= 4; wr32(r15, r6);
    r15 -= 4; wr32(r15, r3);
    r2 = rd32(r15 + 0x1cu);
    r5 = 0x7000000eu;
    r15 -= 4; wr32(r15, r2);
    r1 = rd32(r15 + 0x18u);
    r15 -= 4; wr32(r15, r1);
    r2 = rd32(r15 + 0x18u);
    r15 -= 4; wr32(r15, r2);
    r15 -= 4; wr32(r15, r7);
    r7 = 2u;
    r2 = 0x8c07a0f8u;
    r6 = 0x1fu;
    sh4_set_r(8, r8);
    call4(0x8c07a0f8u, r15, r4, r5, r6, r7);
    r15 += 0x20;

L_8c05a3f6:
    r3 = 0x100u;
    if ((r9 & r3) == 0u) {
        goto L_8c05a456;
    }

    /* LAB_8c05a3fc */
    r3 = rd32(r15 + 8u);
    r4 = 0x1eu;
    if (r3 != 0u) {
        r4 = 0x1du;
    }
    if ((r9 & 0x40u) == 0u) {
        r4 = r4 - 1u;
    }

    /* LAB_8c05a40e */
    r3 = 0x8c0a758cu;
    r6 = r4;
    r2 = 0x8c0a09d8u;
    r4 = r12;
    wr32(r15 + 0x18u, r11);
    r7 = 2u;
    wr32(r15 + 0x14u, r3);
    r3 = 0x20000040u;
    wr32(r15 + 0xcu, r2);
    wr32(r15 + 4u, r3);
    wr32(r15, r11);
    r15 -= 4; wr32(r15, r8);
    r15 -= 4; wr32(r15, r10);
    r3 = rd32(r15 + 0x20u);
    r15 -= 4; wr32(r15, r3);
    r2 = rd32(r15 + 0x20u);
    r15 -= 4; wr32(r15, r2);
    r3 = rd32(r15 + 0x1cu);
    r15 -= 4; wr32(r15, r3);
    r2 = rd32(r15 + 0x18u);
    r15 -= 4; wr32(r15, r2);
    r3 = rd32(r15 + 0x18u);
    r15 -= 4; wr32(r15, r3);
    r5 = 0x70000012u;
    r15 -= 4; wr32(r15, r7);
    sh4_set_r(8, r8);
    call4(0x8c07a0f8u, r15, r12, r5, r6, r7);
    r15 += 0x20;
    r6 = 0xffu;
    r3 = 0x8c068370u;
    r4 = r6;
    r5 = rd32(r15 + 0x4cu);
    r4 = r4 + 1u;
    r4 = r4 + r13;
    call4(0x8c068370u, r15, r4, r5, r6, r7);

L_8c05a456:
    r2 = rd32(r15 + 8u);
    r9 = 0x8c0fc430u;
    if (r2 == 0u) {
        goto L_8c05a5ca;
    }

    /* LAB_8c05a462 / LAB_8c05a4bc */
    wr32(r15, 0x80010001u);
    r2 = 0xffcfcf27u;
    r5 = 0x1bu;
    r6 = 3u;
    r3 = 0xff000080u;
    r15 -= 4; wr32(r15, r2);
    r1 = 0x8c0a0970u;
    r15 -= 4; wr32(r15, r3);
    r0 = 0x554u;
    r7 = 0x8000u;
    r15 -= 4; wr32(r15, r1);
    r4 = rd32(r13 + r0);
    call4(0x8c07a718u, r15, r4, r5, r6, r7);
    r15 += 0xc;
    r3 = (u32)param_11;
    if ((s32)r3 > 4) {
        wr32(r15, 0x80110001u);
    }

    /* LAB_8c05a4e8 */
    r3 = 3u;
    r7 = 0x8c0a0970u;
    r2 = 0x1bu;
    r5 = 0x7000000au;
    r6 = (u32)param_11;
    wr32(r15 + 4u, r3);
    wr32(r15 + 0xcu, r2);
    r0 = 0x554u;
    r4 = rd32(r13 + r0);
    r15 -= 4; wr32(r15, r8);
    r15 -= 4; wr32(r15, r10);
    r15 -= 4; wr32(r15, r6);
    r3 = rd32(r15 + 0x14u);
    r15 -= 4; wr32(r15, r3);
    r15 -= 4; wr32(r15, r7);
    r7 = 0u;
    r3 = rd32(r15 + 0x14u);
    r15 -= 4; wr32(r15, r3);
    r2 = rd32(r15 + 0x1cu);
    r15 -= 4; wr32(r15, r2);
    r3 = rd32(r15 + 0x28u);
    r15 -= 4; wr32(r15, r3);
    r6 = r7;
    ret = call4(0x8c076ddau, r15, r4, r5, r6, r7);
    r15 += 0x20;
    r2 = ret;
    wr32(r15 + 0x14u, r2);
    r0 = 0x568u;
    wr32(r13 + r0, r2);
    r3 = rd32(r13 + r0);
    if (r3 == 0u) {
        goto L_8c05a690;
    }

    /* LAB_8c05a530 */
    r0 = 0x554u;
    r6 = r13;
    r5 = 0x7000000au;
    call4(0x8c077a96u, r15, rd32(r13 + r0), r5, r6, r7);
    r0 = 0x554u;
    r5 = 0x7000000au;
    r6 = 0x1000u;
    ret = call4(0x8c0770b8u, r15, rd32(r13 + r0), r5, r6, r7);
    r1 = 0x56cu + r13;
    wr32(r1, ret);
    r0 = 0x56cu;
    r3 = rd32(r13 + r0);
    if (r3 == 0u) {
        goto L_8c05a690;
    }

    /* LAB_8c05a55a */
    fr3 = 1.0f;
    fr3 = fr3 + fr3;
    r3 = 0x8c0fcdfcu;
    r0 = 4u;
    fr1 = rdf32(r9 + r0);
    r6 = 3u;
    fr2 = rdf32(r3);
    r5 = r6;
    r2 = 0x8c0fcdf8u;
    fr2 = fr2 * fr3;
    r0 = 0x554u;
    fr1 = fr1 / fr2;
    r3 = (u32)sh4_ftrc(fr1);
    r15 -= 4; wr32(r15, r3);
    fr2 = rdf32(r2);
    r3 = 0x8c07c83au;
    fr2 = fr2 * fr3;
    fr3 = rdf32(r9);
    fr3 = fr3 / fr2;
    r7 = (u32)sh4_ftrc(fr3);
    call4(0x8c07c83au, r15, rd32(r13 + 0x554u), r5, r6, r7);
    r15 += 4;
    r0 = 0x554u;
    r4 = 0x8c059656u;
    r5 = rd32(r13 + r0);
    r0 = 0x78u;
    wr32(r5 + r0, r4);
    call4(0x8c059604u, r15, r13, 0u, 0u, 0u);
    r2 = 0x8c1128c8u;
    r0 = 0x554u;
    r3 = rd32(r2);
    r10 = rd32(r13 + r0);
    if (r10 == r3) {
        call4(0x8c077da8u, r15, 0u, 0u, 0u, 0u);
    }

    /* LAB_8c05a5ac */
    r0 = 0x5cu;
    r3 = 0x400u;
    r2 = rd32(r10 + r0);
    r4 = 0x8c059684u;
    r2 = r2 | r3;
    r1 = 0x8c1128ccu;
    wr32(r10 + r0, r2);
    r0 = 0x554u;
    wr32(r1, r11);
    r5 = rd32(r13 + r0);
    r0 = 0x7cu;
    wr32(r5 + r0, r4);
    r3 = rd32(r15 + 8u);
    r0 = 0x5a4u;
    wr32(r13 + r0, r3);

L_8c05a5ca:
    fr3 = 1.0f;
    fr3 = fr3 + fr3;
    r2 = 0x8c0fcdfcu;
    r0 = 4u;
    fr1 = rdf32(r9 + r0);
    r5 = 6u;
    fr2 = rdf32(r2);
    r2 = r2 - 4u;
    r6 = 0xau;
    fr2 = fr2 * fr3;
    fr1 = fr1 / fr2;
    r3 = (u32)sh4_ftrc(fr1);
    r15 -= 4; wr32(r15, r3);
    fr2 = rdf32(r2);
    r3 = 0x8c07c83au;
    fr2 = fr2 * fr3;
    fr3 = rdf32(r9);
    fr3 = fr3 / fr2;
    r7 = (u32)sh4_ftrc(fr3);
    call4(0x8c07c83au, r15, r12, r5, r6, r7);
    r5 = 0x8c05959cu;
    r6 = 0x8c0a09c0u;
    r4 = r12;

    /* LAB_8c05a65c */
    call4(0x8c07c836u, r15, 0u, 0u, 0u, 0u);
    call4(0x8c059440u, r15, r13, 0u, 0u, 0u);
    r2 = param_6;
    r15 -= 4; wr32(r15, r2);
    r5 = rd32(r15 + 0x24u);
    r6 = rd32(r15 + 0x18u);
    r7 = param_5;
    call4(0x8c059c90u, r15, r12, r5, r6, r7);
    r15 += 8;
    call4(0x8c076ac2u, r15, r12, 0x70000008u, 0u, 0u);
    r0 = 0x60u;
    r3 = rd32(r12 + r0);
    r3 = r3 | r11;
    wr32(r12 + r0, r3);
    return (s32)r13;

L_8c05a690:
    if (r13 == 0u) {
        return 0;
    }
    r0 = 0x554u;
    r3 = rd32(r13 + r0);
    if (r3 != 0u) {
        call4(0x8c04f102u, r15, rd32(r13 + r0), 0u, 0u, 0u);
    }
    call4(0x8c04f102u, r15, r13, 0u, 0u, 0u);
    return 0;
}
