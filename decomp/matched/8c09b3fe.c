#include "tc_rt.h"

static u32 call_r45(u32 target, u32 r4v, u32 r5v)
{
    TcArgs t = {{0, 0, 0, 0},
                {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                {0, 0, 0, 0, 0, 0, 0, 0},
                {0, 0, 0, 0}};
    t.r[0] = r4v;
    t.r[1] = r5v;
    return tc_call(target, &t);
}

static void call_67c2c(u32 r4v, u32 r0v, u32 r1v, u32 r2v)
{
    TcArgs t = {{0, 0, 0, 0},
                {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                {0, 0, 0, 0, 0, 0, 0, 0},
                {0, 0, 0, 0}};
    t.r[0] = r4v;
    t.rlo[0] = r0v;
    t.rlo[1] = r1v;
    t.rlo[2] = r2v;
    t.rlo[3] = 0x8c067c2cu;
    (void)tc_call(0x8c067c2cu, &t);
}

/* Counter-driven xor step: bumps the counter at +0x1044 and the index at +0x10fc,
 * returns (byte at old counter) ^ (byte at +0x10f8 + (old index & 3)), low 8 bits. */
static u32 xor_step(u32 b)
{
    u32 c;
    u32 d;
    u32 x;
    c = rd32(b + 0x1044u);
    wr32(b + 0x1044u, c + 1u);
    d = rd32(b + 0x10fcu);
    wr32(b + 0x10fcu, d + 1u);
    x = (u32)rd8(c) ^ (u32)rd8(b + 0x10f8u + (d & 3u));
    return x & 0xffu;
}

/* do { r4++; bump +0x1044 and +0x10fc } while (r4 < byte at +off); returns final r4 (0 if no loop). */
static u32 count_loop(u32 b, u32 off)
{
    u32 r4 = 0u;
    u32 lim;
    u32 c;
    u32 d;
    lim = (u32)rd8(b + off);
    if (lim == 0u) {
        return 0u;
    }
    do {
        r4 += 1u;
        c = rd32(b + 0x1044u);
        wr32(b + 0x1044u, c + 1u);
        d = rd32(b + 0x10fcu);
        wr32(b + 0x10fcu, d + 1u);
        lim = (u32)rd8(b + off);
    } while (r4 < lim);
    return r4;
}

u32 fn_8c09b3fe(s32 param_1)
{
    u32 b = (u32)param_1;
    s32 r4;
    u32 x;
    u32 v;
    u32 w;
    u32 r4u;

    r4 = (s32)call_r45(0x8c09b3b0u, b, 0xa0000108u);
    if (r4 >= 0) {
        wr8(b + 0x1110u, (u8)0u);
    } else {
        r4 = (s32)call_r45(0x8c09b3b0u, b, 0xa000010cu);
        if (r4 >= 0) {
            wr8(b + 0x1110u, (u8)1u);
        } else {
            r4 = (s32)call_r45(0x8c09b3b0u, b, 0xa0000110u);
            if (r4 >= 0) {
                wr8(b + 0x1110u, (u8)2u);
            } else {
                r4 = (s32)call_r45(0x8c09b3b0u, b, 0xa0000111u);
                if (r4 >= 0) {
                    wr8(b + 0x1110u, (u8)3u);
                } else {
                    r4 = (s32)call_r45(0x8c09b3b0u, b, 0xa0000115u);
                    if (r4 < 0) {
                        return 0xffffffffu;
                    }
                    wr8(b + 0x1110u, (u8)4u);
                }
            }
        }
    }

    if ((u32)rd8(b + 0x1110u) < 4u) {
        wr32(b + 0x10f8u, 0u);
    }

    if (r4 == 0) {
        return 0u;
    }

    x = call_r45(0x8c09b366u, b, 0u);
    wr16(b + 0x50u, (u16)x);
    wr16(b + 0x16u, (u16)x);
    wr16(b + 0x0eu, (u16)x);

    x = call_r45(0x8c09b366u, b, 0u);
    wr16(b + 0x52u, (u16)x);
    wr16(b + 0x14u, (u16)x);
    wr16(b + 0x0cu, (u16)x);

    v = xor_step(b);
    wr8(b + 0x58u, (u8)v);
    v = xor_step(b);
    wr8(b + 0x59u, (u8)v);

    x = call_r45(0x8c09b366u, b, 0u);
    wr16(b + 0x5au, (u16)x);

    v = xor_step(b);
    wr8(b + 0x5cu, (u8)v);
    call_67c2c(b, ((u32)(u8)v != 1u) ? 1u : 0u, 0x401u, b + 4u);

    wr8(b + 7u, (u8)(rd8(b + 7u) | 1u));
    wr8(b + 7u, (u8)(rd8(b + 7u) | 2u));

    if ((u32)rd8(b + 0x1110u) != 4u) {
        return 0u;
    }

    x = call_r45(0x8c09b366u, b, 0u);
    wr16(b + 0x1104u, (u16)x);

    v = xor_step(b);
    wr8(b + 0x1106u, (u8)v);

    w = (u32)rd16(b + 0x1104u);
    call_67c2c(b, (w != 1u) ? 1u : 0u, 0x601u, b + 4u);

    r4u = count_loop(b, 0x1106u);

    v = xor_step(b);
    wr8(b + 0x1107u, (u8)v);
    call_67c2c(r4u, (u32)rd8(b + 0x1107u) & 1u, 0x701u, b + 4u);

    if (((u32)rd8(b + 0x1107u) & 2u) == 0u) {
        wr8(b + 7u, (u8)(rd8(b + 7u) | 1u));
    }

    v = xor_step(b);
    wr8(b + 0x1108u, (u8)v);
    (void)count_loop(b, 0x1108u);

    x = call_r45(0x8c09b2ceu, b, 0u);
    wr32(b + 0x110cu, x);

    return 0u;
}
