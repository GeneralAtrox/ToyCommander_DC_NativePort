#include "tc_rt.h"

/* Arguments for one callee: r4..r7 as the original sets them, and the words at @(0..28,sp) at the call. */
static TcArgs make_args(u32 r4, u32 r5, u32 r6, u32 r7, u32 sp)
{
    TcArgs a;
    u32 i;

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    for (i = 0; i < 8; i++) {
        a.fr[i] = 0.0f;
        a.s[i] = rd32(sp + 4 * i);
    }
    return a;
}

u32 fn_8c0450ae(u32 param_2, s32 param_3)
{
    /* r15 after the prologue: entry 0x8cffe000 minus 7 saved words and the 0x7c local area */
    u32 F = 0x8cffdf68u;
    u32 P = param_2;  /* r11 */
    u32 A;            /* r8: iVar12 */
    u32 pv13;         /* r9: piVar13 */
    u32 U;            /* r10: uVar14 */
    u32 Q;            /* iVar4 */
    u32 PV;           /* puVar9 */
    u32 cur;          /* r3 in the list walk */
    u32 sum;
    u32 p2;
    u32 r0;
    f32 fa;
    f32 fb;
    TcArgs args;

    wr32(F + 0x34, (u32)param_3);
    A = rd32(P + 0x108);
    wr32(F + 0x14, rd32(P + 0x10c));
    if (rd32(A + 0x34) == 0) return 0;
    if (rd32(A + 0x114) != 0) return 0;
    pv13 = rd32(rd32(0x8c0c78a0u) + 0xccu);
    wr32(F + 0x38, pv13 + 0xacu);
    wr32(F + 0x04, P + 0xacu);
    if (rd32(P + 0xacu) == 0xffffffffu) return 0;

    wr32(F + 0x2c, 0);
    wr32(F + 0x24, rd32(pv13 + 0x40) * rd32(pv13 + 0x3c));
    wr32(F + 0x28, rd32(rd32(F + 0x04) + 0x08) * rd32(F + 0x24));
    wr32(F + 0x30, rd32(pv13 + 0x3c) * rd32(rd32(F + 0x04) + 0x04));
    wr32(F + 0x18, rd32(rd32(F + 0x04) + 0x08));
    goto L_045570;

L_045570:
    if ((s32)rd32(F + 0x18) >= (s32)rd32(rd32(F + 0x04) + 0x14))
        return rd32(F + 0x2c);
    goto L_045124;

L_045124:
    wr32(F + 0x20, rd32(F + 0x30));
    wr32(F + 0x1c, rd32(rd32(F + 0x04) + 0x04));
    goto L_045532;

L_045532:
    if ((s32)rd32(F + 0x1c) >= (s32)rd32(rd32(F + 0x04) + 0x10))
        goto L_045540;
    goto L_045130;

L_045130:
    wr32(F + 0x10, rd32(rd32(F + 0x04)));
    goto L_045516;

L_045516:
    if ((s32)rd32(F + 0x10) >= (s32)rd32(rd32(F + 0x04) + 0x0c))
        goto L_045524;
    goto L_045138;

L_045138:
    sum = rd32(F + 0x10) + rd32(F + 0x28) + rd32(F + 0x20);
    cur = rd32(rd32(F + 0x38) + sum * 12u);

L_045504:
    wr32(F + 0x08, cur);
    if (cur == 0) goto L_045510;
    goto L_045170;

L_045170:
    if (rd32(rd32(F + 0x08) + 0x08) == 1) goto L_04517c;
    goto L_045500;

L_04517c:
    PV = rd32(F + 0x08);
    U = rd32(PV + 0x04);
    if (rd32(U + 0x6c) == rd32(pv13)) goto L_045500;
    wr32(U + 0x6c, rd32(pv13));
    if (U == P) goto L_045500;
    goto L_04519a;

L_04519a:
    if ((rd32(U + 0x64) & 0x2u) != 0) goto L_045500;
    if ((rd32(U + 0x64) & 0x4u) == 0) goto L_045500;
    if ((rd32(P + 0x64) & 0x600000u) == 0) goto L_0451dc;
    if (rd32(P + 0x90) == U) goto L_045500;
    if (rd32(P + 0x98) == U) goto L_045500;
    goto L_0451fa;

L_0451dc:
    if ((rd32(U + 0x64) & 0x600000u) == 0) goto L_0451fa;
    if (rd32(U + 0x90) == P) goto L_045500;
    if (rd32(U + 0x98) == P) goto L_045500;
    goto L_0451fa;

L_0451fa:
    wr32(F + 0x0c, rd32(U + 0x10c));
    Q = rd32(U + 0x108);
    wr32(F + 0x00, Q);
    if (rd32(Q + 0x34) != 0) goto L_045212;
    goto L_045500;

L_045212:
    if (rd32(rd32(U + 0x100)) == 5) goto L_04521e;
    goto L_0452f4;

L_04521e:
    wr32(F + 0x48, rd32(A + 0xa8));
    wr32(F + 0x4c, rd32(A + 0xac));
    wr32(F + 0x50, rd32(A + 0xb0));
    wrf32(F + 0x3c, 0.0f);
    wrf32(F + 0x44, 0.0f);
    wrf32(F + 0x40, 0.0f);
    args = make_args(F + 0x54, A, Q, 0u, F);
    r0 = tc_call(0x8c05f076u, &args);
    if (r0 != 0) goto L_045254;
    goto L_045500;

L_045254:
    p2 = rd32(pv13 + 0x08);
    if (rd32(P + 0x74) == p2) goto L_0452a2;
    if (rd32(U + 0x74) == p2) goto L_0452a2;
    wr32(F - 4u, F + 0x3cu);
    args = make_args(F + 0x54, P, U, F + 0x48, F - 4u);
    r0 = tc_call(0x8c041dd8u, &args);
    if (r0 == 0) goto L_0452a2;
    wr32(P + 0x74, rd32(pv13 + 0x08));
    wr32(U + 0x74, rd32(pv13 + 0x08));
    wr32(F - 4u, F + 0x3cu);
    args = make_args(F + 0x54, P, U, F + 0x48, F - 4u);
    tc_call(0x8c0495b0u, &args);

L_0452a2:
    wr32(rd32(F + 0x14) + 0xb0u, U);
    wr32(rd32(F + 0x0c) + 0xb0u, P);
    if ((s32)rd32(rd32(P + 0x100)) > 9) {
        args = make_args(P, F + 0x48, F + 0x54, 0u, F);
        tc_call(0x8c044f38u, &args);
    }
    args = make_args(P + 0xa4u, 0u, 0u, 0u, F);
    tc_call(0x8c04472au, &args);
    wr32(F + 0x2c, 1);
    goto L_045500;

L_0452f4:
    if (P >= U) goto L_04530c;
    if (rd32(rd32(F) + 0x114) != 0) goto L_04530c;
    if (rd32(F + 0x34) != 0) goto L_04530c;
    goto L_045500;

L_04530c:
    if ((rd32(rd32(F) + 0x114) & 0x6u) == 0) goto L_0453fc;
    wr32(F + 0x48, rd32(A + 0xa8));
    wr32(F + 0x4c, rd32(A + 0xac));
    wr32(F + 0x50, rd32(A + 0xb0));
    wr32(F + 0x3c, rd32(rd32(F) + 0xa8));
    wr32(F + 0x40, rd32(rd32(F) + 0xac));
    wr32(F + 0x44, rd32(rd32(F) + 0xb0));
    args = make_args(F + 0x54, A, rd32(F), 0u, F);
    r0 = tc_call(0x8c05f076u, &args);
    if (r0 != 0) goto L_045356;
    goto L_045500;

L_045356:
    p2 = rd32(pv13 + 0x08);
    if (rd32(P + 0x74) == p2) goto L_0453a4;
    if (rd32(U + 0x74) == p2) goto L_0453a4;
    wr32(F - 4u, F + 0x3cu);
    args = make_args(F + 0x54, P, U, F + 0x48, F - 4u);
    r0 = tc_call(0x8c041dd8u, &args);
    if (r0 == 0) goto L_0453a4;
    wr32(P + 0x74, rd32(pv13 + 0x08));
    wr32(U + 0x74, rd32(pv13 + 0x08));
    wr32(F - 4u, F + 0x3cu);
    args = make_args(F + 0x54, P, U, F + 0x48, F - 4u);
    tc_call(0x8c0495b0u, &args);

L_0453a4:
    wr32(P + 0x68, rd32(P + 0x68) | 0x1u);
    wr32(A + 0x114, rd32(A + 0x114) & 0xfffffffeu);
    wr32(rd32(F + 0x14) + 0xb0u, U);
    wr32(rd32(F + 0x0c) + 0xb0u, P);
    if ((s32)rd32(rd32(P + 0x100)) > 9) {
        args = make_args(P, F + 0x48, F + 0x54, 0u, F);
        tc_call(0x8c044f38u, &args);
    }
    args = make_args(P + 0xa4u, 0u, 0u, 0u, F);
    tc_call(0x8c04472au, &args);
    wr32(F + 0x2c, 1);
    goto L_045500;

L_0453fc:
    wr32(F + 0x48, rd32(A + 0xa8));
    wr32(F + 0x4c, rd32(A + 0xac));
    wr32(F + 0x50, rd32(A + 0xb0));
    wr32(F + 0x3c, rd32(rd32(F) + 0xa8));
    wr32(F + 0x40, rd32(rd32(F) + 0xac));
    wr32(F + 0x44, rd32(rd32(F) + 0xb0));
    args = make_args(F + 0x54, A, rd32(F), 0u, F);
    r0 = tc_call(0x8c05f0a6u, &args);
    if (r0 == 0) goto L_045500;

    p2 = rd32(pv13 + 0x08);
    if (rd32(P + 0x74) == p2) goto L_045484;
    if (rd32(U + 0x74) == p2) goto L_045484;
    wr32(F - 4u, F + 0x3cu);
    args = make_args(F + 0x54, P, U, F + 0x48, F - 4u);
    r0 = tc_call(0x8c041dd8u, &args);
    if (r0 == 0) goto L_045484;
    wr32(P + 0x74, rd32(pv13 + 0x08));
    wr32(U + 0x74, rd32(pv13 + 0x08));
    wr32(F - 4u, F + 0x3cu);
    args = make_args(F + 0x54, P, U, F + 0x48, F - 4u);
    tc_call(0x8c0495b0u, &args);

L_045484:
    wr32(P + 0x68, rd32(P + 0x68) | 0x1u);
    wr32(rd32(F) + 0x114, rd32(rd32(F) + 0x114) & 0xfffffffeu);
    wr32(rd32(F + 0x14) + 0xb0u, U);
    wr32(rd32(F + 0x0c) + 0xb0u, P);
    if ((s32)rd32(rd32(P + 0x100)) > 9) {
        fa = rdf32(A + 0xd8u);
        fb = rdf32(rd32(F) + 0xd8u);
        if (fb > fa) {
            args = make_args(P, F + 0x48, F + 0x54, 0u, F);
            tc_call(0x8c044f38u, &args);
        }
    }
    if ((s32)rd32(rd32(U + 0x100)) > 9) {
        fa = rdf32(A + 0xd8u);
        fb = rdf32(rd32(F) + 0xd8u);
        if (fa > fb) {
            args = make_args(U, F + 0x3c, F + 0x54, 0u, F);
            tc_call(0x8c044f38u, &args);
        }
    }
    args = make_args(P + 0xa4u, 0u, 0u, 0u, F);
    tc_call(0x8c04472au, &args);
    args = make_args(U + 0xa4u, 0u, 0u, 0u, F);
    tc_call(0x8c04472au, &args);
    wr32(F + 0x2c, 1);
    goto L_045500;

L_045500:
    cur = rd32(rd32(F + 0x08));
    goto L_045504;

L_045510:
    wr32(F + 0x10, rd32(F + 0x10) + 1u);
    goto L_045516;

L_045524:
    wr32(F + 0x1c, rd32(F + 0x1c) + 1u);
    wr32(F + 0x20, rd32(F + 0x20) + rd32(pv13 + 0x3c));
    goto L_045532;

L_045540:
    wr32(F + 0x18, rd32(F + 0x18) + 1u);
    wr32(F + 0x28, rd32(F + 0x28) + rd32(F + 0x24));
    goto L_045570;
}
