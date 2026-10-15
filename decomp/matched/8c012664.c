#include "tc_rt.h"

/* Bit pattern of a single-precision value, read through a union (no C pointers). */
static u32 f32_bits(f32 x)
{
    union {
        f32 f;
        u32 u;
    } v;
    v.f = x;
    return v.u;
}

static f32 bits_f32(u32 u)
{
    union {
        f32 f;
        u32 u;
    } v;
    v.u = u;
    return v.f;
}

/* floor(sqrt(n)) for n < 2^52, bit-pair method. */
static uint64_t isqrt_u64(uint64_t n)
{
    uint64_t res = 0;
    uint64_t bit = (uint64_t)1 << 50;
    while (bit > n) {
        bit >>= 2;
    }
    while (bit != 0) {
        if (n >= res + bit) {
            n -= res + bit;
            res = (res >> 1) + bit;
        } else {
            res >>= 1;
        }
        bit >>= 2;
    }
    return res;
}

/* fsqrt: correctly rounded single-precision square root (round to nearest even).
 * The input is always a sum of squares, so it is never negative. */
static f32 fsqrt_f32(f32 x)
{
    u32 bits = f32_bits(x);
    u32 be = (bits >> 23) & 0xffu;
    u32 frac = bits & 0x7fffffu;
    s32 e;
    uint64_t m;
    uint64_t n;
    uint64_t r;
    uint64_t rem;
    u32 drop;
    u32 q;
    u32 guard;
    int sticky;
    s32 p;

    /* inf, NaN, zero: returned unchanged. */
    if (be == 0xffu || be == 0u) {
        return x;
    }

    /* x = m * 2^e with a 24-bit m, made even in e. */
    e = (s32)be - 150;
    m = (uint64_t)(frac | 0x800000u);
    if ((e & 1) != 0) {
        m <<= 1;
        e -= 1;
    }

    /* r = floor(sqrt(m * 2^26)), so sqrt(x) = r * 2^(e/2 - 13) plus a fraction. */
    n = m << 26;
    r = isqrt_u64(n);
    rem = n - r * r;

    drop = (r >> 25) != 0 ? 2u : 1u;
    q = (u32)(r >> drop);
    guard = (u32)((r >> (drop - 1)) & 1);
    sticky = (r & (((uint64_t)1 << (drop - 1)) - 1)) != 0 || rem != 0;
    if (guard != 0 && (sticky || (q & 1) != 0)) {
        q += 1;
    }

    p = (s32)drop + e / 2 - 13;
    if (q == 0x1000000u) {
        q >>= 1;
        p += 1;
    }
    return bits_f32(((u32)(p + 150) << 23) | (q & 0x7fffffu));
}

void fn_8c012664(u32 param_1, u32 param_2, u32 param_3, s32 param_4)
{
    /* Scratch frame base: the original keeps its locals at r15. */
    const u32 sp = 0x8cffdfd0u;
    TcArgs args;
    f32 a;
    f32 b;
    f32 c;
    f32 t;
    f32 d;
    u32 r;

    wr32(sp + 0x8u, param_1);
    wr32(sp + 0xcu, param_2);

    args.r[0] = param_3;
    args.r[1] = (u32)param_4;
    a = tc_callf(0x8c0612ccu, &args);
    wrf32(sp + 0x4u, a);

    args.r[1] = (u32)param_4 + 0x18u;
    b = tc_callf(0x8c0612ccu, &args);
    wrf32(sp + 0x10u, b);

    args.r[1] = (u32)param_4 + 0xcu;
    c = tc_callf(0x8c0612ccu, &args);
    wrf32(sp, c);

    t = c * c;
    t = t + a * a;
    d = fsqrt_f32(t);
    wrf32(sp + 0x18u, d);
    wrf32(sp + 0x14u, -b);
    args.r[0] = sp + 0x14u;
    r = tc_call(0x8c0115e4u, &args);
    wr32(param_1, r);

    wrf32(sp + 0x18u, c);
    wrf32(sp + 0x14u, -a);
    args.r[0] = sp + 0x14u;
    r = tc_call(0x8c0115e4u, &args);
    wr32(param_2, r);
}
