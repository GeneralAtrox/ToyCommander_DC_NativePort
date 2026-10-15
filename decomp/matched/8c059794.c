#include "tc_rt.h"

/* Callee that takes its inputs in r4..r7 only. Returns the callee's r0. */
static u32 call_int4(u32 target, u32 a0, u32 a1, u32 a2, u32 a3)
{
    TcArgs args = {0};

    args.r[0] = a0;
    args.r[1] = a1;
    args.r[2] = a2;
    args.r[3] = a3;
    return tc_call(target, &args);
}

/* fn_8c067e88 takes its inputs in r0 and r1 (SHC helper). */
static void call_8c067e88(u32 r0_in, u32 r1_in)
{
    TcArgs args = {0};

    args.rlo[0] = r0_in;
    args.rlo[1] = r1_in;
    (void)tc_call(0x8c067e88u, &args);
}

/* fn_8c054d26: r4 = r4_in, r5 = 3, fr4 = fr5 = 0.0 (fldi0). */
static void call_8c054d26(u32 r4_in)
{
    TcArgs args = {0};

    args.r[0] = r4_in;
    args.r[1] = 3u;
    args.fr[0] = 0.0f;
    args.fr[1] = 0.0f;
    (void)tc_call(0x8c054d26u, &args);
}

s32 fn_8c059794(s32 param_1, s32 param_2)
{
    u32 sp = 0x8cffdee0u; /* r15 after the prologue: 0x8cffe000 - 0x1c - 0x104 */
    u32 r0;
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r4;
    u32 r6;
    u32 r8;
    u32 r9;
    u32 r10;
    u32 r11;
    u32 r12;
    u32 r13;
    f32 fr1;
    f32 fr2;
    f32 fr3;

    r11 = (u32)param_1;
    r12 = (u32)param_2;
    r6 = rd32(0x8c1128c4u);
    if (r11 != 0u) {
        r4 = rd32(r11 + 0x18u);
    } else if (r6 != 0u) {
        r4 = rd32(r6 + 0x18u);
    } else {
        r4 = 0u;
    }
    r9 = r4;
    r13 = call_int4(0x8c077ab2u, r11, 0x70000008u, r6, 0u);
    if (r13 == 0u) {
        goto L_8c059c32;
    }
    r4 = rd32(r13 + 0x554u);
    r8 = 1u;
    if (r4 == 0u) {
        goto L_8c059856;
    }
    if ((rd32(r4 + 0x5cu) & 0x400u) != 0u) {
        goto L_8c059856;
    }
    if ((s32)r12 < 0) {
        goto L_8c059856;
    }
    r2 = rd32(r13 + 0x554u);
    r3 = rd32(0x8c1128c4u);
    if (r2 == r3) {
        goto L_8c059856;
    }
    if (r12 == 0x7000000bu) {
        goto L_8c059856;
    }
    r10 = rd32(r13 + 0x554u);
    if (r10 == rd32(0x8c1128c8u)) {
        (void)call_int4(0x8c077da8u, 0u, 0u, 0u, 0u);
    }
    r2 = rd32(r10 + 0x5cu) | 0x400u;
    wr32(r10 + 0x5cu, r2);
    wr32(0x8c1128ccu, r8);

L_8c059856:
    if ((s32)r12 < 0x70000013) {
        goto L_8c05986e;
    }
    if ((s32)r12 >= 0x7000002d) {
        goto L_8c05986e;
    }
    (void)call_int4(0x8c0779ceu, r11, r12, 0xff9f9f9fu, 0xffc70000u);

L_8c05986e:
    r10 = 0x8c0fc48cu;
    r3 = rd32(r13 + 0x5a8u);
    r4 = rd32(0x8c0a7c08u);
    if (r3 != 0u) {
        goto L_8c0598dc;
    }
    if ((s32)r12 >= 0) {
        goto L_8c059a5c;
    }
    if (rd32(0x8c0ad6b8u) != 0xffffffffu) {
        goto L_8c059a5c;
    }
    if ((rd32(r13 + 0x59cu) & 0x8u) != 0u) {
        goto L_8c059a5c;
    }
    fr2 = rdf32(0x8c0a7804u);
    fr3 = rdf32(r13 + 0x588u);
    if (fr3 > fr2) {
        goto L_8c059a5c;
    }
    fr2 = rdf32(0x8c0a7804u);
    fr3 = rdf32(r13 + 0x590u);
    if (fr2 > fr3) {
        goto L_8c059a5c;
    }
    fr2 = rdf32(0x8c0a7808u);
    fr3 = rdf32(r13 + 0x58cu);
    if (fr3 > fr2) {
        goto L_8c059a5c;
    }
    fr2 = rdf32(0x8c0a7808u);
    fr3 = rdf32(r13 + 0x594u);
    if (fr2 > fr3) {
        goto L_8c059a5c;
    }

L_8c0598dc:
    if (r4 != 0u) {
        goto L_8c05999e;
    }
    r2 = rd32(r11 + 0x60u) | 0x2u;
    wr32(r11 + 0x60u, r2);
    (void)call_int4(0x8c054cecu, 0x8c0fcf10u, 0u, 0u, 0u);
    r12 = 0x8c0fcf48u;
    r3 = rd32(r12);
    if (r3 != 0u) {
        goto L_8c059994;
    }
    r0 = call_int4(0x8c04f0ccu, 0x38u, 0u, 0u, 0u);
    r2 = r0;
    wr32(r12, r0);
    if (r2 == 0u) {
        goto L_8c059990;
    }
    wr32(0x8c0fce00u, r8);
    sh4_set_r(8, r8);
    r0 = call_int4(0x8c054c50u, 0x8c0ad410u, rd32(r12), 0u, 0u);
    if (r0 == 0u) {
        goto L_8c05997e;
    }
    call_8c054d26(rd32(r12));
    goto L_8c059988;

L_8c05997e:
    (void)call_int4(0x8c04f102u, rd32(r12), 0u, 0u, 0u);
    wr32(r12, 0x8c0fcf10u);

L_8c059988:
    wr32(0x8c0fce00u, 0u);
    goto L_8c059994;

L_8c059990:
    wr32(r12, 0x8c0fcf10u);

L_8c059994:
    (void)call_int4(0x8c054cfcu, rd32(r12), 0u, 0u, 0u);
    wr32(0x8c0a7c08u, r8);

L_8c05999e:
    if ((rd32(r10) & 0x3u) == 0u) {
        goto L_8c059a0a;
    }
    wr32(r13 + 0x5a8u, r8);
    wr32(0x8c0ad6b8u, 0xfffffffeu);
    r1 = rd32(0x8c0a7c0cu);
    if (r1 == 0u) {
        goto L_8c059a02;
    }
    fr3 = rdf32(r11 + 0x3cu);
    fr2 = rdf32(0x8c0a7804u);
    fr2 = fr2 - fr3;
    fr3 = 1.0f;
    fr3 = fr3 + fr3;
    fr1 = rdf32(0x8c0fcdf8u);
    r3 = rd32(r13 + 0x570u);
    fr1 = fr1 * fr3;
    fr2 = fr2 / fr1;
    r4 = (u32)sh4_ftrc(fr2);
    if (r4 == r3) {
        goto L_8c059a02;
    }
    wr32(r13 + 0x570u, r4);
    if (r4 != 0u) {
        r2 = rd32(r11 + 0x24u);
        fr2 = (f32)(s32)r2;
        fr1 = (f32)(s32)r4;
        fr2 = fr2 / fr1;
    } else {
        fr2 = 1.0f;
    }
    wrf32(r13 + 0x574u, fr2);
    (void)call_int4(0x8c0594c0u, r13, rd32(r13 + 0x578u), rd32(r13 + 0x580u), rd32(r13 + 0x584u));

L_8c059a02:
    wrf32(0x8c0a7814u, 0.0f);
    goto L_8c059a10;

L_8c059a0a:
    wr32(r13 + 0x5a8u, 0u);

L_8c059a10:
    r12 = 0xffffffffu;
    goto L_8c059a7c;

L_8c059a5c:
    if (r4 == 0u) {
        goto L_8c059a7c;
    }
    r2 = rd32(r11 + 0x60u) & 0xfffffffdu;
    wr32(r11 + 0x60u, r2);
    (void)call_int4(0x8c054cfcu, 0x8c0fcf10u, 0u, 0u, 0u);
    wr32(0x8c0ad6b8u, 0xffffffffu);
    wr32(0x8c0a7c08u, 0u);

L_8c059a7c:
    r0 = rd32(r10) & 0x3u;
    wr32(0x8c0a7c0cu, r0);
    if ((r9 & 0x800u) == 0u) {
        goto L_8c059a8e;
    }
    (void)call_int4(0x8c0592c0u, r13, 0u, 0u, 0u);

L_8c059a8e:
    if (r12 == 0x70000008u) {
        goto L_8c059acc;
    }
    if (r12 == 0x70000009u) {
        goto L_8c059b1a;
    }
    if (r12 == 0x70000012u) {
        goto L_8c059b74;
    }
    if (r12 == 0x7000000cu) {
        goto L_8c059b94;
    }
    if (r12 == 0x7000000eu) {
        goto L_8c059bae;
    }
    if (r12 == 0x7000000du) {
        goto L_8c059bbe;
    }
    if (r12 == 0x7000000bu) {
        goto L_8c059bc6;
    }
    goto L_8c059c16;

L_8c059acc:
    wr32(r13 + 0x598u, 0x70000008u);
    (void)call_int4(0x8c059214u, r13, 0u, 0u, 0u);
    if ((r9 & 0x1000u) == 0u) {
        goto L_8c059c16;
    }
    r4 = rd32(r13 + 0x560u);
    r3 = rd32(r4 + 0x230u);
    r2 = rd32(r4 + 0x20cu);
    r1 = rd32(r3 + 0x10u);
    if ((s32)r1 >= (s32)r2) {
        goto L_8c059c16;
    }
    r0 = call_int4(0x8c07647cu, rd32(r13 + 0x560u), 0u, 0u, 0u);
    r4 = r0;
    if (r4 == 0u) {
        goto L_8c059c16;
    }
    call_8c067e88(r13 + 0x300u, r4);
    (void)call_int4(0x8c05926au, r13, 0u, 0u, 0u);
    goto L_8c059c16;

L_8c059b1a:
    r4 = 0x70000009u;
    r2 = rd32(r13 + 0x598u);
    if (r2 == r4) {
        goto L_8c059c16;
    }
    wr32(r13 + 0x598u, r4);
    (void)call_int4(0x8c059214u, r13, 0u, 0u, 0u);
    goto L_8c059c16;

L_8c059b74:
    call_8c067e88(sp + 4u, r13 + 0x100u);
    call_8c067e88(r13 + 0x100u, r13);
    call_8c067e88(r13, sp + 4u);

L_8c059b94:
    r0 = call_int4(0x8c04ca3cu, r13, 0u, 0u, 0u);
    r1 = r0;
    call_8c067e88(r13 + 0x300u, r1);
    (void)call_int4(0x8c0593b2u, r13, 0u, 0u, 0u);
    r9 |= 0x1800u;
    goto L_8c059c16;

L_8c059bae:
    r1 = rd32(r13 + 0x564u);
    if (r1 != 0u) {
        wr8(r1, rd8(0x8c0a0970u));
    }

L_8c059bbe:
    (void)call_int4(0x8c0592c0u, r13, 0u, 0u, 0u);
    goto L_8c059c16;

L_8c059bc6:
    r3 = rd32(r13 + 0x554u);
    wr32(sp, r3);
    r1 = rd32(sp);
    r2 = rd32(0x8c1128c8u);
    if (r1 == r2) {
        (void)call_int4(0x8c077da8u, 0u, 0u, 0u, 0u);
    }
    r3 = rd32(sp);
    r1 = rd32(r3 + 0x5cu) & 0xfffffbffu;
    wr32(r3 + 0x5cu, r1);
    wr32(0x8c1128ccu, r8);
    r1 = rd32(r13 + 0x554u);
    wr32(0x8c1128c4u, r1);
    (void)call_int4(0x8c07c8d8u, rd32(r13 + 0x554u), 0u, 0u, 0u);
    (void)call_int4(0x8c076ac2u, rd32(r13 + 0x554u), 0x7000000au, 0u, 0u);
    r8 = 0x8c04f1feu;
    while (rd32(r10) != 0u) {
        (void)call_int4(0x8c04f1feu, 0u, 0u, 0u, 0u);
    }
    goto L_8c059c16;

L_8c059c16:
    if ((s32)r12 < 0x70000008) {
        goto L_8c059c26;
    }
    if ((s32)r12 > 0x7000003a) {
        goto L_8c059c26;
    }
    r12 = rd32(r13 + 0x5a0u);

L_8c059c26:
    if (r12 != rd32(r13 + 0x5a0u)) {
        goto L_8c059c32;
    }
    wr32(0x8c1128c4u, r11);

L_8c059c32:
    wr32(r11 + 0x18u, r9);
    return (s32)r12;
}
