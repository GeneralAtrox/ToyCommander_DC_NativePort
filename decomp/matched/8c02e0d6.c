#include "tc_rt.h"

/* The callee's stack words s0..s7 are the frame words @(0,r15)..@(28,r15) at the call. */
static void fill_stack(TcArgs *a, u32 sp)
{
    s32 i;
    for (i = 0; i < 8; i++) {
        a->s[i] = rd32(sp + (u32)(i * 4));
    }
}

void fn_8c02e0d6(void)
{
    TcArgs a = {0};
    u32 sp = 0x8cffe000u;
    u32 r4, r5, r8, r9, r10, r11, r12, r13;
    u32 t, x, v, w;

    /* 8c02e0d6..8c02e0e4: push r13..r8 and PR, then r15 -= 0x2c */
    sp -= 4u; wr32(sp, sh4_r(13));
    sp -= 4u; wr32(sp, sh4_r(12));
    sp -= 4u; wr32(sp, sh4_r(11));
    sp -= 4u; wr32(sp, sh4_r(10));
    sp -= 4u; wr32(sp, sh4_r(9));
    sp -= 4u; wr32(sp, sh4_r(8));
    sp -= 4u;   /* PR slot: the entry PR is not visible to C, so it is not written */
    sp -= 0x2cu;

    /* 8c02e0e6..8c02e0f2: call 8c028f9a */
    a.r[0] = 0xffb9bcdcu;
    a.r[1] = 0xff1031c9u;
    a.r[2] = 0xff04192eu;
    a.r[3] = 0u;
    a.fr[0] = rdf32(0x8c02e178u);
    fill_stack(&a, sp);
    (void)tc_call(0x8c028f9a, &a);

    /* 8c02e0f4..8c02e110: call 8c029308 with r4 = r13 = global 8c0cd33c */
    r13 = 0x8c0cd33cu;
    a.fr[4] = rdf32(0x8c02e184u);
    a.fr[3] = rdf32(0x8c02e188u);
    a.fr[1] = rdf32(0x8c02e18cu);
    r5 = rd32(r13 + 0x10u);
    a.fr[0] = a.fr[1];          /* fmov fr5,fr4 */
    a.fr[2] = a.fr[3];          /* fmov fr7,fr6 */
    a.r[0] = r13;
    a.r[1] = r5;
    a.r[2] = 0xffffffffu;
    a.r[3] = 0u;
    fill_stack(&a, sp);
    (void)tc_call(0x8c029308, &a);

    /* 8c02e112..8c02e12e: call 8c029308 again */
    a.fr[4] = rdf32(0x8c02e184u);
    a.fr[3] = rdf32(0x8c02e188u);
    a.fr[2] = rdf32(0x8c02e194u);
    a.fr[1] = rdf32(0x8c02e18cu);
    a.fr[0] = rdf32(0x8c02e198u);
    r5 = rd32(r13 + 0x10u);
    a.r[0] = r13;
    a.r[1] = r5;
    a.r[2] = 0xffffffffu;
    a.r[3] = 0u;
    fill_stack(&a, sp);
    (void)tc_call(0x8c029308, &a);

    /* 8c02e132..8c02e140: pick the table entry, r4 = global 8c0a6118 */
    r4 = rd32(0x8c0a6118u);
    if (rd32(0x8c0d2220u) == rd32(0x8c0a6134u)) {
        /* 8c02e142..8c02e14e */
        r5 = (r4 << 3) + 0x8c0a611cu;
        r13 = rd32(r5);
        r12 = rd32(r5 + 4u);
    } else {
        /* 8c02e1ac..8c02e1c6: call 8c067c64 (r0 = 7, r1 = r4) */
        a.rlo[0] = 7u;
        a.rlo[1] = r4;
        a.rlo[2] = 0x8c067c64u;
        a.rlo[3] = rd32(0x8c0a6134u);
        a.r[0] = r4;
        fill_stack(&a, sp);
        t = tc_call(0x8c067c64, &a);
        r13 = t + 1u;
        r4 = r4 - ((t << 3) - t);
        r12 = r4 + 1u;
    }

    /* 8c02e1c8..8c02e1d8: push 1 and 0xff11429e, then call 8c02308a(r13, r12) */
    r9 = 1u;
    r10 = 0xff11429eu;
    r11 = 0x8c0d35dcu;
    sp -= 4u; wr32(sp, r9);
    sp -= 4u; wr32(sp, r10);
    a.r[0] = r13;
    a.r[1] = r12;
    fill_stack(&a, sp);
    t = tc_call(0x8c02308a, &a);

    /* 8c02e1da..8c02e1f8: call 8c02872c(@(r11 + 4*t), 0, 1, 0xffffe700, fr4..fr7), then pop 8 */
    a.r[0] = rd32(r11 + (t << 2));
    a.r[1] = 0u;
    a.r[2] = r9;
    a.r[3] = 0xffffe700u;
    a.fr[0] = rdf32(0x8c02e2f0u);
    a.fr[1] = rdf32(0x8c02e2f4u);
    a.fr[2] = rdf32(0x8c02e2f8u);
    a.fr[3] = rdf32(0x8c02e2fcu);
    fill_stack(&a, sp);
    (void)tc_call(0x8c02872c, &a);
    sp += 8u;

    /* 8c02e1fa..8c02e200: call 8c02309a(r13, r12) */
    a.r[0] = r13;
    a.r[1] = r12;
    fill_stack(&a, sp);
    t = tc_call(0x8c02309a, &a);

    /* 8c02e202..8c02e21e: call 8c0482c0(@(r11 + 4*t), 0, fr4..fr8) */
    a.r[0] = rd32(r11 + (t << 2));
    a.r[1] = 0u;
    a.fr[4] = rdf32(0x8c02e308u);
    a.fr[3] = rdf32(0x8c02e30cu);
    a.fr[2] = rdf32(0x8c02e310u);
    a.fr[1] = rdf32(0x8c02e314u);
    a.fr[0] = rdf32(0x8c02e318u);
    fill_stack(&a, sp);
    (void)tc_call(0x8c0482c0, &a);

    /* 8c02e220..8c02e23c: v = global 8c0c9078 entry at index x = 8*r13 + r12 - 1 (80 bytes each) */
    r8 = r13 << 3;
    x = r8 + r12 - 1u;
    v = rd32(0x8c0c9078u + x * 80u);
    if (v != 0u) {
        /* 8c02e23e..8c02e264: push 1 and 0xff11429e, then call 8c02872c */
        sp -= 4u; wr32(sp, r9);
        sp -= 4u; wr32(sp, r10);
        a.r[0] = rd32(r11 + ((r8 + 0x1cu) << 2));
        a.r[1] = 0u;
        a.r[2] = 1u;
        a.r[3] = 0xffff6600u;
        a.fr[0] = rdf32(0x8c02e2f0u);
        a.fr[1] = rdf32(0x8c02e32cu);
        a.fr[2] = rdf32(0x8c02e328u);
        a.fr[3] = rdf32(0x8c02e2fcu);
        fill_stack(&a, sp);
        (void)tc_call(0x8c02872c, &a);

        /* 8c02e266..8c02e286: call 8c0163a4(@(x), sp+8, sp+12, sp+16) */
        a.r[0] = rd32(0x8c0c9078u + x * 80u);
        a.r[1] = sp + 8u;
        a.r[2] = sp + 12u;
        a.r[3] = sp + 16u;
        fill_stack(&a, sp);
        (void)tc_call(0x8c0163a4, &a);

        /* 8c02e28a..8c02e2a0: push 4 words, then call 8c06829c(sp+0x24, ...) */
        w = rd32(sp + 16u);
        sp -= 4u; wr32(sp, w);
        w = rd32(sp + 16u);
        sp -= 4u; wr32(sp, w);
        w = rd32(sp + 16u);
        sp -= 4u; wr32(sp, w);
        sp -= 4u; wr32(sp, 0x8c09f964u);
        a.r[0] = sp + 0x24u;
        fill_stack(&a, sp);
        (void)tc_call(0x8c06829c, &a);

        /* 8c02e2a2..8c02e2c2: push r9 and r10, then call 8c02872c(sp+0x2c, 0, 1, 0xffff6600, fr4..fr7) */
        sp -= 4u; wr32(sp, r9);
        sp -= 4u; wr32(sp, r10);
        a.r[0] = sp + 0x2cu;
        a.r[1] = 0u;
        a.r[2] = 1u;
        a.r[3] = 0xffff6600u;
        a.fr[0] = rdf32(0x8c02e2f0u);
        a.fr[1] = rdf32(0x8c02e32cu);
        a.fr[2] = rdf32(0x8c02e30cu);
        a.fr[3] = rdf32(0x8c02e2fcu);
        fill_stack(&a, sp);
        (void)tc_call(0x8c02872c, &a);
        sp += 0x20u;
    }

    /* 8c02e2c6..8c02e2cc: call 8c0488b8, then pop the frame */
    fill_stack(&a, sp);
    (void)tc_call(0x8c0488b8, &a);
    sp += 0x2cu;
}
