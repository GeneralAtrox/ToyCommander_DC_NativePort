#include "tc_rt.h"

/* fsqrt: correctly rounded IEEE single-precision square root, built from integer operations. */
static f32 fsqrt_f32(f32 x)
{
    union {
        f32 f;
        u32 u;
    } v;
    u32 bits;
    u32 ex;
    u32 frac;
    u32 sig;
    u32 q;
    u32 low;
    u32 half;
    s32 e;
    s32 p;
    s32 drop;
    s32 len;
    uint64_t m;
    uint64_t num;
    uint64_t root;
    uint64_t bit;
    uint64_t t;

    v.f = x;
    bits = v.u;
    ex = (bits >> 23) & 0xffu;
    frac = bits & 0x7fffffu;
    if (ex == 0xffu) {
        if (frac != 0u) {
            v.u = bits | 0x400000u;
            return v.f;
        }
        if ((bits & 0x80000000u) == 0u) {
            return x;
        }
        v.u = 0x7fbfffffu;
        return v.f;
    }
    if ((bits & 0x7fffffffu) == 0u) {
        return x;
    }
    if ((bits & 0x80000000u) != 0u) {
        v.u = 0x7fbfffffu;
        return v.f;
    }
    if (ex == 0u) {
        sig = frac;
        e = -149;
        while (sig < 0x800000u) {
            sig <<= 1;
            e -= 1;
        }
    } else {
        sig = frac | 0x800000u;
        e = (s32)ex - 150;
    }
    m = sig;
    if (e % 2 != 0) {
        m <<= 1;
        e -= 1;
    }
    /* sqrt(m * 2^e) = sqrt(M) * 2^((e - 38) / 2), with M = m * 2^38 */
    num = m << 38;
    root = 0u;
    bit = (uint64_t)1 << 62;
    while (bit > num) {
        bit >>= 2;
    }
    while (bit != 0u) {
        if (num >= root + bit) {
            num -= root + bit;
            root = (root >> 1) + bit;
        } else {
            root >>= 1;
        }
        bit >>= 2;
    }
    /* num is the remainder: non-zero means the exact root lies strictly between integers */
    len = 0;
    t = root;
    while (t != 0u) {
        len += 1;
        t >>= 1;
    }
    drop = len - 24;
    q = (u32)(root >> drop);
    low = (u32)(root & (((uint64_t)1 << drop) - 1u));
    half = (u32)((uint64_t)1 << (drop - 1));
    p = (e - 38) / 2 + drop;
    if (low > half || (low == half && (num != 0u || (q & 1u) != 0u))) {
        q += 1u;
        if (q == 0x1000000u) {
            q = 0x800000u;
            p += 1;
        }
    }
    v.u = ((u32)(p + 150) << 23) | (q & 0x7fffffu);
    return v.f;
}

void fn_8c01072c(s32 param_2)
{
    /* r15 at entry is 0x8cffe000; the 20 bytes of pushes and 12 bytes of locals leave r15 at sp.
       The saved-register slots are not written: the entry values of r10, r11, r13 and PR are not
       reachable through tc_rt.h. */
    TcArgs args = {{0u, 0u, 0u, 0u}, {0.0f}, {0u}};
    u32 r12;
    u32 sp;
    u32 r10;
    u32 r11;
    u32 r13;
    u32 r;
    u32 blk;
    u32 tmp;
    f32 fr0;
    f32 fr2;
    f32 fr3;
    f32 fr4;

    r12 = (u32)param_2;
    sp = 0x8cffdfe0u;
    r10 = rd32(r12 + 0x108u);
    if ((rd32(r12 + 0x64u) & 0x800u) == 0u) {
        goto LAB_8c0107f6;
    }
    r11 = r12 + 0x254u;
    args.r[0] = r12;
    args.r[1] = rd32(0x8c0a76c4u);
    r13 = rd32(r12 + 0x10cu);
    r = tc_call(0x8c010700u, &args);
    wr32(r13 + 0x70u, r);
    if ((s32)rd32(r13 + 0x74u) > 0) {
        wr32(r12 + 0x68u, rd32(r12 + 0x68u) | 0x4u);
    }
    if ((rd32(r11 + 0x4u) & 0x5u) != 0x5u) {
        goto LAB_8c0107c4;
    }
    blk = rd32(r10 + 0x38u);
    tmp = rd32(blk + 0x28u);
    wr32(sp, tmp);
    tmp = rd32(blk + 0x2cu);
    wr32(sp + 0x4u, tmp);
    tmp = rd32(blk + 0x30u);
    wr32(sp + 0x8u, tmp);
    wr32(r12 + 0x68u, rd32(r12 + 0x68u) | 0x2u);
    fr3 = 0.0f;
    fr2 = rdf32(sp);
    if (!(fr2 == fr3)) {
        goto LAB_8c0107ac;
    }
    fr2 = rdf32(sp + 0x4u);
    if (!(fr2 == fr3)) {
        goto LAB_8c0107ac;
    }
    fr2 = rdf32(sp + 0x8u);
    if (fr2 == fr3) {
        goto LAB_8c0107c4;
    }
LAB_8c0107ac:
    wrf32(sp + 0x4u, 0.0f);
    args.r[0] = sp;
    fr0 = tc_callf(0x8c0612e4u, &args);
    fr0 = fsqrt_f32(fr0);
    fr3 = rdf32(r11 + 0x2cu);
    fr4 = fr0;
    fr3 = fr3 + fr4;
    wrf32(r11 + 0x2cu, fr3);
LAB_8c0107c4:
    if ((s32)rd32(r13 + 0x78u) <= 0) {
        goto LAB_8c010804;
    }
    if ((rd32(r13 + 0x70u) & 0x2u) == 0u) {
        goto LAB_8c010804;
    }
    if (rd32(r13 + 0x74u) == 0u) {
        wr32(r13 + 0x74u, rd32(r13 + 0x78u));
    }
    wr32(r13 + 0x78u, 0u);
    args.r[0] = r12;
    args.r[1] = rd32(r13 + 0x74u);
    (void)tc_call(0x8c010678u, &args);
    goto LAB_8c010804;
LAB_8c0107f6:
    if ((rd32(r12 + 0x64u) & 0x2000u) == 0u) {
        goto LAB_8c010804;
    }
    args.r[0] = r10;
    (void)tc_call(0x8c050b6cu, &args);
LAB_8c010804:
    return;
}
