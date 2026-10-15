#include "tc_rt.h"

/* Correctly rounded binary32 square root for the fsqrt instructions. The runtime
 * has no fsqrt helper, so the root is built with integer steps on the float bits. */
static f32 sqrt_cr(f32 x)
{
    union {
        f32 f;
        u32 u;
    } v;
    u32 m;
    u32 mp;
    u32 mant;
    u32 e;
    u32 root;
    u32 rem;
    u32 trial;
    u32 pair;
    u32 low;
    u32 i;
    s32 ex;
    s32 p;
    s32 F;

    v.f = x;
    if ((v.u & 0x7fffffffu) == 0u) {
        return x;
    }
    if (v.u & 0x80000000u) {
        v.u = 0x7fc00000u;
        return v.f;
    }
    e = (v.u >> 23) & 0xffu;
    if (e == 0xffu) {
        return x;
    }
    m = v.u & 0x7fffffu;
    if (e == 0u) {
        ex = -126;
        while ((m & 0x800000u) == 0u) {
            m <<= 1;
            ex -= 1;
        }
    } else {
        m |= 0x800000u;
        ex = (s32)e - 127;
    }
    /* value = mp * 2^F with F even and mp of at most 26 bits. */
    F = ex - 23;
    if (F & 1) {
        mp = m << 1;
        F -= 1;
    } else {
        mp = m << 2;
        F -= 2;
    }
    /* Digit-by-digit root of mp * 2^28: 13 bit pairs of mp, then 14 zero pairs.
     * The root has 27 bits and the remainder stays below 2^28. */
    root = 0;
    rem = 0;
    for (i = 0; i < 27; i++) {
        pair = 0;
        if (i < 13) {
            pair = (mp >> (24 - 2 * i)) & 3u;
        }
        rem = (rem << 2) | pair;
        trial = (root << 2) | 1u;
        root <<= 1;
        if (rem >= trial) {
            rem -= trial;
            root |= 1u;
        }
    }
    mant = root >> 3;
    low = root & 7u;
    if ((low & 4u) != 0u && ((low & 3u) != 0u || rem != 0u || (mant & 1u) != 0u)) {
        mant += 1u;
    }
    p = F / 2 - 11;
    if (mant == 0x1000000u) {
        mant >>= 1;
        p += 1;
    }
    v.u = ((u32)(p + 150) << 23) | (mant & 0x7fffffu);
    return v.f;
}

void fn_8c01ac18(u32 param_1, u32 param_2)
{
    f32 x;
    f32 y;
    f32 ax;
    f32 ay;
    f32 sq;
    f32 sum;
    f32 len;
    f32 k;
    f32 t;
    f32 r;
    f32 scale;

    x = rdf32(param_1);
    ax = (0.0f > x) ? -x : x;
    y = rdf32(param_2);
    ay = (0.0f > y) ? -y : y;
    sq = ax * ax;
    sum = ay * ay + sq;
    len = sqrt_cr(sum);
    k = rdf32(0x8c01adb0u);
    if (k > len) {
        return;
    }
    if (!(1.0f > len)) {
        return;
    }
    t = (ax > ay) ? (ay / ax) : (ax / ay);
    r = t * t + 1.0f;
    scale = sqrt_cr(r);
    wrf32(param_1, rdf32(param_1) * scale);
    wrf32(param_2, rdf32(param_2) * scale);
}
