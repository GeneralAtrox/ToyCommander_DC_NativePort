#include "tc_rt.h"

/* Reinterpret the bits of fr4 (passed as u32) as a float, bit-exact. */
static f32 bits_to_f32(u32 bits)
{
    union {
        u32 u;
        f32 f;
    } c;
    c.u = bits;
    return c.f;
}

/* jsr 0x8c075810: r4, r5, fr4 are its compared arguments. */
static void call_f(u32 a0, u32 a1, f32 f0)
{
    TcArgs a;
    u32 i;
    a.r[0] = a0;
    a.r[1] = a1;
    a.r[2] = 0u;
    a.r[3] = 0u;
    a.fr[0] = f0;
    for (i = 1u; i < 8u; i++) {
        a.fr[i] = 0.0f;
    }
    for (i = 0u; i < 8u; i++) {
        a.s[i] = 0u;
    }
    for (i = 0u; i < 4u; i++) {
        a.rlo[i] = 0u;
    }
    (void)tc_call(0x8c075810u, &a);
}

/* bsr 0x8c0702b0: r4..r7 are its compared arguments. */
static void call_b(u32 a0, u32 a1, u32 a2, u32 a3)
{
    TcArgs a;
    u32 i;
    a.r[0] = a0;
    a.r[1] = a1;
    a.r[2] = a2;
    a.r[3] = a3;
    for (i = 0u; i < 8u; i++) {
        a.fr[i] = 0.0f;
        a.s[i] = 0u;
    }
    for (i = 0u; i < 4u; i++) {
        a.rlo[i] = 0u;
    }
    (void)tc_call(0x8c0702b0u, &a);
}

void fn_8c070626(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5)
{
    u32 r0, r1, r2, r3, r4, r5, r6, r7;
    f32 fr4;

    fr4 = bits_to_f32(param_1);

    r3 = 0x8c110df4u;
    r0 = rd32(r3);
    r0 = r0 ^ 1u;
    wr32(r3, r0);

    r3 = rd32(param_2);
    r2 = rd32(0x8c110de4u);
    r1 = rd32(param_2 + 4u);
    wr32(r2, r3);
    wr32(r2 + 4u, r1);
    r3 = rd32(param_2 + 8u);
    r1 = rd32(param_2 + 12u);
    wr32(r2 + 8u, r3);
    wr32(r2 + 12u, r1);

    r4 = rd32(0x8c110de4u);
    r3 = rd32(0x8c110de8u);
    wr32(0x8c110de4u, r3);
    r2 = rd32(0x8c110decu);
    wr32(0x8c110de8u, r2);
    wr32(0x8c110decu, r4);

    r4 = rd32(0x8c110da8u);
    r3 = rd32(0x8c110dacu);
    wr32(0x8c110da8u, r3);
    r3 = r4;
    r2 = rd32(0x8c110db0u);
    wr32(0x8c110dacu, r2);
    wr32(0x8c110db0u, r4);

    r2 = rd32(param_5);
    r1 = rd32(param_5 + 4u);
    wr32(r3, r2);
    wr32(r3 + 4u, r1);
    r2 = rd32(param_5 + 8u);
    wr32(r3 + 8u, r2);

    r3 = rd32(param_4);
    r0 = rd32(0x8c110db0u);
    r2 = rd32(param_4 + 4u);
    wr32(r0 + 12u, r3);
    wr32(r0 + 16u, r2);
    r3 = rd32(param_4 + 8u);
    wr32(r0 + 20u, r3);

    r3 = rd32(param_3);
    r2 = rd32(param_3 + 4u);
    r1 = rd32(0x8c110db0u);
    wr32(r1 + 24u, r3);
    wr32(r1 + 28u, r2);

    r1 = 32u;
    r0 = rd32(0x8c110db0u);
    wr32(r0 + r1, param_1);

    r2 = rd32(0x8c110decu);
    r4 = rd32(0x8c110df0u);
    r5 = rd32(r2 + 12u);
    r4 = r4 >> 1;
    if ((s32)r5 < 0) {
        r4 = r4 | 4u;
    }
    wr32(0x8c110df0u, r4);
    r0 = r4;
    if (r0 == 7u) {
        return;
    }

    r5 = rd32(0x8c110da8u);
    r0 = rd32(0x8c110df0u);
    r0 = r0 & 3u;
    r4 = rd32(0x8c110de4u);
    if (r0 == 0u) {
        call_f(r4, r5, fr4);
        r5 = rd32(0x8c110dacu);
        r4 = rd32(0x8c110de8u);
        call_f(r4, r5, fr4);
        r3 = rd32(0x8c110df0u);
        if (r3 != 0u) {
            wr32(0x8c0a89a0u, 0x8c070540u);
            return;
        }
        r5 = rd32(0x8c110db0u);
        r4 = rd32(0x8c110decu);
        call_f(r4, r5, fr4);
        wr32(0x8c0a89a0u, 0x8c070340u);
        return;
    } else if (r0 == 1u) {
        r7 = rd32(0x8c110dacu);
        r6 = rd32(0x8c110de8u);
        call_b(r4, r5, r6, r7);
        r5 = rd32(0x8c110dacu);
        r4 = rd32(0x8c110de8u);
        call_f(r4, r5, fr4);
    } else if (r0 == 2u) {
        call_f(r4, r5, fr4);
        r5 = rd32(0x8c110dacu);
        r6 = rd32(0x8c110de4u);
        r7 = rd32(0x8c110da8u);
        r4 = rd32(0x8c110de8u);
        call_b(r4, r5, r6, r7);
    }
    wr32(0x8c0a89a0u, 0x8c070540u);
}
