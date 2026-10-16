#include "tc_rt.h"

/* Argument block for one call. r4..r7 as given; s[0..7] = the words at sp+0..sp+28 at the call
 * (the original's @(0..28,r15)). No float or SHC-helper arguments are used by these calls. */
static TcArgs fill_args(u32 sp, u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs a;
    u32 i;

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    for (i = 0; i < 8; i++) {
        a.fr[i] = 0.0f;
        a.s[i] = rd32(sp + 4u * i);
    }
    for (i = 0; i < 4; i++) {
        a.rlo[i] = 0;
    }
    return a;
}

void fn_8c07270c(u32 param_1, s32 param_2, s32 param_3)
{
    /* r15 at entry is 0x8cffe000; the original's frame base (after its pushes and add #-0x18) is sp. */
    const u32 sp = 0x8cffe000u - 0x34u;
    u32 p;      /* r11 */
    u32 base;
    u32 x;
    u32 y;
    u32 x1;
    u32 x2;
    u32 nv;     /* new [sp+0] value */
    u32 m0;     /* [sp+0] */
    u32 m4;     /* [sp+4] */
    u32 m8;     /* [sp+8] */
    u32 r5v;
    u32 r6v;
    u32 r7v;
    u32 r10v;
    u32 r13v;
    u32 tgt;
    u32 ret;
    s32 r8v;
    s32 r12v;
    TcArgs a;

    p = param_1;
    wr32(sp + 8u, (u32)param_2);
    x = rd16(p);
    p = p + 4u;
    y = rd16(p);
    base = rd32(0x8c0fc390u);
    r10v = base + (x << 4);
    nv = base + (y << 4);
    m0 = nv;
    wr32(sp, m0);
    m4 = 1u;
    wr32(sp + 4u, m4);
    m8 = (u32)param_2 + 8u;
    wr32(sp + 8u, m8);
    r8v = param_3 - 2;
    r12v = 0;
    r6v = 0;
    r7v = 0;
    r13v = 0;
    goto L_check;

L_88e:
    r8v = r8v - 1;

L_check:
    if (r8v <= 0) {
        goto L_exit;
    }

    /* LAB_8c07274e */
    p = p + 4u;
    m4 = m4 ^ 1u;
    wr32(sp + 4u, m4);
    r13v = r10v;
    r5v = r13v;
    r12v = r12v >> 1;
    m8 = m8 + 8u;
    wr32(sp + 8u, m8);
    y = rd16(p);
    base = rd32(0x8c0fc390u);
    r10v = m0;
    r6v = r10v;
    nv = base + (y << 4);
    r7v = nv;
    m0 = nv;
    wr32(sp, m0);
    tgt = rd32(0x8c0fc3f0u);
    a = fill_args(sp, m4, r5v, r6v, r7v);
    ret = tc_call(tgt, &a);
    if (ret == 0) {
        goto L_786;
    }
    goto L_88e;

L_786:
    if (r12v != 0) {
        goto L_7be;
    }

    /* LAB_8c07278a: r12 = p-8 (overwritten below before any use) */
    x2 = rd16(p - 6u);
    x1 = rd16(p - 8u);
    tgt = rd32(0x8c0fc3e8u);
    r6v = rd32(0x8c0fc394u) + (12u * x2);
    r5v = rd32(0x8c0fc38cu) + (12u * x1);
    a = fill_args(sp, sp + 0xcu, r5v, r6v, r7v);
    (void)tc_call(tgt, &a);

L_7be:
    /* LAB_8c0727be */
    a = fill_args(sp, r13v, sp + 0xcu, r6v, r7v);
    (void)tc_call(0x8c075768u, &a);

    x2 = rd16(p - 2u);
    x1 = rd16(p - 4u);
    tgt = rd32(0x8c0fc3e8u);
    r6v = rd32(0x8c0fc394u) + (12u * x2);
    r5v = rd32(0x8c0fc38cu) + (12u * x1);
    a = fill_args(sp, sp + 0xcu, r5v, r6v, r7v);
    (void)tc_call(tgt, &a);

    a = fill_args(sp, r10v, sp + 0xcu, r6v, r7v);
    (void)tc_call(0x8c075768u, &a);
    r12v = 2;

    /* LAB_8c072808 */
L_808:
    y = rd16(p + 2u);
    x = rd16(p);
    tgt = rd32(0x8c0fc3e8u);
    r6v = rd32(0x8c0fc394u) + (12u * y);
    r5v = rd32(0x8c0fc38cu) + (12u * x);
    a = fill_args(sp, sp + 0xcu, r5v, r6v, r7v);
    (void)tc_call(tgt, &a);

    a = fill_args(sp, m0, sp + 0xcu, r6v, r7v);
    (void)tc_call(0x8c075768u, &a);

    r8v = r8v - 1;
    if (r8v != 0) {
        goto L_854;
    }
    /* LAB_8c072846 */
    wr32(sh4_r(14) - 0x20u, 0xf0000000u);
    goto L_exit;

    /* LAB_8c072854 */
L_854:
    p = p + 4u;
    r5v = r10v;
    m4 = m4 ^ 1u;
    wr32(sp + 4u, m4);
    m8 = m8 + 8u;
    wr32(sp + 8u, m8);
    y = rd16(p);
    base = rd32(0x8c0fc390u);
    r10v = m0;
    r6v = r10v;
    nv = base + (y << 4);
    r7v = nv;
    m0 = nv;
    wr32(sp, m0);
    tgt = rd32(0x8c0fc3f0u);
    a = fill_args(sp, m4, r5v, r6v, r7v);
    ret = tc_call(tgt, &a);
    if (ret == 0) {
        goto L_808;
    }
    /* LAB_8c072884 */
    wr32(sh4_r(14) - 0x20u, 0xf0000000u);
    goto L_88e;

L_exit:
    return;
}
