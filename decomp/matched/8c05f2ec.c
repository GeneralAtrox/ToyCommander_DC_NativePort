#include "tc_rt.h"

/* Argument block for an integer call: r4..r7, and the frame words at sp (s0..s7). */
static TcArgs targs(u32 sp, u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs t;
    u32 i;

    t.r[0] = r4;
    t.r[1] = r5;
    t.r[2] = r6;
    t.r[3] = r7;
    for (i = 0; i < 8; i++) {
        t.fr[i] = 0.0f;
        t.s[i] = rd32(sp + 4 * i);
    }
    for (i = 0; i < 4; i++) {
        t.rlo[i] = 0;
    }
    return t;
}

u32 fn_8c05f2ec(u32 param_1, u32 param_2)
{
    TcArgs t;
    u32 sp;
    u32 iv5;
    u32 iv7;
    u32 a;
    u32 b;
    u32 T;
    u32 ret;

    /* r15 after the prologue: entry 0x8cffe000, minus 7 pushed registers (28), minus the frame (292). */
    sp = 0x8cffe000u - 28u - 292u;

    iv5 = rd32(param_2);
    iv7 = rd32(param_1);
    a = iv7 + 4u;   /* r13 */
    b = iv5 + 4u;   /* r11 */

    t = targs(sp, sp + 0x10u, a, param_1 + 4u, 0u);
    (void)tc_call(0x8c05d566u, &t);

    t = targs(sp, sp + 4u, b, param_2 + 4u, 0u);
    (void)tc_call(0x8c05d566u, &t);

    t = targs(sp, sp + 0x10u, sp + 4u, 0u, 0u);
    t.fr[0] = rdf32(a + 0xcu);
    t.fr[1] = rdf32(b + 0xcu);
    if (tc_call(0x8c07eadc, &t) == 0u) {
        return 0;
    }

    wr32(sp, sp + 0x64u);
    t = targs(sp, sp + 0x64u, a + 0x10u, param_1 + 4u, 0u);
    (void)tc_call(0x8c05d566u, &t);

    t = targs(sp, sp + 196u, a + 0x1cu, a + 0x40u, rd32(sp));
    (void)tc_call(0x8c05d814u, &t);

    t = targs(sp, sp + 0x64u, b + 0x10u, param_2 + 4u, 0u);
    (void)tc_call(0x8c05d7b8u, &t);

    T = sp + 0x1cu;
    wr32(T, rd32(a + 0x34u));
    wr32(T + 4u, rd32(a + 0x38u));
    wr32(T + 8u, rd32(a + 0x3cu));

    t = targs(sp, T + 0xcu, a + 0x1cu, 0u, 0u);
    (void)tc_call(0x8c05d532u, &t);

    t = targs(sp, T + 0x18u, a + 0x28u, 0u, 0u);
    (void)tc_call(0x8c05d532u, &t);

    wr32(T + 0x24u, rd32(a + 0x1cu));
    wr32(T + 0x28u, rd32(a + 0x20u));
    wr32(T + 0x2cu, rd32(a + 0x24u));
    wr32(T + 0x30u, rd32(a + 0x28u));
    wr32(T + 0x34u, rd32(a + 0x2cu));
    wr32(T + 0x38u, rd32(a + 0x30u));

    t = targs(sp, T + 0x3cu, a + 0x34u, 0u, 0u);
    (void)tc_call(0x8c05d532u, &t);

    t = targs(sp, sp + 196u, sp + 0x64u, T, b + 0x70u);
    ret = tc_call(0x8c07dcca, &t);
    return (ret != 0u) ? 1u : 0u;
}
