#include "tc_rt.h"

/* Builds the argument block for a call with integer registers r4..r7 and no stack words. */
static TcArgs mk_args(u32 r0, u32 r1, u32 r2, u32 r3)
{
    TcArgs t;
    u32 i;
    t.r[0] = r0;
    t.r[1] = r1;
    t.r[2] = r2;
    t.r[3] = r3;
    for (i = 0u; i < 8u; i++) {
        t.fr[i] = 0.0f;
        t.s[i] = 0u;
    }
    for (i = 0u; i < 4u; i++) {
        t.rlo[i] = 0u;
    }
    return t;
}

/* Stack arguments s0..s7 = the words at base+0 .. base+28 (the callee's @(4N,r15) at the call). */
static void load_stack(TcArgs *t, u32 base)
{
    u32 i;
    for (i = 0u; i < 8u; i++) {
        t->s[i] = rd32(base + 4u * i);
    }
}

/* Copies 12 words (0x30 bytes), two at a time: both words of a pair are read before they are written. */
static void copy_pairs(u32 dst, u32 src)
{
    u32 o;
    for (o = 0u; o < 0x30u; o += 8u) {
        u32 w0 = rd32(src + o);
        u32 w1 = rd32(src + o + 4u);
        wr32(dst + o, w0);
        wr32(dst + o + 4u, w1);
    }
}

void fn_8c03ec88(s32 param_1)
{
    u32 sp = 0x8cffdfb4u;   /* r15 after the prologue: 0x8cffe000 - 0x14 - 0x38 */
    u32 sp2 = 0x8cffdf84u;  /* r15 after the 0x30-byte argument frame is opened */
    u32 r11 = (u32)param_1;
    u32 b = 0x8c0d5904u + r11 * 620u;
    TcArgs a;
    u32 src;
    u32 r12;
    u32 r10;
    u32 y;
    u32 x;
    u32 v64;
    u32 v68;
    u32 v70;
    u32 v6c;
    u32 q;

    a = mk_args(b + 12u, 0u, 0u, 0u);
    (void)tc_call(0x8c060f04u, &a);

    if (rd32(0x8c0a5ac4u) != 0u && (s32)rd32(0x8c0a72f4u) > 1) {
        v68 = rd32(b + 0x68u);
        wr32(sp, v68);
        v70 = rd32(b + 0x70u);
        v64 = rd32(b + 0x64u);
        wr32(sp + 4u, v64);
        v6c = rd32(b + 0x6cu);
        sh4_set_r(14, sh4_r(14));
        a = mk_args(v64, v68, v64 + v6c, v68 + v70);
        (void)tc_call(0x8c058466u, &a);
    }

    q = rd32(b + 0x94u);
    if (q != 0u) {
        /* path A: copy a 12-word block, then a second block from the pointer at [q+0x108] */
        src = rd32(q + 0x108u);
        copy_pairs(b + 0x154u, b + 0x184u);
        copy_pairs(b + 0x184u, src);
        a = mk_args(b + 0x184u, 0u, 0u, 0u);
        (void)tc_call(0x8c0610f6u, &a);
    } else {
        /* path B */
        r12 = rd32(b + 0x84u);
        if (r12 != 0u) {
            r10 = rd32(r12 + 0x10cu);
            copy_pairs(b + 0x154u, b + 0x184u);
            y = rd32(b + 0x23cu);
            if ((s32)y <= 0) {
                y = rd32(r10 + 0x2b8u);
            }
            a = mk_args(r12, sp + 8u, rd32(r10 + 0x2b4u), y);
            (void)tc_call(0x8c03af80u, &a);
            x = rd32(rd32(r12 + 0x100u));
            copy_pairs(sp2, sp + 8u);
            a = mk_args(r11, 0u, 0u, 0u);
            load_stack(&a, sp2);
            if (x == 10u) {
                (void)tc_call(0x8c0117f4u, &a);
            } else if (x == 11u) {
                (void)tc_call(0x8c011f6cu, &a);
            } else {
                (void)tc_call(0x8c012378u, &a);
            }
        }
    }
}
