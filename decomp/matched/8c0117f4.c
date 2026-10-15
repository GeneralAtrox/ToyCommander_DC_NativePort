#include "tc_rt.h"

/* Bit-level view of an f32, used by the fsqrt helper below. */
static u32 f32_to_bits(f32 x)
{
    union {
        f32 f;
        u32 u;
    } v;

    v.f = x;
    return v.u;
}

static f32 f32_from_bits(u32 bits)
{
    union {
        f32 f;
        u32 u;
    } v;

    v.u = bits;
    return v.f;
}

/* Floor square root of n. On return *rem = n - root*root. */
static uint64_t isqrt_u64(uint64_t n, uint64_t *rem)
{
    uint64_t root = 0;
    uint64_t bit = (uint64_t)1 << 62;

    while (bit > n) {
        bit >>= 2;
    }
    while (bit != 0) {
        if (n >= root + bit) {
            n -= root + bit;
            root = (root >> 1) + bit;
        } else {
            root >>= 1;
        }
        bit >>= 2;
    }
    *rem = n;
    return root;
}

/* fsqrt: correctly rounded single-precision square root, round to nearest even.
 * Denormal inputs are treated as zero (SH-4 DN). Negative inputs give the SH-4 default NaN. */
static f32 sh4_fsqrt(f32 x)
{
    u32 bits = f32_to_bits(x);
    u32 ebits = (bits >> 23) & 0xffu;
    u32 man = bits & 0x7fffffu;
    s32 k;
    s32 kh;
    s32 p;
    uint64_t m;
    uint64_t root;
    uint64_t rem = 0;
    uint64_t q;
    uint64_t low;
    uint64_t lowmask;
    u32 len = 0;
    u32 shift;
    u32 half;

    if (ebits == 0xffu) {
        if (man != 0u) {
            return f32_from_bits(bits | 0x400000u);
        }
        if (bits & 0x80000000u) {
            return f32_from_bits(0x7fbfffffu);
        }
        return x;
    }
    if (bits & 0x80000000u) {
        if ((bits & 0x7fffffffu) == 0u) {
            return x;
        }
        return f32_from_bits(0x7fbfffffu);
    }
    if (ebits == 0u) {
        return f32_from_bits(0u);
    }

    /* x = M * 2^k with M = 1.man scaled to an integer; make k even. */
    k = (s32)ebits - 150;
    m = (uint64_t)(0x800000u | man);
    if (k & 1) {
        m <<= 1;
        k -= 1;
    }
    m <<= 28;
    root = isqrt_u64(m, &rem);
    kh = k / 2;

    while ((root >> len) != 0) {
        len++;
    }
    shift = len - 24;
    q = root >> shift;
    half = (u32)((root >> (shift - 1)) & 1);
    lowmask = ((uint64_t)1 << (shift - 1)) - 1;
    low = root & lowmask;
    if (half != 0u && (low != 0 || rem != 0 || (q & 1) != 0)) {
        q += 1;
    }
    if (q == ((uint64_t)1 << 24)) {
        q >>= 1;
        shift += 1;
    }
    p = (s32)shift + kh - 14;
    return f32_from_bits(((u32)(p + 150) << 23) | ((u32)q & 0x7fffffu));
}

static void set_r(TcArgs *a, u32 r4, u32 r5, u32 r6, u32 r7)
{
    a->r[0] = r4;
    a->r[1] = r5;
    a->r[2] = r6;
    a->r[3] = r7;
}

static void set_fr(TcArgs *a, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8, f32 f9, f32 f10, f32 f11)
{
    a->fr[0] = f4;
    a->fr[1] = f5;
    a->fr[2] = f6;
    a->fr[3] = f7;
    a->fr[4] = f8;
    a->fr[5] = f9;
    a->fr[6] = f10;
    a->fr[7] = f11;
}

static void set_s(TcArgs *a, u32 sp)
{
    u32 i;

    for (i = 0; i < 8; i++) {
        a->s[i] = rd32(sp + 4u * i);
    }
}

