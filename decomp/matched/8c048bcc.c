#include "tc_rt.h"

/* Integer-argument call. Returns r0. */
static u32 call_r(u32 target, u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs a = {{r4, r5, r6, r7}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    return tc_call(target, &a);
}

/* Integer-argument call. Returns fr0. */
static f32 call_f(u32 target, u32 r4)
{
    TcArgs a = {{r4, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    return tc_callf(target, &a);
}

/* Call with r4, r5 and fr4 arguments. */
static void call_fr4(u32 target, u32 r4, u32 r5, f32 fr4)
{
    TcArgs a = {{r4, r5, 0u, 0u}, {fr4, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    (void)tc_call(target, &a);
}

/* Copies 12 words (0x30 bytes), the struct copy done by the original. */
static void copy_block(u32 dst, u32 src)
{
    u32 k;
    for (k = 0u; k < 0x30u; k += 4u) {
        wr32(dst + k, rd32(src + k));
    }
}

void fn_8c048bcc(s32 param_r4, u32 param_r5, s32 param_r6)
{
    const u32 sp = 0x8cffdf98u;
    const u32 pp = param_r5;
    const u32 qq = (u32)param_r4;
    const u32 rr = (u32)param_r6;
    u32 n = 0u;
    u32 base = 0u;
    u32 t = 0u;
    u32 e = 0u;
    u32 c0 = 0u;
    u32 a = 0u;
    u32 cur = 0u;
    u32 k = 0u;
    u32 r9 = 0u;
    u32 outp = 0u;
    u32 objp = 0u;
    u32 r3obj = 0u;
    u32 slot = 0u;
    u32 arg4 = 0u;
    u32 res = 0u;
    u32 ret1 = 0u;
    u32 qv = 0u;
    u32 rv = 0u;
    u32 flag2 = 0u;
    s32 op = 0;
    f32 fr0 = 0.0f;
    f32 fr2 = 0.0f;
    f32 fr3 = 0.0f;
    f32 fr4 = 0.0f;
    f32 fr5 = 0.0f;
    f32 fr6 = 0.0f;
    f32 fr7 = 0.0f;
    f32 fr8 = 0.0f;
    f32 fr9 = 0.0f;

    /* prologue: spill the arguments, load the table entry and the first cursor */
    wr32(sp + 0x0cu, qq);
    wr32(sp + 0x00u, pp);
    wr32(sp + 0x08u, rr);
    n = rd32(pp);
    wr32(sp + 0x10u, n);
    base = rd32(0x8c0c78a0u);
    t = rd32(base + 0x150u);
    wr32(sp + 0x18u, t);
    e = rd32(t + ((n - 1u) << 2));
    wr32(sp + 0x14u, e);
    outp = 0u;
    wr32(sp + 0x04u, rd32(pp + 0x08u));

    /* loop head: fetch the next 16-bit opcode at the 2-byte aligned cursor */
L_loop:
    c0 = rd32(sp + 0x04u);
    wr32(sp + 0x10u, c0);
    a = (c0 + 1u) & 0xfffffffeu;
    wr32(sp + 0x04u, a);
    op = (s32)(s16)rd16(a);
    wr32(sp + 0x04u, a + 2u);

    if (op == 0x107) goto L_x107;
    if (op == 0x108) goto L_x108;
    if (op == 0x109) goto L_x109;
    if (op == 0x10b) goto L_x10b;
    if (op == 0x10a) goto L_x10a;
    goto L_loop;

L_x107:
    a = rd32(sp + 0x04u) - 2u;
    wr32(pp + 0x08u, a);
    wr32(pp + 0x04u, rd32(pp + 0x04u) | 0x20u);
    return;

L_x108:
    ret1 = call_r(0x8c048914u, sp + 0x04u, 0u, 0u, 0u);
    wr32(pp + 0x0cu, ret1);
    if ((rd32(pp + 0x04u) & 4u) == 0u) goto L_loop;
    wr32(pp + 0x08u, rd32(sp + 0x04u));
    return;

L_x109:
    objp = call_r(0x8c048914u, sp + 0x04u, 0u, 0u, 0u);
    if (rd32(pp + 0x10u) == objp) goto L_cf2;
    wr32(pp + 0x10u, objp);
    if ((rd32(pp + 0x04u) & 4u) != 0u) goto L_cf2;
    r9 = call_r(0x8c018bd0u, objp, 0u, 0u, 0u);
    if (outp == 0u) {
        wr32(pp + 0x20u, rd32(sp + 0x08u));
        outp = rd32(sp + 0x08u) + 0x24u;
    }
    call_r(0x8c063588u, r9 + 0x24u, 0u, 0u, 0u);
    call_r(0x8c063606u, outp, 0u, 0u, 0u);
    call_r(0x8c0636deu, 0u, 0u, 0u, 0u);
    call_r(0x8c0635b8u, pp + 0x14u, 0u, 0u, 0u);

L_cf2:
    r9 = 0xffffffffu;
    if ((rd32(pp + 0x04u) & 4u) != 0u) goto L_d00;
    goto L_e1c;

L_d00:
    fr0 = rdf32(0x8c0a76ccu);
    fr3 = rdf32(pp + 0x28u);
    fr2 = rdf32(pp + 0x2cu);
    fr2 = fr0 * fr3 + fr2;
    wrf32(pp + 0x2cu, fr2);
    fr4 = fr2;
    fr3 = rdf32(pp + 0x30u);
    if (fr3 > fr4) goto L_e12;

    /* d22 */
    fr2 = rdf32(pp + 0x2cu);
    fr3 = rdf32(pp + 0x30u);
    fr2 = fr2 - fr3;
    wrf32(pp + 0x2cu, fr2);
    cur = rd32(sp + 0x04u);
    ret1 = call_r(0x8c018bd0u, objp, 0u, 0u, 0u);
    wr32(pp + 0x20u, ret1);
    wr32(pp + 0x10u, r9);
    n = rd32(pp);
    res = call_r(0x8c048ad8u, sp + 0x1cu, n, cur, 0u);
    if (res == 0u) goto L_dc8;
    n = rd32(pp);
    ret1 = call_r(0x8c048ad8u, sp + 0x1cu, n, res, 0u);
    if (ret1 == 0u) copy_block(sp + 0x1cu, pp + 0x108u);
    call_r(0x8c042c30u, pp + 0x24u, sp + 0x1cu, 0u, 0u);
    wr32(pp + 0x08u, rd32(sp + 0x04u));
    return;

L_dc8:
    copy_block(sp + 0x1cu, pp + 0x108u);
    call_r(0x8c042c30u, pp + 0x24u, sp + 0x1cu, 0u, 0u);
    wr32(pp + 0x08u, rd32(sp + 0x04u));
    return;

L_e12:
    wr32(pp + 0x08u, rd32(sp + 0x10u));
    return;

L_e1c:
    r3obj = call_r(0x8c018bd0u, objp, 0u, 0u, 0u);
    rv = rd32(sp + 0x08u);
    call_r(0x8c063588u, rv + 0x24u, 0u, 0u, 0u);
    call_r(0x8c063606u, r3obj + 0x24u, 0u, 0u, 0u);
    call_r(0x8c0636deu, 0u, 0u, 0u, 0u);
    fr0 = call_f(0x8c061270u, pp + 0x14u);
    fr3 = rdf32(0x8c048ee0u);
    if (!(fr3 > fr0)) goto L_ebe;
    qv = rd32(sp + 0x0cu);
    if ((rd32(qv + 0x64u) & 0x80u) == 0u) goto L_eb6;
    flag2 = ((rd32(pp + 0x04u) & 2u) != 0u) ? 1u : 0u;
    rv = rd32(sp + 0x08u);
    fr9 = rdf32(r3obj + 0x24u);
    fr7 = rdf32(rv + 0x24u);
    fr8 = rdf32(r3obj + 0x28u);
    fr6 = rdf32(rv + 0x28u);
    fr5 = rdf32(r3obj + 0x2cu);
    fr4 = rdf32(rv + 0x2cu);
    fr8 = fr8 - fr6;
    fr9 = fr9 - fr7;
    fr5 = fr5 - fr4;
    wrf32(sp + 0x48u, fr5);
    wrf32(sp + 0x44u, fr8);
    wrf32(sp + 0x40u, fr9);
    fr4 = rdf32(rv + 0x20u);
    fr5 = rdf32(rv + 0x14u);
    fr6 = rdf32(rv + 0x08u);
    wrf32(sp + 0x3cu, fr4);
    wrf32(sp + 0x38u, fr5);
    wrf32(sp + 0x34u, fr6);
    call_r(0x8c035af0u, qv, sp + 0x34u, sp + 0x40u, flag2);

L_eb6:
    wr32(pp + 0x08u, rd32(sp + 0x10u));
    return;

L_ebe:
    wr32(pp + 0x20u, r3obj);
    wr32(pp + 0x10u, r9);
    outp = r3obj + 0x24u;
    goto L_loop;

L_x10a:
    ret1 = call_r(0x8c048914u, sp + 0x04u, 0u, 0u, 0u);
    e = rd32(sp + 0x14u);
    wr32(sp + 0x04u, ret1 + e);
    goto L_loop;

L_x10b:
    fr0 = call_f(0x8c0489a8u, sp + 0x04u);
    qv = rd32(sp + 0x0cu);
    fr4 = fr0;
    fr6 = 0.0f;
    fr5 = 1.0f;
    if ((rd32(qv + 0x64u) & 0x80u) == 0u) goto L_f52;
    slot = rd32(qv + 0x10cu);
    arg4 = 0x174u + slot;
    if (!(fr4 > fr5)) goto L_f0e;
    fr4 = fr5;

L_f0e:
    k = rd32(rd32(qv + 0x100u));
    fr5 = 1.0f;
    fr5 = -fr5;
    if (k == 0x0au) goto L_f2a;
    if (k == 0x0bu) goto L_f32;
    if (k == 0x0cu) goto L_f3c;
    goto L_f42;

L_f2a:
    if (!(fr5 > fr4)) goto L_f42;
    fr4 = fr5;
    goto L_f42;

L_f32:
    fr3 = 0.0f;
    if (!(fr3 > fr4)) goto L_f42;
    fr4 = fr6;
    goto L_f42;

L_f3c:
    if (!(fr5 > fr4)) goto L_f42;
    fr4 = fr5;

L_f42:
    wrf32(slot + 0x168u, fr4);
    call_fr4(0x8c0147acu, arg4, rd32(slot + 0x16cu), fr4);
    goto L_loop;

L_f52:
    if ((rd32(pp + 0x04u) & 4u) == 0u) goto L_loop;
    if (!(fr4 > fr5)) goto L_f66;
    fr4 = fr5;
    goto L_f6e;

L_f66:
    fr3 = 0.0f;
    if (!(fr3 > fr4)) goto L_f6e;
    fr4 = fr6;

L_f6e:
    fr3 = rdf32(pp + 0x24u);
    fr3 = fr3 * fr4;
    wrf32(pp + 0x28u, fr3);
    goto L_loop;
}
