#include "tc_rt.h"

/* BROKEN CONTROL (the matched C of 10-10): a hand-written square root that takes a denormal input as nonzero.
 * fsqrt FR0 (single precision, round to nearest even), bit-exact.
 * Integer digit-by-digit square root of the significand, then round on the dropped bits. */
static f32 fsqrt_f32(f32 x)
{
    union {
        f32 f;
        u32 u;
    } conv;
    u32 bits;
    u32 exp;
    u32 frac;
    u32 m;
    u32 sig;
    u32 biased;
    s32 e;
    s32 q;
    int drop;
    uint64_t n;
    uint64_t r;
    uint64_t rem;
    uint64_t bit;
    uint64_t dropped;
    uint64_t half;

    conv.f = x;
    bits = conv.u;
    exp = (bits >> 23) & 0xFFu;
    frac = bits & 0x7FFFFFu;

    if (exp == 0xFFu) {
        if (frac != 0u) {
            conv.u = bits | 0x00400000u;
            return conv.f;
        }
        if ((bits & 0x80000000u) == 0u) {
            return x;
        }
        conv.u = 0x7FBFFFFFu;
        return conv.f;
    }
    if ((bits & 0x80000000u) != 0u) {
        if ((bits & 0x7FFFFFFFu) == 0u) {
            return x;
        }
        conv.u = 0x7FBFFFFFu;
        return conv.f;
    }
    if (bits == 0u) {
        return x;
    }

    /* x = m * 2^e with m in [2^23, 2^24). */
    if (exp != 0u) {
        m = frac | 0x800000u;
        e = (s32)exp - 150;
    } else {
        m = frac;
        e = -149;
        while ((m & 0x800000u) == 0u) {
            m <<= 1;
            e -= 1;
        }
    }
    if ((e & 1) != 0) {
        m <<= 1;
        e -= 1;
    }

    /* sqrt(m * 2^e) = sqrt(m * 2^28) * 2^(e/2 - 14). */
    n = (uint64_t)m << 28;
    rem = n;
    r = 0;
    bit = (uint64_t)1 << 62;
    while (bit > rem) {
        bit >>= 2;
    }
    while (bit != 0) {
        if (rem >= r + bit) {
            rem -= r + bit;
            r = (r >> 1) + bit;
        } else {
            r >>= 1;
        }
        bit >>= 2;
    }

    /* r has 26 or 27 bits; keep 24 and round on the rest. rem != 0 is the sticky bit. */
    drop = (r >= ((uint64_t)1 << 26)) ? 3 : 2;
    q = e / 2 - 14 + drop;
    sig = (u32)(r >> drop);
    dropped = r & (((uint64_t)1 << drop) - 1u);
    half = (uint64_t)1 << (drop - 1);
    if (dropped > half || (dropped == half && (rem != 0u || (sig & 1u) != 0u))) {
        sig += 1u;
        if (sig == 0x1000000u) {
            sig = 0x800000u;
            q += 1;
        }
    }

    biased = (u32)(q + 150);
    conv.u = (biased << 23) | (sig & 0x7FFFFFu);
    return conv.f;
}

f32 fn_8c011686(u32 param_r4, u32 param_r5)
{
    TcArgs args = { { param_r4, param_r5, 0u, 0u },
                    { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    f32 callee_fr0;

    callee_fr0 = tc_callf(0x8c061378u, &args);
    return fsqrt_f32(callee_fr0);
}