void fn_8c0117f4(s32 param_r4, u32 param_s0, u32 param_s1, u32 param_s2, u32 param_s3, u32 param_s4, u32 param_s5, u32 param_s6, u32 param_s7)
{
    TcArgs a;
    u32 r0 = 0u, r1 = 0u, r2 = 0u, r3 = 0u;
    u32 r4 = (u32)param_r4, r5 = 0u, r6 = 0u, r7 = 0u;
    u32 r8 = 0u, r9 = 0u, r10 = 0u, r11 = 0u, r12 = 0u, r13 = 0u;
    u32 r15 = 0x8cffe000u;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f;
    f32 fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f;
    f32 fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f, fr11 = 0.0f;
    f32 ft = 0.0f;
    u32 fpul = 0u;
    int t = 0;

    /* The stack arguments are read from guest memory where the original reads them. */
    (void)param_s0;
    (void)param_s1;
    (void)param_s2;
    (void)param_s3;
    (void)param_s4;
    (void)param_s5;
    (void)param_s6;
    (void)param_s7;

    /* 8c0117f4: prologue. PR is not modelled: its slot is left as it is. */
    r15 -= 4u;
    wr32(r15, r13);
    r15 -= 4u;
    wr32(r15, r12);
    r15 -= 4u;
    wr32(r15, r11);
    r15 -= 4u;
    wr32(r15, r10);
    r15 -= 4u;
    wr32(r15, r9);
    r15 -= 4u;
    wr32(r15, r8);
    r15 -= 4u;
    r0 = 0xffffff24u;
    r15 += r0;
    r3 = 0x26cu;
    r2 = r4;
    r1 = 0x8c0d5904u;
    r8 = r2 * r3;
    r0 = 0x84u;
    r5 = 0xd8u;
    wr32(r15 + 0x24u, r4);
    r4 = 0xb8u;
    r8 += r1;
    r11 = rd32(r8 + r0);
    r0 = 0x108u;
    r12 = rd32(r11 + r0);
    r0 += 4u;
    r3 = rd32(r11 + r0);
    r5 += r3;
    wr32(r15, r3);
    r3 = 0x8c062310u;
    r4 += r15;
    set_r(&a, r4, r5, r6, r7);
    set_fr(&a, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
    set_s(&a, r15);
    r0 = tc_call(0x8c062310u, &a);

    /* 8c011833 */
    r13 = 0xa8u;
    r5 = r12;
    r4 = 0x11cu;
    r10 = r12;
    r2 = 0x8c061378u;
    r13 += r12;
    r5 += 0x24u;
    r4 += r15;
    set_r(&a, r4, r5, r6, r7);
    set_fr(&a, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
    set_s(&a, r15);
    fr0 = tc_callf(0x8c061378u, &a);

    /* 8c011840 */
    fr0 = sh4_fsqrt(fr0);
    r0 = 0x2cu;
    r3 = 0x8c061394u;
    wrf32(r0 + r15, fr0);
    r0 = 0x20u;
    fr6 = rdf32(r0 + r10);
    r0 = 0x14u;
    fr5 = rdf32(r0 + r10);
    r0 = 0x8u;
    fr4 = rdf32(r0 + r10);
    r4 = r13;
    set_r(&a, r4, r5, r6, r7);
    set_fr(&a, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
    set_s(&a, r15);
    fr0 = tc_callf(0x8c061394u, &a);

    /* 8c011858 */
    fr3 = 0.0f;
    t = (fr3 > fr0);
    if (!t) goto L_888;
    r0 = 0x2ccu;
    r2 = rd32(r15);
    goto L_88c;

L_888:
    r0 = 0x2d0u;
    r2 = rd32(r15);

L_88c:
    r4 = 0x11cu;
    r6 = r10;
    r6 += 0x24u;
    r7 = 0x88u;
    r4 += r15;
    fr2 = rdf32(r0 + r2);
    r7 += r15;
    r2 = 0x8c0612f4u;
    r5 = r7;
    r5 += 8u;
    r0 = 0x28u;
    wrf32(r0 + r15, fr2);
    fr8 = rdf32(r4);
    r4 += 4u;
    fr6 = rdf32(r6);
    r6 += 4u;
    fr9 = rdf32(r4);
    r4 += 4u;
    fr7 = rdf32(r6);
    r6 += 4u;
    fr8 = fr8 - fr6;
    fr5 = rdf32(r4);
    fr4 = rdf32(r6);
    fr9 = fr9 - fr7;
    r4 = 0x88u;
    fr5 = fr5 - fr4;
    wrf32(r5, fr5);
    r5 -= 4u;
    wrf32(r5, fr9);
    r5 = 0x88u;
    wrf32(r7, fr8);
    r5 += r15;
    r4 += r15;
    set_r(&a, r4, r5, r6, r7);
    set_fr(&a, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
    set_s(&a, r15);
    r0 = tc_call(0x8c0612f4u, &a);

    /* 8c0118c6 */
    r4 = 0x88u;
    r5 = r13;
    r9 = 0x8c0612ccu;
    r4 += r15;
    set_r(&a, r4, r5, r6, r7);
    set_fr(&a, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
    set_s(&a, r15);
    fr0 = tc_callf(0x8c0612ccu, &a);

    /* 8c0118d0 */
    r0 = 0x28u;
    r4 = 0x88u;
    fr3 = rdf32(r0 + r15);
    r0 = 0x28u;
    r4 += r15;
    r6 = 0x88u;
    fr0 = fr0 / fr3;
    r2 = 0x8c062d5au;
    r6 += r15;
    r5 = r6;
    r5 += 8u;
    wrf32(r0 + r15, fr0);
    r0 = 0x8c0119fcu;
    fr3 = rdf32(r0);
    r0 = 0x2cu;
    fr7 = rdf32(r0 + r15);
    fr0 = fr0 * fr3;
    fr6 = rdf32(r4);
    r4 += 4u;
    fr5 = rdf32(r4);
    r4 += 4u;
    fr7 = fr7 - fr0;
    fr4 = rdf32(r4);
    r4 = 0x88u;
    fr4 = fr4 * fr7;
    fr6 = fr6 * fr7;
    fr5 = fr5 * fr7;
    wrf32(r5, fr4);
    r5 -= 4u;
    wrf32(r5, fr5);
    wrf32(r6, fr6);
    r5 = 0xf8u;
    r6 = 0x88u;
    r5 += r15;
    r6 += r15;
    r4 += r15;
    set_r(&a, r4, r5, r6, r7);
    set_fr(&a, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
    set_s(&a, r15);
    r0 = tc_call(0x8c062d5au, &a);

    /* 8c011914 */
    r0 = 0x108u;
    r5 = r15;
    r5 += 0x34u;
    r2 = 0x8c062310u;
    r13 = rd32(r11 + r0);
    r0 = 0x1cu;
    fr6 = rdf32(r0 + r10);
    r0 = 0x10u;
    fr4 = rdf32(r0 + r10);
    r0 = 0x4u;
    r4 = r5;
    fr5 = rdf32(r0 + r10);
    r4 += 8u;
    wrf32(r4, fr6);
    r4 -= 4u;
    wrf32(r4, fr4);
    r4 = r15;
    wrf32(r5, fr5);
    r5 = r15;
    r5 += 0x34u;
    r4 += 0x64u;
    set_r(&a, r4, r5, r6, r7);
    set_fr(&a, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
    set_s(&a, r15);
    r0 = tc_call(0x8c062310u, &a);

    /* 8c01193e */
    r0 = 0x118u;
    r5 = r15;
    r5 += 0x34u;
    r6 = r15;
    fr6 = rdf32(r0 + r15);
    r4 = r5;
    r0 = 0x10cu;
    r4 += 8u;
    r7 = r15;
    r7 += 0x64u;
    fr5 = rdf32(r0 + r15);
    r6 += 0x34u;
    r0 = 0x100u;
    fr4 = rdf32(r0 + r15);
    wrf32(r4, fr6);
    r4 -= 4u;
    wrf32(r4, fr5);
    r4 = r15;
    wrf32(r5, fr4);
    r5 = r15;
    r5 += 4u;
    r4 += 8u;
    set_r(&a, r4, r5, r6, r7);
    set_fr(&a, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
    set_s(&a, r15);
    r0 = tc_call(0x8c012664u, &a);

    /* 8c01196a */
    r0 = 0x1a4u;
    r5 = r15;
    r5 += 0x34u;
    r6 = r15;
    fr4 = rdf32(r0 + r8);
    r0 += 0xfffffff4u;
    fr5 = rdf32(r0 + r8);
    r0 += 0xfffffff4u;
    r4 = r5;
    fr6 = rdf32(r0 + r8);
    r4 += 8u;
    r7 = r15;
    wrf32(r4, fr4);
    r7 += 0x64u;
    r4 -= 4u;
    wrf32(r4, fr5);
    r4 = r15;
    wrf32(r5, fr6);
    r5 = r15;
    r5 += 0x18u;
    r6 += 0x34u;
    r4 += 0x20u;
    set_r(&a, r4, r5, r6, r7);
    set_fr(&a, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
    set_s(&a, r15);
    r0 = tc_call(0x8c012664u, &a);

    /* 8c011996 */
    r3 = rd32(r15 + 0x18u);
    r0 = 0x8c011a08u;
    r15 -= 4u;
    wr32(r15, r3);
    r2 = rd32(r15 + 0x24u);
    r15 -= 4u;
    wr32(r15, r2);
    r6 = rd32(r15 + 0x10u);
    r5 = r15;
    fr4 = rdf32(r0);
    r4 = r15;
    r7 = rd32(r15 + 0xcu);
    r5 += 0x20u;
    r4 += 0x10u;
    set_r(&a, r4, r5, r6, r7);
    set_fr(&a, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
    set_s(&a, r15);
    fr0 = tc_callf(0x8c01276cu, &a);
    r15 += 8u;

    /* 8c0119b2 */
    r0 = 0x1cu;
    r3 = 0x8c061394u;
    fr6 = rdf32(r0 + r10);
    r0 = 0x10u;
    fr5 = rdf32(r0 + r10);
    r0 = 0x4u;
    r4 = 0xccu;
    fr4 = rdf32(r0 + r10);
    r4 += r12;
    set_r(&a, r4, r5, r6, r7);
    set_fr(&a, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
    set_s(&a, r15);
    fr0 = tc_callf(0x8c061394u, &a);

    /* 8c0119c6 */
    r0 = 0x138u;
    fr3 = 0.0f;
    fr2 = rdf32(r0 + r13);
    fr4 = fr0;
    t = (fr2 == fr3);
    fr5 = fr0;
    fr5 = -fr5;
    if (t) goto L_a14;

    /* 8c0119d6 */
    r0 = 0x8c011a10u;
    fr2 = rdf32(r0);
    goto L_a18;

L_a14:
    r0 = 0x8c011b68u;
    fr2 = rdf32(r0);

L_a18:
    r0 = 0x124u;
    fr4 = fr5;
    fr1 = rdf32(r0 + r13);
    r0 = 0x8c011b6cu;
    fr3 = 1.0f;
    fr1 = fr1 * fr2;
    fr4 = fr4 / fr1;
    t = (fr4 > fr3);
    fr5 = rdf32(r0);
    if (!t) goto L_a30;
    fr4 = fr4 * fr5;
    goto L_a38;

L_a30:
    fr2 = 1.0f;
    fr2 = -fr2;
    t = (fr2 > fr4);
    fr4 = fr4 * fr5;

L_a38:
    /* 8c011a38 */
    r0 = 0x1bcu;
    r5 = r15;
    fr2 = fr4;
    r5 += 0x64u;
    r3 = rd32(r0 + r8);
    r0 = 0x8c011b70u;
    fr0 = rdf32(r0);
    fpul = r3;
    r0 = 0x1bcu;
    r4 = 0xf8u;
    fr3 = (f32)(s32)fpul;
    fr3 = fr3 - fr4;
    ft = fr0 * fr3;
    fr2 = ft + fr2;
    fr4 = fr2;
    fpul = (u32)sh4_ftrc(fr4);
    r3 = fpul;
    wr32(r0 + r8, r3);
    r2 = rd32(r15 + 4u);
    r3 = rd32(r0 + r8);
    r2 += r3;
    wr32(r15 + 4u, r2);
    r7 = r2;
    r6 = rd32(r15 + 8u);
    r4 += r15;
    set_r(&a, r4, r5, r6, r7);
    set_fr(&a, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
    set_s(&a, r15);
    (void)tc_call(0x8c011694u, &a);

    /* 8c011a6a */
    r0 = 0x118u;
    r5 = r15;
    r5 += 0x34u;
    r7 = 0xb8u;
    fr4 = rdf32(r0 + r15);
    r4 = r5;
    r0 = 0x10cu;
    r4 += 8u;
    r6 = r15;
    r7 += r15;
    fr6 = rdf32(r0 + r15);
    r6 += 0x34u;
    r0 = 0x100u;
    fr5 = rdf32(r0 + r15);
    wrf32(r4, fr4);
    r4 -= 4u;
    wrf32(r4, fr6);
    r4 = r15;
    wrf32(r5, fr5);
    r5 = r15;
    r5 += 4u;
    r4 += 8u;
    set_r(&a, r4, r5, r6, r7);
    set_fr(&a, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
    set_s(&a, r15);
    r0 = tc_call(0x8c012664u, &a);

    /* 8c011a96 */
    r5 = 0xb8u;
    r4 = 0xf8u;
    r7 = rd32(r15 + 4u);
    r5 += r15;
    r6 = rd32(r15 + 8u);
    r4 += r15;
    set_r(&a, r4, r5, r6, r7);
    set_fr(&a, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
    set_s(&a, r15);
    (void)tc_call(0x8c011694u, &a);

    /* 8c011aa4 */
    r0 = 0x1bcu;
    r4 = r15;
    r5 = 0xb8u;
    r2 = rd32(r0 + r8);
    r0 = 0x8c011b74u;
    fr2 = rdf32(r0);
    r5 += r15;
    fpul = r2;
    r2 = rd32(r15 + 4u);
    fr3 = (f32)(s32)fpul;
    fr3 = fr3 * fr2;
    fpul = (u32)sh4_ftrc(fr3);
    r3 = fpul;
    r2 += r3;
    wr32(r15 + 4u, r2);
    r7 = r2;
    r6 = rd32(r15 + 8u);
    r4 += 0x40u;
    set_r(&a, r4, r5, r6, r7);
    set_fr(&a, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
    set_s(&a, r15);
    (void)tc_call(0x8c011694u, &a);

    /* 8c011aca */
    r6 = 0x88u;
    r5 = r15;
    r4 = 0x88u;
    r5 += 0x40u;
    r2 = 0x8c062d38u;
    r6 += r15;
    r4 += r15;
    set_r(&a, r4, r5, r6, r7);
    set_fr(&a, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
    set_s(&a, r15);
    r0 = tc_call(0x8c062d38u, &a);

    /* 8c011ada */
    r4 = 0x88u;
    r6 = r10;
    r6 += 0x24u;
    r2 = 0xf8u;
    r4 += r15;
    fr7 = rdf32(r6);
    r6 += 4u;
    fr8 = rdf32(r4);
    r4 += 4u;
    r2 += r15;
    fr6 = rdf32(r6);
    r6 += 4u;
    fr9 = rdf32(r4);
    r4 += 4u;
    fr8 = fr8 + fr7;
    fr4 = rdf32(r6);
    fr5 = rdf32(r4);
    fr9 = fr9 + fr6;
    r3 = 0x184u;
    r7 = 0x11cu;
    fr5 = fr5 + fr4;
    r3 += r8;
    r7 += r15;
    r5 = r7;
    r5 += 8u;
    wrf32(r5, fr5);
    r5 -= 4u;
    wrf32(r5, fr9);
    wrf32(r7, fr8);
    r1 = rd32(r2);
    r0 = rd32(r2 + 4u);
    wr32(r3, r1);
    wr32(r3 + 4u, r0);
    r0 = rd32(r2 + 0xcu);
    r1 = rd32(r2 + 8u);
    wr32(r3 + 8u, r1);
    wr32(r3 + 0xcu, r0);
    r0 = rd32(r2 + 0x14u);
    r1 = rd32(r2 + 0x10u);
    wr32(r3 + 0x10u, r1);
    wr32(r3 + 0x14u, r0);
    r0 = rd32(r2 + 0x1cu);
    r1 = rd32(r2 + 0x18u);
    wr32(r3 + 0x18u, r1);
    wr32(r3 + 0x1cu, r0);
    r0 = rd32(r2 + 0x24u);
    r1 = rd32(r2 + 0x20u);
    wr32(r3 + 0x20u, r1);
    wr32(r3 + 0x24u, r0);
    r0 = rd32(r2 + 0x2cu);
    r1 = rd32(r2 + 0x28u);
    r2 = 1u;
    wr32(r3 + 0x28u, r1);
    wr32(r3 + 0x2cu, r0);
    r0 = 0x2b4u;
    r3 = rd32(r15);
    r1 = rd32(r3 + r0);
    t = ((s32)r1 > (s32)r2);
    if (!t) goto L_b80;

    /* 8c011b46 */
    r0 = 0x1b4u;
    r3 = 0xa0000u;
    wr32(r0 + r8, r3);
    goto L_ef0;

L_b80:
    /* 8c011b80 */
    r3 = 0x8c03b594u;
    r4 = r11;
    set_r(&a, r4, r5, r6, r7);
    set_fr(&a, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
    set_s(&a, r15);
    r0 = tc_call(0x8c03b594u, &a);
    t = (r0 == 0u);
    if (!t) goto L_b8e;
    goto L_ef0;

L_b8e:
    r1 = 0x240u;
    r0 = rd32(r15);
    r0 = rd32(r0 + r1);
    t = (r0 == 1u);
    if (t) goto L_b9c;
    goto L_cfa;

L_b9c:
    r6 = r15;
    r5 = r15;
    r7 = r15;
    r2 = 0x8c03b7c8u;
    r5 += 0xcu;
    r7 += 0x10u;
    r6 += 0x1cu;
    r4 = r11;
    set_r(&a, r4, r5, r6, r7);
    set_fr(&a, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
    set_s(&a, r15);
    r0 = tc_call(0x8c03b7c8u, &a);
    t = (r0 == 0u);
    if (!t) goto L_bb6;
    goto L_cfa;

L_bb6:
    r0 = 0x2b8u;
    r2 = rd32(r15);
    r3 = rd32(r0 + r2);
    t = (r3 == 0u);
    if (!t) goto L_bc4;
    goto L_cfa;

L_bc4:
    r1 = rd32(r15 + 0x10u);
    r3 = 0x8000u;
    t = ((s32)r1 > (s32)r3);
    if (!t) goto L_bd4;
    r1 = rd32(r15 + 0x10u);
    r2 = 0x10000u;
    r1 = r1 - r2;
    wr32(r15 + 0x10u, r1);

L_bd4:
    r2 = rd32(r15 + 0x10u);
    r0 = 0x8c011c68u;
    r3 = rd32(r15 + 0xcu);
    r1 = rd32(r15 + 0x1cu);
    r2 = r2 - r3;
    fr1 = 0.0f;
    fpul = r2;
    r1 = r1 - r3;
    fr3 = (f32)(s32)fpul;
    fpul = r1;
    fr2 = (f32)(s32)fpul;
    fr4 = fr3;
    fr3 = rdf32(r0);
    r0 = 0x14u;
    fr4 = fr4 / fr2;
    fr2 = 1.0f;
    fr2 = fr2 + fr2;
    fr4 = fr4 + fr3;
    fr4 = fr4 * fr2;
    fr0 = fr4;
    t = (fr1 > fr0);
    wrf32(r0 + r15, fr4);
    if (!t) goto L_c06;
    r0 = 0x14u;
    wrf32(r0 + r15, fr1);

L_c06:
    r0 = 0x14u;
    fr3 = 1.0f;
    fr2 = rdf32(r0 + r15);
    t = (fr2 > fr3);
    if (!t) goto L_c14;
    r0 = 0x14u;
    wrf32(r0 + r15, fr3);

L_c14:
    r0 = 0x8c011c6cu;
    r13 = r12;
    fr3 = rdf32(r0);
    r0 = 0x14u;
    fr2 = rdf32(r0 + r15);
    r0 = 0x14u;
    r12 = r15;
    fr2 = fr2 * fr3;
    wrf32(r0 + r15, fr2);
    r3 = rd32(r13 + 0x34u);
    t = (r3 == 0u);
    r12 += 0x7cu;
    if (t) goto L_c88;

    /* 8c011c2e */
    r0 = r13;
    r0 += 0x30u;
    r0 = (u32)(s32)(s8)rd8(r0);
    t = ((r0 & 1u) == 0u);
    if (t) goto L_c7c;

    /* 8c011c3a */
    r3 = 0x8c061498u;
    r4 = r13;
    set_r(&a, r4, r5, r6, r7);
    set_fr(&a, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
    set_s(&a, r15);
    fr0 = tc_callf(0x8c061498u, &a);
    r3 = 0x8c061c58u;
    r4 = rd32(r13 + 0x34u);
    r4 += 0xcu;
    set_r(&a, r4, r5, r6, r7);
    set_fr(&a, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
    set_s(&a, r15);
    fr0 = tc_callf(0x8c061c58u, &a);
    r2 = 0x8c061488u;
    r4 = r12;
    set_r(&a, r4, r5, r6, r7);
    set_fr(&a, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
    set_s(&a, r15);
    r0 = tc_call(0x8c061488u, &a);
    goto L_c88;

L_c7c:
    r2 = rd32(r13 + 0x24u);
    r3 = rd32(r13 + 0x28u);
    wr32(r12, r2);
    wr32(r12 + 4u, r3);
    r2 = rd32(r13 + 0x2cu);
    wr32(r12 + 8u, r2);

L_c88:
    /* 8c011c88 */
    r6 = r15;
    r4 = 0x11cu;
    r6 += 0x7cu;
    r5 = r6;
    r4 += r15;
    fr8 = rdf32(r4);
    r4 += 4u;
    r0 = 0x1cu;
    fr6 = rdf32(r5);
    r5 += 4u;
    fr9 = rdf32(r4);
    r4 += 4u;
    fr7 = rdf32(r5);
    r5 += 4u;
    fr6 = fr6 - fr8;
    fr4 = rdf32(r4);
    fr5 = rdf32(r5);
    fr7 = fr7 - fr9;
    fr5 = fr5 - fr4;
    wrf32(r5, fr5);
    r5 -= 4u;
    wrf32(r5, fr7);
    r5 = 0x88u;
    wrf32(r6, fr6);
    fr4 = rdf32(r0 + r10);
    r0 = 0x10u;
    fr5 = rdf32(r0 + r10);
    r0 = 0x4u;
    r5 += r15;
    fr6 = rdf32(r0 + r10);
    r4 = r5;
    r4 += 8u;
    wrf32(r4, fr4);
    r4 -= 4u;
    wrf32(r4, fr5);
    wrf32(r5, fr6);
    r5 = r15;
    r5 += 0x7cu;
    r4 = 0x88u;
    r4 += r15;
    set_r(&a, r4, r5, r6, r7);
    set_fr(&a, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
    set_s(&a, r15);
    fr0 = tc_callf(0x8c0612ccu, &a);

    /* 8c011cce */
    r6 = 0x11cu;
    r0 = 0x14u;
    r4 = 0x88u;
    r6 += r15;
    fr3 = rdf32(r0 + r15);
    r5 = r6;
    r4 += r15;
    fr6 = rdf32(r5);
    r5 += 4u;
    fr9 = rdf32(r4);
    r4 += 4u;
    fr10 = fr0;
    fr10 = fr10 * fr3;
    fr8 = rdf32(r4);
    r4 += 4u;
    fr7 = rdf32(r5);
    r5 += 4u;
    fr4 = rdf32(r4);
    fr5 = rdf32(r5);
    fr0 = fr10;
    ft = fr0 * fr8;
    fr7 = ft + fr7;
    ft = fr0 * fr4;
    fr5 = ft + fr5;
    ft = fr0 * fr9;
    fr6 = ft + fr6;
    wrf32(r5, fr5);
    r5 -= 4u;
    wrf32(r5, fr7);
    wrf32(r6, fr6);

L_cfa:
    /* 8c011cfa */
    r0 = 0x270u;
    r2 = rd32(r15);
    r6 = 0x11cu;
    r3 = rd32(r0 + r2);
    r0 = 0x8c0a72c4u;
    r6 += r15;
    r3 <<= 2;
    r4 = 0x13cu;
    fr3 = rdf32(r0 + r3);
    r0 = 0x30u;
    r4 += r8;
    r7 = 0x88u;
    fr3 = sh4_fsqrt(fr3);
    r7 += r15;
    r5 = r7;
    r5 += 8u;
    wrf32(r0 + r15, fr3);
    fr8 = rdf32(r4);
    r4 += 4u;
    fr7 = rdf32(r6);
    r6 += 4u;
    fr9 = rdf32(r4);
    r4 += 4u;
    fr6 = rdf32(r6);
    r6 += 4u;
    fr8 = fr8 - fr7;
    fr5 = rdf32(r4);
    fr4 = rdf32(r6);
    fr9 = fr9 - fr6;
    r0 = 0x110u;
    fr5 = fr5 - fr4;
    wrf32(r5, fr5);
    r5 -= 4u;
    wrf32(r5, fr9);
    wrf32(r7, fr8);
    fr5 = rdf32(r0 + r15);
    r0 = 0x104u;
    r5 = r15;
    fr6 = rdf32(r0 + r15);
    r5 += 0x7cu;
    r0 = 0xf8u;
    r4 = r5;
    r4 += 8u;
    fr4 = rdf32(r0 + r15);
    wrf32(r4, fr5);
    r4 -= 4u;
    wrf32(r4, fr6);
    wrf32(r5, fr4);
    r5 = r15;
    r5 += 0x7cu;
    r4 = 0x88u;
    r4 += r15;
    set_r(&a, r4, r5, r6, r7);
    set_fr(&a, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
    set_s(&a, r15);
    fr0 = tc_callf(0x8c0612ccu, &a);

    /* 8c011d5c */
    r6 = 0x88u;
    r4 = r15;
    r4 += 0x7cu;
    fr10 = fr0;
    r6 += r15;
    fr9 = rdf32(r4);
    r4 += 4u;
    r5 = r6;
    fr7 = rdf32(r5);
    r5 += 4u;
    fr8 = rdf32(r4);
    r4 += 4u;
    fr5 = rdf32(r5);
    r5 += 4u;
    fr4 = rdf32(r4);
    fr6 = rdf32(r5);
    fr10 = -fr10;
    fr0 = fr10;
    ft = fr0 * fr4;
    fr6 = ft + fr6;
    ft = fr0 * fr8;
    fr5 = ft + fr5;
    r4 = 0x88u;
    ft = fr0 * fr9;
    fr7 = ft + fr7;
    r2 = 0x8c0612f4u;
    wrf32(r5, fr6);
    r5 -= 4u;
    wrf32(r5, fr5);
    r5 = 0x88u;
    wrf32(r6, fr7);
    r5 += r15;
    r4 += r15;
    set_r(&a, r4, r5, r6, r7);
    set_fr(&a, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
    set_s(&a, r15);
    r0 = tc_call(0x8c0612f4u, &a);

    /* 8c011d8c */
    r0 = 0x118u;
    r3 = 0x8c061394u;
    fr6 = rdf32(r0 + r15);
    r0 = 0x10cu;
    r4 = 0x88u;
    fr5 = rdf32(r0 + r15);
    r0 = 0x100u;
    fr4 = rdf32(r0 + r15);
    r4 += r15;
    set_r(&a, r4, r5, r6, r7);
    set_fr(&a, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
    set_s(&a, r15);
    fr0 = tc_callf(0x8c061394u, &a);

    /* 8c011da0 */
    r2 = 0x8c067f90u;
    fr4 = fr0;
    set_r(&a, r4, r5, r6, r7);
    set_fr(&a, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
    set_s(&a, r15);
    fr0 = tc_callf(0x8c067f90u, &a);

    /* 8c011da6 */
    r0 = 0x8c011e20u;
    r2 = 0x8000u;
    fr3 = rdf32(r0);
    fr0 = fr0 * fr3;
    fpul = (u32)sh4_ftrc(fr0);
    r4 = fpul;
    r13 = r4;
    t = ((s32)r13 > (s32)r2);
    if (!t) goto L_dbc;
    r1 = 0x10000u;
    r13 -= r1;

L_dbc:
    r1 = 0x240u;
    r0 = rd32(r15);
    r0 = rd32(r0 + r1);
    t = (r0 == 3u);
    if (!t) goto L_dc8;
    r13 = 0u;

L_dc8:
    r0 = 0x114u;
    r3 = 0x8c061394u;
    fr6 = rdf32(r0 + r15);
    r0 = 0x108u;
    r4 = 0x88u;
    fr5 = rdf32(r0 + r15);
    r0 = 0xfcu;
    fr4 = rdf32(r0 + r15);
    r4 += r15;
    set_r(&a, r4, r5, r6, r7);
    set_fr(&a, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
    set_s(&a, r15);
    fr0 = tc_callf(0x8c061394u, &a);
    fr3 = 0.0f;
    t = (fr3 > fr0);
    fr5 = 1.0f;
    if (!t) goto L_de6;
    r13 = 0u - r13;

L_de6:
    r0 = 0x68u;
    r2 = rd32(r0 + r8);
    r0 = 0x78u;
    fpul = r2;
    fr3 = (f32)(s32)fpul;
    goto L_e2c;

L_e2c:
    /* 8c011e2c */
    fr2 = rdf32(r0 + r8);
    r0 = 0x30u;
    r2 = 0x8c067fe0u;
    fr2 = fr2 - fr3;
    fr3 = rdf32(r0 + r15);
    r0 = 0x70u;
    r3 = rd32(r0 + r8);
    fpul = r3;
    fr2 = fr2 + fr3;
    r3 = 0x8c0fd618u;
    fr3 = (f32)(s32)fpul;
    fr4 = rdf32(r3);
    fr2 = fr2 / fr3;
    fr4 = fr4 - fr2;
    set_r(&a, r4, r5, r6, r7);
    set_fr(&a, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
    set_s(&a, r15);
    fr0 = tc_callf(0x8c067fe0u, &a);

    /* 8c011e4a */
    r0 = 0x8c011f44u;
    fr2 = fr0;
    fr3 = rdf32(r0);
    fr1 = 1.0f;
    fr2 = fr2 * fr3;
    r3 = 0x8c067f80u;
    fpul = (u32)sh4_ftrc(fr2);
    r12 = fpul;
    fpul = r12;
    fr2 = (f32)(s32)fpul;
    fr2 = fr2 * fr1;
    fpul = (u32)sh4_ftrc(fr2);
    r12 = fpul;
    r4 = r13;
    set_r(&a, r4, r5, r6, r7);
    set_fr(&a, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
    set_s(&a, r15);
    r0 = tc_call(0x8c067f80u, &a);
    t = ((s32)r0 > (s32)r12);
    if (!t) goto L_eb2;

    /* 8c011e6c */
    r4 = 0xfffff000u;
    t = ((s32)r13 >= (s32)r4);
    if (t) goto L_e7e;
    r1 = 0x240u;
    r0 = rd32(r15);
    r0 = rd32(r0 + r1);
    t = (r0 == 2u);
    if (!t) goto L_e7e;
    r13 = r4;

L_e7e:
    t = ((s32)r13 >= 0);
    if (t) goto L_e84;
    r12 = 0u - r12;

L_e84:
    r0 = 0x1b4u;
    r4 = r12;
    r3 = 0xa0000u;
    r2 = rd32(r0 + r8);
    t = (r2 == r3);
    r4 -= r13;
    if (t) goto L_eae;

    /* 8c011e92 */
    r5 = rd32(r0 + r8);
    r0 = 0x8c011f50u;
    fr0 = rdf32(r0);
    r4 = r4 - r5;
    r0 = 0x1b4u;
    fpul = r4;
    fr3 = (f32)(s32)fpul;
    fpul = r5;
    fr2 = (f32)(s32)fpul;
    ft = fr0 * fr3;
    fr2 = ft + fr2;
    fpul = (u32)sh4_ftrc(fr2);
    r2 = fpul;
    wr32(r0 + r8, r2);
    goto L_ed4;

L_eae:
    wr32(r0 + r8, r4);
    goto L_ed4;

L_eb2:
    r0 = 0x1b4u;
    r2 = 0xa0000u;
    r3 = rd32(r0 + r8);
    t = (r3 == r2);
    if (t) goto L_ece;
    r3 = rd32(r0 + r8);
    r0 = 0x8c011f54u;
    fr2 = rdf32(r0);
    fpul = r3;
    fr3 = (f32)(s32)fpul;
    fr3 = fr3 * fr2;
    fpul = (u32)sh4_ftrc(fr3);
    r3 = fpul;
    goto L_ed0;

L_ece:
    r3 = 0u;

L_ed0:
    r0 = 0x1b4u;
    wr32(r0 + r8, r3);

L_ed4:
    r0 = 0x1b4u;
    r3 = 0x8c062c48u;
    r4 = 0x94u;
    r5 = rd32(r0 + r8);
    r4 += r15;
    set_r(&a, r4, r5, r6, r7);
    set_fr(&a, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
    set_s(&a, r15);
    r0 = tc_call(0x8c062c48u, &a);
    r5 = 0xf8u;
    r6 = 0x94u;
    r4 = 0xf8u;
    r5 += r15;
    r2 = 0x8c06161cu;
    r6 += r15;
    r4 += r15;
    set_r(&a, r4, r5, r6, r7);
    set_fr(&a, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
    set_s(&a, r15);
    r0 = tc_call(0x8c06161cu, &a);

L_ef0:
    r0 = 0x23cu;
    r3 = rd32(r0 + r8);
    if (r3 != 0u) goto L_f02;
    r0 = 0x2b8u;
    r3 = rd32(r15);
    r2 = rd32(r0 + r3);
    if (r2 == 0u) goto L_f10;

L_f02:
    r0 = 0x8c011f60u;
    r4 = 0xf8u;
    r3 = 0x8c012a6eu;
    r5 = rd32(r15 + 0x24u);
    fr4 = rdf32(r0);
    r4 += r15;
    set_r(&a, r4, r5, r6, r7);
    set_fr(&a, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
    set_s(&a, r15);
    r0 = tc_call(0x8c012a6eu, &a);

L_f10:
    r2 = 0x8c0610f6u;
    r4 = 0xf8u;
    r4 += r15;
    set_r(&a, r4, r5, r6, r7);
    set_fr(&a, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
    set_s(&a, r15);
    r0 = tc_call(0x8c0610f6u, &a);

    /* 8c011f18: epilogue. The saved PR slot is skipped (PR is not modelled). */
    r1 = 0xdcu;
    r15 += r1;
    r15 += 4u;
    r8 = rd32(r15);
    r15 += 4u;
    r9 = rd32(r15);
    r15 += 4u;
    r10 = rd32(r15);
    r15 += 4u;
    r11 = rd32(r15);
    r15 += 4u;
    r12 = rd32(r15);
    r15 += 4u;
    r13 = rd32(r15);
    r15 += 4u;
}
