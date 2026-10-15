#include "tc_rt.h"

/* Call block: r4..r7 set, fr4..fr11 and stack words zero unless the caller sets them. */
static TcArgs make_args(u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs a = {0};

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    return a;
}

/* Address of 20-byte table entry idx. */
static u32 entry(u32 base, u32 idx)
{
    return base + 20u * idx;
}

void fn_8c02a41a(void)
{
    /* r15 at entry is 0x8cffe000. After sts.l PR,@-r15 and add #-0x18,r15 it is sp.
     * Frame slots: sp+0x00 local_1c, sp+0x10 loop counter, sp+0x14 local_8.
     * The saved PR at 0x8cffdffc is not written: PR is not visible to this code. */
    const u32 sp = 0x8cffdfe4u;
    TcArgs a;
    u32 r2;
    u32 r3;
    u32 c;
    u32 t2;
    u32 t3;
    u32 t4;
    u32 t5;
    u32 mask;
    f32 f0;
    f32 fr0;
    f32 fr2;
    f32 fr3;
    f32 fr5;
    f32 fr6;
    f32 fr7;

    /* 0x8c02a420..0x8c02a44a */
    wr32(0x8c0a60f0u, 0u);
    a = make_args(0xffb9bcdcu, 0xff1031c9u, 0xff04192eu, 0u);
    a.fr[0] = rdf32(0x8c02a4d0u);
    (void)tc_call(0x8c028f9a, &a);

    wr32(sp - 4u, 4000u);
    a = make_args(0x28u, 0x28u, 0x230u, 0x190u);
    a.s[0] = 4000u;
    (void)tc_call(0x8c0299a4, &a);

    a = make_args(sp + 4u, 0u, 0u, 0u);
    a.fr[0] = 0.0f;
    (void)tc_call(0x8c028528, &a);

    /* 0x8c02a44c..0x8c02a45c */
    a = make_args(sp + 4u, 4000u, 0x8000u, 0u);
    a.fr[0] = rdf32(0x8c02a4dcu);
    (void)tc_call(0x8c061180, &a);

    /* 0x8c02a45e..0x8c02a462 */
    a = make_args(0x5555u, 0u, 0u, 0u);
    (void)tc_call(0x8c028e94, &a);

    /* 0x8c02a466..0x8c02a474 */
    r2 = rd32(0x8c0a5a78u);
    r3 = rd32(0x8c0a6040u);
    if (r2 == r3) {
        goto L5ea;
    }

    /* 0x8c02a476..0x8c02a4a2 */
    wr32(sp, 8u);
    if ((rd16(0x8c0a5a5cu) & 0x100u) != 0u) {
        goto L504;
    }
    if (rd32(0x8c0a5a78u) != rd32(sp)) {
        goto L4fe;
    }
    if (rd32(0x8c0a6040u) != 0u) {
        goto L4f0;
    }
    wr32(0x8c0a5a78u, rd32(0x8c0a5a78u) - 1u);
    goto L4fe;
L4f0:
    wr32(0x8c0a5a78u, 0u);
    wr32(0x8c0a6040u, rd32(sp) - 1u);
L4fe:
    wr32(sp, rd32(sp) - 1u);
L504:
    if ((s32)rd32(0x8c0a6040u) < 0) {
        goto L598;
    }

    /* 0x8c02a50c..0x8c02a538 */
    r2 = rd32(0x8c0a6040u);
    r3 = rd32(entry(0x8c0cbe54u, r2 + 1u)) + rd32(0x8c0a603cu);
    wr32(0x8c0a603cu, r3 - rd32(entry(0x8c0cbe54u, rd32(0x8c0a5a78u) + 1u)));

    /* 0x8c02a53a..0x8c02a548 */
    if (rd32(0x8c0a6040u) != 0u) {
        goto L54a;
    }
    if (rd32(0x8c0a5a78u) == rd32(sp)) {
        goto L574;
    }
L54a:
    /* 0x8c02a54a..0x8c02a554 */
    if ((s32)rd32(0x8c0a6040u) < (s32)rd32(0x8c0a5a78u)) {
        goto L568;
    }
    /* 0x8c02a556..0x8c02a55c */
    if (rd32(0x8c0a5a78u) != 0u) {
        goto L574;
    }
    /* 0x8c02a55e..0x8c02a566 */
    if (rd32(0x8c0a6040u) != rd32(sp)) {
        goto L574;
    }
L568:
    /* 0x8c02a568..0x8c02a572 */
    wr32(0x8c0a603cu, rd16(0x8c0a603cu));
    goto L598;
L574:
    /* 0x8c02a574..0x8c02a57a */
    if (rd32(0x8c0a6040u) != 0u) {
        goto L598;
    }
    /* 0x8c02a57c..0x8c02a584 */
    if (rd32(0x8c0a5a78u) != rd32(sp)) {
        goto L598;
    }
    /* 0x8c02a586..0x8c02a58c */
    if ((s32)rd32(0x8c0a603cu) <= 0) {
        goto L598;
    }
    /* 0x8c02a58e..0x8c02a596 */
    wr32(0x8c0a603cu, rd32(0x8c0a603cu) + 0xffff0001u);
L598:
    /* 0x8c02a598..0x8c02a5b2 */
    wr32(0x8c0a6040u, rd32(0x8c0a5a78u));
    t2 = rd32(entry(0x8c0cbe50u, rd32(0x8c0a5a78u) + 1u));
    if (t2 == 0u) {
        goto L5ea;
    }
    /* 0x8c02a5b4..0x8c02a5ca */
    t3 = rd32(entry(0x8c0cbe4cu, rd32(0x8c0a5a78u) + 1u));
    wr32(sp + 0x14u, t3);
    if (t3 == 0u) {
        goto L5ea;
    }
    /* 0x8c02a5cc..0x8c02a5e8 */
    a = make_args(t3, 0x8c0d2c60u, t2, rd32(0x8c0a76c4u));
    (void)tc_call(0x8c0286f8, &a);

L5ea:
    r2 = 0u;
L78e:
    /* 0x8c02a78e..0x8c02a798: loop counter c = r2, exit when c >= 10 */
    wr32(sp + 0x10u, r2);
    if ((s32)r2 >= 10) {
        goto L79c;
    }

    /* 0x8c02a5ee..0x8c02a606 */
    c = rd32(sp + 0x10u);
    r2 = rd32(entry(0x8c0cbe4cu, c));
    wr32(sp + 0x14u, r2);
    if (r2 == 0u) {
        goto L78a;
    }

    /* 0x8c02a608..0x8c02a624 */
    a = make_args(rd32(sp + 0x14u), rd32(entry(0x8c0cbe54u, rd32(0x8c0a5a78u) + 1u)) + rd32(0x8c0a603cu), 0u, 0u);
    (void)tc_call(0x8c062ca0, &a);

    /* 0x8c02a626..0x8c02a62e */
    c = rd32(sp + 0x10u);
    if ((s32)c <= 0) {
        goto L782;
    }
    /* 0x8c02a630..0x8c02a63e */
    if (rd32(0x8c0a5a78u) != c - 1u) {
        goto L782;
    }

    /* 0x8c02a640..0x8c02a64c */
    a = make_args(rd32(0x8c0a5a64u), 0u, 0u, 0u);
    a.fr[0] = 1.0f;
    a.fr[1] = 0.0f;
    a.fr[2] = 0.0f;
    (void)tc_call(0x8c052568, &a);

    /* 0x8c02a64e..0x8c02a65e */
    c = rd32(sp + 0x10u);
    mask = 1u << ((c - 1u) & 0x1fu);
    if ((rd16(0x8c0a5a5cu) & mask) == 0u) {
        goto L6f0;
    }

    /* 0x8c02a660..0x8c02a670 */
    c = rd32(sp + 0x10u);
    if (rd32(entry(0x8c0cbe50u, c)) == 0u) {
        goto L6f0;
    }

    /* 0x8c02a672..0x8c02a69e */
    c = rd32(sp + 0x10u);
    t4 = rd32(entry(0x8c0cbe48u, c));
    t5 = rd32(0x8c0d35dcu + 4u * t4);
    wr32(sp, t5);
    a = make_args(rd32(sp + 0x14u), rd32(0x8c0a76c4u), 0u, 0u);
    (void)tc_call(0x8c05078c, &a);
    a = make_args(rd32(sp + 0x14u), rd32(0x8c0d2ca4u) + 8u, 0u, 0u);
    (void)tc_call(0x8c028f6a, &a);
    goto L750;

L6f0:
    /* 0x8c02a6f0..0x8c02a748 */
    a = make_args(0x8c0d3598u, 0x34u, 0u, 0u);
    (void)tc_call(0x8c04eed8, &a);
    wr32(0x8c0d3598u, 0x13u);
    a = make_args(0x8c0d359cu, 0u, 0u, 0u);
    a.fr[0] = rdf32(0x8c02a7c4u);
    (void)tc_call(0x8c028536, &a);
    a = make_args(0x8c0d35a8u, 0u, 0u, 0u);
    a.fr[0] = rdf32(0x8c02a7d0u);
    (void)tc_call(0x8c028536, &a);
    wr32(0x8c0fc3a8u, 0x8c0d3598u);
    a = make_args(100u * rd32(0x8c0a76c4u), 0u, 0u, 0u);
    f0 = tc_callf(0x8c0611c8, &a);
    fr3 = f0;
    fr2 = rdf32(0x8c02a7e4u);
    fr0 = fr2;
    fr2 = fr0 * fr3 + fr2;
    wrf32(0x8c0fc3acu, fr2);
    a = make_args(rd32(sp + 0x14u), 0u, 0u, 0u);
    (void)tc_call(0x8c028f6a, &a);
    wr32(0x8c0fc3a8u, 0u);
    wr32(sp, rd32(0x8c0d3c84u));

L750:
    /* 0x8c02a750..0x8c02a78a */
    fr7 = rdf32(0x8c02a7f8u);
    fr6 = rdf32(0x8c0fc434u);
    fr3 = rdf32(0x8c02a7fcu);
    fr6 = fr6 + fr3;
    fr5 = rdf32(0x8c0fc430u);
    fr3 = rdf32(0x8c02a7c4u);
    fr5 = fr5 * fr3;
    wr32(sp - 4u, 1u);
    wr32(sp - 8u, 0xffff6600u);
    a = make_args(rd32(sp), 0u, 1u, 0xffffe700u);
    a.fr[0] = 1.0f;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    a.s[0] = 0xffff6600u;
    a.s[1] = 1u;
    (void)tc_call(0x8c02872c, &a);
    goto L78a;

L782:
    /* 0x8c02a782..0x8c02a788 */
    a = make_args(rd32(sp + 0x14u), 0u, 0u, 0u);
    (void)tc_call(0x8c028f6a, &a);
L78a:
    r2 = rd32(sp + 0x10u) + 1u;
    goto L78e;

L79c:
    /* 0x8c02a79c..0x8c02a7b0 */
    fr2 = rdf32(0x8c02a80cu);
    r3 = rd32(0x8c0a603cu);
    fr3 = (f32)(s32)r3;
    fr3 = fr3 * fr2;
    wr32(0x8c0a603cu, (u32)sh4_ftrc(fr3));
}
