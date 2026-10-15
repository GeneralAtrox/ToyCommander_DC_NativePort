#include "tc_rt.h"

/* Copies count words from src to dst in ascending address order, like the original mov.l pairs. */
static void copy_words(u32 dst, u32 src, u32 count)
{
    u32 i;
    for (i = 0; i < count; i++) {
        wr32(dst + 4u * i, rd32(src + 4u * i));
    }
}

/* Sets the argument registers r4..r7 and the stack words @(0,r15)..@(28,r15) for a call. */
static void fill_args(TcArgs *a, u32 r4, u32 r5, u32 r6, u32 r7, u32 sp)
{
    u32 i;
    a->r[0] = r4;
    a->r[1] = r5;
    a->r[2] = r6;
    a->r[3] = r7;
    for (i = 0; i < 8; i++) {
        a->fr[i] = 0.0f;
        a->s[i] = rd32(sp + 4u * i);
    }
}

void fn_8c04916a(s32 param_1, s32 param_2, s32 param_3, s32 param_4)
{
    /* r15 is 0x8cffe000 at entry; the prologue pushes 7 registers (0x1c) and subtracts 0x3c. */
    const u32 sp = 0x8cffe000u - 0x58u;
    const u32 g = 0x8c0c78a0u;
    const u32 buf = sp + 0xcu;
    const u32 r7v = (u32)param_4 + 5u;
    u32 rec;
    u32 b;
    u32 r12;
    u32 t2;
    u32 t3;
    u32 src;
    u32 res1;
    TcArgs a;

    if (param_2 == 0) {
        return;
    }

    rec = rd32(rd32(rd32(g) + 0x1c8u) + 4u * ((u32)param_1 - 1u));
    b = rec + 0x254u;
    r12 = b + 0x24u;

    if ((rd32(b + 4u) & 4u) == 0u) {
        wr32(r12 + 8u, 0u);
    }
    if ((rd32(b + 4u) & 0x40u) == 0u) {
        wr32(b + 4u, 0u);
    } else {
        wr32(b + 4u, 0x40u);
    }
    wr32(b + 4u, rd32(b + 4u) | r7v);

    wr32(b, (u32)param_2);
    wr32(b + 0xcu, 0u);
    wr32(b + 0x10u, 0xffffffffu);
    wr32(sp + 8u, (u32)param_2);
    t2 = rd32(rd32(g) + 336u);
    wr32(sp + 4u, t2);
    t3 = rd32(t2 + 4u * ((u32)param_2 - 1u));
    wr32(sp, t3);
    wr32(b + 8u, t3 + (u32)param_3);

    fill_args(&a, rec, (u32)param_2, (u32)param_3, r7v, sp);
    tc_call(0x8c03583cu, &a);

    if ((s32)rd32(rd32(rec + 0x100u)) >= 5) {
        src = rd32(rec + 0x108u);
        if (rd32(src + 0x34u) != 0u) {
            if ((rd8(src + 0x30u) & 1u) == 0u) {
                copy_words(buf + 0x24u, src + 0x24u, 3u);
            } else {
                fill_args(&a, src, (u32)param_2, (u32)param_3, r7v, sp);
                tc_callf(0x8c061498u, &a);
                fill_args(&a, rd32(src + 0x34u) + 12u, (u32)param_2, (u32)param_3, r7v, sp);
                tc_callf(0x8c061c58u, &a);
                fill_args(&a, buf + 0x24u, (u32)param_2, (u32)param_3, r7v, sp);
                tc_call(0x8c061488u, &a);
            }
        }
        copy_words(buf, src, 9u);
        if (rd32(b + 0x20u) == 0u) {
            wr32(b + 0x20u, src);
        }
    } else {
        src = rd32(rec + 0x108u);
        copy_words(buf, src, 12u);
        if (rd32(b + 0x20u) == 0u) {
            wr32(b + 0x20u, src);
        }
    }

    copy_words(r12 + 0x54u, buf, 12u);
    copy_words(r12 + 0x84u, buf, 12u);

    fill_args(&a, r12 + 0xb4u, rd32(b), rd32(b + 8u), r7v, sp);
    res1 = tc_call(0x8c048ad8u, &a);
    if (res1 == 0u) {
        copy_words(r12 + 0xe4u, buf, 12u);
        copy_words(r12 + 0xb4u, buf, 12u);
    } else {
        u32 res2;
        fill_args(&a, r12 + 0xe4u, rd32(b), res1, r7v, sp);
        res2 = tc_call(0x8c048ad8u, &a);
        if (res2 == 0u) {
            copy_words(r12 + 0xe4u, r12 + 0xb4u, 12u);
        }
    }

    fill_args(&a, r12, rd32(b), res1, r7v, sp);
    tc_call(0x8c042920u, &a);
}
