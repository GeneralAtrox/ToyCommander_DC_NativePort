#include "tc_rt.h"

/* Copies the 12 words at src+0x00..src+0x2c to dst+0x00..dst+0x2c,
 * reading and writing each pair in the original order. */
static void copy_block(u32 dst, u32 src)
{
    u32 k;
    u32 w0;
    u32 w1;

    for (k = 0u; k < 0x30u; k += 8u) {
        w0 = rd32(src + k);
        w1 = rd32(src + k + 4u);
        wr32(dst + k, w0);
        wr32(dst + k + 4u, w1);
    }
}

static TcArgs make_args(u32 r4, u32 r5, u32 r6)
{
    TcArgs a = {0};

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    return a;
}

static void set_fr(TcArgs *a, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8, f32 f9)
{
    a->fr[0] = f4;
    a->fr[1] = f5;
    a->fr[2] = f6;
    a->fr[3] = f7;
    a->fr[4] = f8;
    a->fr[5] = f9;
}

void fn_8c01a180(s32 param_3, u32 param_4)
{
    /* r4 = S and r5 = P at entry. r15 = 0x8cffe000 at entry; the prologue pushes
       7 words (0x1c) and subtracts 0xa8, so the frame base is F = 0x8cffe000 - 0xc4. */
    u32 P = param_4;
    u32 S = (u32)param_3;
    u32 F = 0x8cffdf3cu;
    u32 flags;
    u32 q;
    u32 r8;
    u32 r9;
    u32 blk;
    u32 r6v;
    u32 r7v;
    s32 lo;
    s32 hi;
    s32 n;
    s32 t;
    f32 f0;
    f32 f3;
    f32 f4;
    f32 f5;
    f32 f6;
    f32 f7;
    f32 f8;
    f32 f9;
    TcArgs a;

    flags = rd32(P);
    if ((flags & 8u) == 0u) {
        /* 0x8c01a39c */
        if ((rd32(P) & 2u) != 0u) {
            a = make_args(P + 0x44u, rd32(P + 0x40u), 0u);
            (void)tc_call(0x8c014a74u, &a);
        }
        if ((rd32(P) & 1u) != 0u) {
            a = make_args(P + 0x1cu, rd32(P + 0x18u), 0u);
            (void)tc_call(0x8c014a74u, &a);
        }
        return;
    }

    /* 0x8c01a1a2 */
    q = rd32(P + 4u);
    r8 = rd32(q + 0x108u);
    r9 = rd32(S + 0x108u);

    if ((flags & 2u) != 0u) {
        /* 0x8c01a1b6: copy a 0x34-byte record into the frame and add three vectors */
        blk = rd32(P + 0x30u) * 0x34u + rd32(r9 + 0x48u);
        copy_block(F + 0x78u, blk);
        f7 = rdf32(F + 0x9cu);
        f8 = rdf32(r9 + 0x24u);
        f5 = rdf32(F + 0xa0u);
        f9 = rdf32(r9 + 0x28u);
        f7 = f7 + f8;
        f6 = rdf32(F + 0xa4u);
        f4 = rdf32(r9 + 0x2cu);
        f5 = f5 + f9;
        f6 = f6 + f4;
        wrf32(F + 0xa4u, f6);
        wrf32(F + 0xa0u, f5);
        wrf32(F + 0x9cu, f7);

        a = make_args(F + 0x6cu, F + 0x78u, r8 + 0x24u);
        set_fr(&a, f4, f5, f6, f7, f8, f9);
        (void)tc_call(0x8c06327eu, &a);

        a = make_args(F + 0x30u, r9, rd32(P + 0x34u));
        (void)tc_call(0x8c0113b8u, &a);

        a = make_args(F + 0x60u, F + 0x78u, F + 0x54u);
        (void)tc_call(0x8c06327eu, &a);

        a = make_args(F + 0x60u, F + 0x6cu, F + 0x54u);
        f0 = tc_callf(0x8c01a076u, &a);
        f3 = rdf32(0x8c01a29cu);
        f0 = f0 * f3;
        t = sh4_ftrc(f0);
        r6v = rd32(P + 0x50u) + (u32)t;

        if ((rd32(P) & 0x10u) != 0u) {
            /* clamp the offset to a signed 16-bit window [lo, hi] */
            n = (s32)(0x10000u - (r6v & 0xffffu));
            r7v = rd32(P + 0x3cu);
            if (n > 0x8000) {
                n = n - 0x10000;
            }
            lo = (s32)rd32(P + 0x38u);
            hi = (s32)r7v;
            if (n > hi) {
                n = hi;
            } else if (n < lo) {
                n = lo;
            }
            r6v = 0u - (u32)n;
            a = make_args(P + 0x44u, rd32(P + 0x40u), r6v);
            a.r[3] = r7v;
            (void)tc_call(0x8c014a74u, &a);
        } else {
            /* 0x8c01a390 */
            a = make_args(P + 0x44u, rd32(P + 0x40u), r6v);
            (void)tc_call(0x8c014a74u, &a);
        }
    }

    /* 0x8c01a2b6 */
    if ((rd32(P) & 1u) != 0u) {
        /* 0x8c01a2c0: same pattern for the second record at P+8 */
        blk = rd32(P + 8u) * 0x34u + rd32(r9 + 0x48u);
        copy_block(F + 0x30u, blk);
        f6 = rdf32(F + 0x54u);
        f9 = rdf32(r9 + 0x24u);
        f5 = rdf32(F + 0x58u);
        f8 = rdf32(r9 + 0x28u);
        f6 = f6 + f9;
        f7 = rdf32(F + 0x5cu);
        f4 = rdf32(r9 + 0x2cu);
        f5 = f5 + f8;
        f7 = f7 + f4;
        wrf32(F + 0x5cu, f7);
        wrf32(F + 0x58u, f5);
        wrf32(F + 0x54u, f6);

        a = make_args(F + 0x6cu, F + 0x30u, r8 + 0x24u);
        set_fr(&a, f4, f5, f6, f7, f8, f9);
        (void)tc_call(0x8c06327eu, &a);

        a = make_args(F, r9, rd32(P + 0xcu));
        (void)tc_call(0x8c0113b8u, &a);

        a = make_args(F + 0x60u, F + 0x30u, F + 0x24u);
        (void)tc_call(0x8c06327eu, &a);

        a = make_args(F + 0x60u, F + 0x6cu, F + 0x24u);
        f0 = tc_callf(0x8c019f7cu, &a);
        f3 = rdf32(0x8c01a3e4u);
        f0 = f0 * f3;
        t = sh4_ftrc(f0);
        r6v = rd32(P + 0x28u) + (u32)t;

        if ((rd32(P) & 0x20u) != 0u) {
            /* 0x8c01a370: clamp the offset to a signed 16-bit window [lo, hi] */
            n = (s32)(r6v & 0xffffu);
            r7v = rd32(P + 0x14u);
            if (n > 0x8000) {
                n = n - 0x10000;
            }
            lo = (s32)rd32(P + 0x10u);
            hi = (s32)r7v;
            if (n > hi) {
                n = hi;
            } else if (n < lo) {
                n = lo;
            }
            r6v = (u32)n;
            a = make_args(P + 0x1cu, rd32(P + 0x18u), r6v);
            a.r[3] = r7v;
            (void)tc_call(0x8c014a74u, &a);
        } else {
            /* 0x8c01a390 */
            a = make_args(P + 0x1cu, rd32(P + 0x18u), r6v);
            (void)tc_call(0x8c014a74u, &a);
        }
    }
}
