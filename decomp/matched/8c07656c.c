#include "tc_rt.h"

/* Call with up to 3 integer register arguments (r4..r6); r7 and stack words are zero. */
static u32 call_r3(u32 target, u32 a0, u32 a1, u32 a2)
{
    TcArgs a = { { a0, a1, a2, 0u },
                 { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                 { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
                 { 0u, 0u, 0u, 0u } };
    return tc_call(target, &a);
}

static u32 call_r1(u32 target, u32 a0)
{
    return call_r3(target, a0, 0u, 0u);
}

s32 fn_8c07656c(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5, u32 param_6, u32 param_7, u32 param_8, u32 param_9, u32 param_10, u32 param_11, u32 param_12)
{
    /* r15 after the prologue: 0x8cffe000 - 0x34 */
    const u32 sp = 0x8cffdfccu;
    TcArgs a;
    u32 r13;
    u32 r12;
    u32 r11;
    u32 r10;
    u32 r3;
    u32 v;

    wr32(sp + 0x0cu, param_1);
    wr32(sp + 0x08u, param_2);
    wr32(sp + 0x10u, param_3);
    wr32(sp + 0x14u, param_4);

    r13 = call_r1(0x8c04f0cc, 600u);
    if (r13 == 0u) {
        return 0;
    }
    (void)call_r3(0x8c04eed8, r13, 600u, 0u);
    r12 = r13 + 0x234u;
    wr32(sp + 0x00u, 1u);
    wr32(sp + 0x04u, 0x1000u);
    r3 = call_r1(0x8c04f0cc, 0x1000u);
    wr32(r12, r3);
    if (r3 != 0u) {
        wr32(r12 + 4u, rd32(sp + 0x00u));
        wr32(r12 + 8u, rd32(sp + 0x04u));
    }
    if (rd32(r12) == 0u) {
        goto L70a;
    }

    /* 8c0765d0 */
    r11 = r13 + 0x240u;
    wr32(sp + 0x00u, 4u);
    wr32(sp + 0x04u, 0x400u);
    r3 = call_r1(0x8c04f0cc, 0x1000u);
    wr32(r11, r3);
    if (r3 != 0u) {
        wr32(r11 + 4u, rd32(sp + 0x00u));
        wr32(r11 + 8u, rd32(sp + 0x04u));
    }
    if (rd32(r11) != 0u) {
        goto L616;
    }

    /* 8c076600 */
    r10 = r13 + 0x234u;
    if (rd32(r10) == 0u) {
        goto L70a;
    }
    v = rd32(r10);
    (void)call_r1(0x8c04f102, v);
    wr32(r10, 0u);
    goto L70a;

L616:
    /* 8c076616 */
    r10 = r13 + 0x24cu;
    wr32(sp + 0x00u, 4u);
    wr32(sp + 0x04u, 0x400u);
    r3 = call_r1(0x8c04f0cc, 0x1000u);
    wr32(r10, r3);
    if (r3 != 0u) {
        wr32(r10 + 4u, rd32(sp + 0x00u));
        wr32(r10 + 8u, rd32(sp + 0x04u));
    }
    if (rd32(r10) != 0u) {
        goto L67c;
    }

    /* 8c076644 */
    r10 = r13 + 0x240u;
    if (rd32(r10) != 0u) {
        v = rd32(r10);
        (void)call_r1(0x8c04f102, v);
        wr32(r10, 0u);
    }
    /* 8c076654 */
    r10 = r13 + 0x234u;
    if (rd32(r10) == 0u) {
        goto L70a;
    }
    v = rd32(r10);
    (void)call_r1(0x8c04f102, v);
    wr32(r10, 0u);
    goto L70a;

L67c:
    /* 8c07667c */
    wr32(r13 + 0x210u, 0xff00ff00u);
    wr32(r13 + 0x214u, param_12);
    wr32(r13 + 0x218u, 0xff000000u);
    wr32(r13 + 0x21cu, param_10);

    /* stack arguments for fn_8c076dda, built at S = sp - 32 */
    wr32(sp - 0x04u, param_12);
    wr32(sp - 0x08u, param_11);
    wr32(sp - 0x0cu, 0u);
    wr32(sp - 0x10u, 0u);
    wr32(sp - 0x14u, 0x8c0a276cu);
    wr32(sp - 0x18u, param_7);
    wr32(sp - 0x1cu, param_6);
    wr32(sp - 0x20u, param_5);

    a.r[0] = param_1;
    a.r[1] = param_2;
    a.r[2] = param_3;
    a.r[3] = param_4;
    a.fr[0] = 0.0f;
    a.fr[1] = 0.0f;
    a.fr[2] = 0.0f;
    a.fr[3] = 0.0f;
    a.fr[4] = 0.0f;
    a.fr[5] = 0.0f;
    a.fr[6] = 0.0f;
    a.fr[7] = 0.0f;
    a.s[0] = param_5;
    a.s[1] = param_6;
    a.s[2] = param_7;
    a.s[3] = 0x8c0a276cu;
    a.s[4] = 0u;
    a.s[5] = 0u;
    a.s[6] = param_11;
    a.s[7] = param_12;
    a.rlo[0] = 0u;
    a.rlo[1] = 0u;
    a.rlo[2] = 0u;
    a.rlo[3] = 0u;
    v = tc_call(0x8c076dda, &a);

    wr32(r13 + 0x230u, v);
    r3 = rd32(r13 + 0x230u);
    if (r3 != 0u) {
        goto L712;
    }

    /* 8c0766da */
    r10 = r13 + 0x234u;
    if (rd32(r10) != 0u) {
        v = rd32(r10);
        (void)call_r1(0x8c04f102, v);
        wr32(r10, 0u);
    }
    /* 8c0766ea */
    r10 = r13 + 0x240u;
    if (rd32(r10) != 0u) {
        v = rd32(r10);
        (void)call_r1(0x8c04f102, v);
        wr32(r10, 0u);
    }
    /* 8c0766fa */
    r10 = r13 + 0x24cu;
    if (rd32(r10) == 0u) {
        goto L70a;
    }
    v = rd32(r10);
    (void)call_r1(0x8c04f102, v);
    wr32(r10, 0u);

L70a:
    /* 8c07670a */
    (void)call_r1(0x8c04f102, r13);
    return 0;

L712:
    /* 8c076712 */
    wr32(r3 + 0x34u, r13);
    wr32(r13 + 0x228u, param_2);
    wr32(r13 + 0x22cu, param_1);
    (void)call_r3(0x8c07b554, param_1, param_2, 0x8c0764e4u);
    (void)call_r3(0x8c0761f6, r13, param_8, param_9);
    return (s32)r13;
}
