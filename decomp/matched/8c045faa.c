#include "tc_rt.h"

/* Floor of the square root of n, bit by bit. */
static unsigned long long isqrt64(unsigned long long n)
{
    unsigned long long res = 0;
    unsigned long long bit = (unsigned long long)1 << 62;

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

/* fsqrt: correctly rounded single precision square root (round to nearest even), in integer ops. */
static f32 sqrt_f32(f32 x)
{
    union {
        f32 f;
        u32 u;
    } v;
    u32 b;
    u32 mant;
    s32 e;
    s32 sh;
    unsigned long long n;
    unsigned long long r;
    u32 q;
    int sticky;

    v.f = x;
    b = v.u;
    if ((b & 0x80000000u) != 0) {
        if ((b & 0x7fffffffu) == 0) {
            return x;
        }
        v.u = 0x7fc00000u;
        return v.f;
    }
    if (b == 0 || ((b >> 23) & 0xffu) == 0xffu) {
        return x;
    }
    mant = b & 0x7fffffu;
    e = (s32)((b >> 23) & 0xffu);
    if (e == 0) {
        e = 1;
    } else {
        mant |= 0x800000u;
    }
    e -= 150;
    while (mant < 0x800000u) {
        mant <<= 1;
        e -= 1;
    }
    if ((e & 1) != 0) {
        mant <<= 1;
        e -= 1;
    }
    /* x = mant * 2^e with e even, so sqrt(x) = sqrt(mant) * 2^(e/2). r = floor(sqrt(mant) * 2^15). */
    n = (unsigned long long)mant << 30;
    r = isqrt64(n);
    sticky = (r * r != n);
    sh = 0;
    while ((r >> sh) >= 0x1000000u) {
        sh += 1;
    }
    if ((r & (((unsigned long long)1 << (sh - 1)) - 1)) != 0) {
        sticky = 1;
    }
    q = (u32)(r >> sh);
    if (((r >> (sh - 1)) & 1) != 0 && (sticky != 0 || (q & 1) != 0)) {
        q += 1;
    }
    if (q == 0x1000000u) {
        q >>= 1;
        sh += 1;
    }
    v.u = ((u32)(sh + (e >> 1) + 135) << 23) | (q & 0x7fffffu);
    return v.f;
}

/* Call arguments: r4..r7, fr4 (other fr and the stack words s[0..7] = @(0..28,r15) at the call). */
static TcArgs targs(u32 r4, u32 r5, u32 r6, u32 r7, f32 fr4, u32 sp)
{
    TcArgs a;
    u32 i;

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = fr4;
    for (i = 1; i < 8; i++) {
        a.fr[i] = 0.0f;
    }
    for (i = 0; i < 8; i++) {
        a.s[i] = rd32(sp + 4u * i);
    }
    return a;
}

u32 fn_8c045faa(s32 param_r4)
{
    /* r15 = 0x8cffe000 at entry. Saved r8-r13 and PR take 28 bytes, then a 108-byte frame. */
    u32 f = 0x8cffe000u - 28u - 108u;
    u32 p = (u32)param_r4;
    u32 pt;
    u32 g;
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    u32 e;
    u32 h;
    u32 k;
    u32 idx;
    u32 rr;
    u32 s;
    u32 s1;
    u32 ret;
    u32 t1;
    u32 t2;
    f32 fr0;
    TcArgs ta;

    pt = p + 0x100u;
    wr32(f + 0x04u, pt);
    g = rd32(0x8c0c78a0u);
    a = rd32(g + 0xccu);
    wr32(f + 0x00u, a);
    b = a + 0xacu;
    wr32(f + 0x28u, b);
    wr32(f + 0x2cu, 0u);
    wr32(f + 0x30u, 0u);
    wr32(a, rd32(a) + 1u);
    c = rd32(a + 0x40u);
    d = rd32(a + 0x3cu);
    e = c * d;
    wr32(f + 0x1cu, e);
    h = e * rd32(pt + 0x8u);
    wr32(f + 0x20u, h);
    k = d * rd32(pt + 0x4u);
    wr32(f + 0x24u, k);
    wr32(f + 0x10u, rd32(pt + 0x8u));

    /* z loop (local_78 at F+16) */
    while ((s32)rd32(f + 0x10u) < (s32)rd32(pt + 0x14u)) {
        wr32(f + 0x18u, k);
        wr32(f + 0x14u, rd32(pt + 0x4u));

        /* y loop (local_74 at F+20) */
        while ((s32)rd32(f + 0x14u) < (s32)rd32(pt + 0x10u)) {
            wr32(f + 0x0cu, rd32(pt));

            /* x loop (iVar13 at F+12) */
            while ((s32)rd32(f + 0x0cu) < (s32)rd32(pt + 0x0cu)) {
                idx = rd32(f + 0x0cu) + rd32(f + 0x20u) + rd32(f + 0x18u);
                wr32(f + 0x08u, rd32(b + idx * 0xcu + 0x4u));

                /* linked list at F+8 */
                while (rd32(f + 0x08u) != 0u) {
                    if (rd32(rd32(f + 0x08u) + 0x08u) == 7u) {
                        rr = rd32(rd32(f + 0x08u) + 0x04u);
                        if (rd32(rr) != rd32(a)) {
                            wr32(rr, rd32(a));
                            s = rd32(rr + 0x60u);
                            s1 = rd32(s + 0x04u);
                            if (s1 == 9u) {
                                ta = targs(p + 0x24u, s, 0u, 0u, 0.0f, f);
                                ret = tc_call(0x8c04993cu, &ta);
                                if (ret != 0u) {
                                    wr32(f + 0x2cu, 1u);
                                    if (rd32(p + 0x1c8u) != rd32(s)) {
                                        ta = targs(rd32(p + 0x218u), rd32(s + 0x18u), rd32(p + 0x21cu), 0u, 0.0f, f);
                                        t1 = tc_call(0x8c0396f6u, &ta);
                                        if (t1 != 0u) {
                                            if (rd32(t1) != 0u) {
                                                wr32(f + 0x60u, rd32(p + 0x24u));
                                                wr32(f + 0x64u, rd32(p + 0x28u));
                                                wr32(f + 0x68u, rd32(p + 0x2cu));
                                                ta = targs(f + 0x3cu, 0u, 0u, 0u, 1.0f, f);
                                                tc_call(0x8c0622f6u, &ta);
                                                wr32(f - 0x4u, 0u);
                                                wr32(f - 0x8u, 0u);
                                                wr32(f - 0xcu, 0u);
                                                wr32(f - 0x10u, f + 0x3cu);
                                                ta = targs(rd32(t1), 0u, 0u, 0u, 0.0f, f - 0x10u);
                                                ret = tc_call(0x8c040f5au, &ta);
                                                ta = targs(ret, 0u, f + 0x3cu, 0u, 0.0f, f - 0xcu);
                                                tc_call(0x8c065df6u, &ta);
                                            }
                                            if (rd32(t1 + 0x4u) != 0u && rd32(0x8c0a7304u) == 0u) {
                                                wrf32(f + 0x34u, 0.0f);
                                                ta = targs(rd32(t1 + 0x4u), 0u, 0u, 0u, 0.0f, f);
                                                ret = tc_call(0x8c040ff2u, &ta);
                                                wr32(f - 0x4u, 1u);
                                                ta = targs(ret, p + 0x24u, 0u, 0u, rdf32(f + 0x34u), f - 0x4u);
                                                tc_call(0x8c04ba3au, &ta);
                                            }
                                        }
                                        wr32(p + 0x1c8u, rd32(s));
                                    }
                                }
                            } else if (s1 == 7u && rd32(f + 0x30u) == 0u) {
                                ta = targs(p + 0x24u, s, 0u, 0u, 0.0f, f);
                                ret = tc_call(0x8c04993cu, &ta);
                                if (ret != 0u) {
                                    wr32(f + 0x30u, 1u);
                                    ta = targs(p + 0x24u, s + 0x18u, 0x30u, 0u, 0.0f, f);
                                    tc_call(0x8c04efa8u, &ta);
                                    wr32(p + 0x230u, rd32(p + 0x24u));
                                    wr32(p + 0x234u, rd32(p + 0x28u));
                                    wr32(p + 0x238u, rd32(p + 0x2cu));
                                    if ((rd32(p + 0x1b4u) & 0x20u) != 0u) {
                                        ta = targs(rd32(p + 0x218u), rd32(p + 0x21cu), 0u, 0u, 0.0f, f);
                                        t2 = tc_call(0x8c0396c8u, &ta);
                                        if (t2 != 0u) {
                                            wrf32(f + 0x68u, rdf32(t2));
                                            wrf32(f + 0x64u, 0.0f);
                                            wrf32(f + 0x60u, 0.0f);
                                            if ((rd32(rd32(p + 0x1bcu) + 0x64u) & 0x20u) != 0u) {
                                                ta = targs(rd32(rd32(p + 0x1bcu) + 0x108u) + 0xa8u, 0u, 0u, 0u, 0.0f, f);
                                                fr0 = tc_callf(0x8c0612e4u, &ta);
                                                fr0 = sqrt_f32(fr0);
                                                wrf32(f + 0x68u, rdf32(f + 0x68u) + fr0);
                                            }
                                            ta = targs(p + 0xa8u, p, f + 0x60u, 0u, 0.0f, f);
                                            tc_call(0x8c062d38u, &ta);
                                        }
                                    }
                                    ta = targs(p + 0xf8u, 0u, 0u, 0u, 0.0f, f);
                                    tc_call(0x8c04472au, &ta);
                                    if (rd32(0x8c0a7304u) == 0u) {
                                        wrf32(f + 0x38u, 0.0f);
                                        ta = targs(0x40000005u, 0u, 0u, 0u, 0.0f, f);
                                        ret = tc_call(0x8c040ff2u, &ta);
                                        wr32(f - 0x4u, 1u);
                                        ta = targs(ret, p + 0x24u, 0u, 0u, rdf32(f + 0x38u), f - 0x4u);
                                        tc_call(0x8c04ba3au, &ta);
                                    }
                                    wr32(f - 0x4u, 0u);
                                    wr32(f - 0x8u, 0u);
                                    wr32(f - 0xcu, 0u);
                                    ta = targs(0x40000001u, 0u, 0u, 0u, 0.0f, f - 0xcu);
                                    ret = tc_call(0x8c040f5au, &ta);
                                    ta = targs(ret, 0u, p, 0u, 0.0f, f - 0xcu);
                                    tc_call(0x8c065df6u, &ta);
                                    ta = targs(p, 0u, 0u, 0u, 0.0f, f);
                                    tc_call(0x8c01687cu, &ta);
                                }
                            }
                        }
                    }
                    wr32(f + 0x08u, rd32(rd32(f + 0x08u)));
                }

                /* x++ */
                wr32(f + 0x0cu, rd32(f + 0x0cu) + 1u);
            }

            /* y++ */
            wr32(f + 0x14u, rd32(f + 0x14u) + 1u);
            wr32(f + 0x18u, rd32(f + 0x18u) + rd32(a + 0x3cu));
        }

        /* z++ */
        wr32(f + 0x10u, rd32(f + 0x10u) + 1u);
        wr32(f + 0x20u, rd32(f + 0x20u) + e);
    }

    if (rd32(f + 0x2cu) == 0u) {
        wr32(p + 0x1c8u, 0xffffffffu);
    }
    return 0u;
}
