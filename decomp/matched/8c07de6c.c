#include "tc_rt.h"

/* |x| as a bit operation: clears the sign bit only. */
static f32 abs_f32(f32 x)
{
    union {
        f32 f;
        u32 u;
    } v;

    v.f = x;
    v.u &= 0x7fffffffu;
    return v.f;
}

static s32 rd8s(u32 addr)
{
    return (s32)(s8)rd8(addr);
}

/* base + 12 * index, index is a sign-extended byte. */
static u32 vec_at(u32 base, s32 index)
{
    return base + 12u * (u32)index;
}

/* three words, bit copy. */
static void copy_vec(u32 dst, u32 src)
{
    u32 w0 = rd32(src);
    u32 w1 = rd32(src + 4u);
    u32 w2 = rd32(src + 8u);

    wr32(dst, w0);
    wr32(dst + 4u, w1);
    wr32(dst + 8u, w2);
}

/* W (frame+0x110) += vector at x. Stores W2, W1, W0 in that order. */
static void w_add(u32 fp, u32 x)
{
    u32 w = fp + 0x110u;
    f32 x0 = rdf32(x);
    f32 w0 = rdf32(w);
    f32 x1 = rdf32(x + 4u);
    f32 w1 = rdf32(w + 4u);
    f32 x2 = rdf32(x + 8u);
    f32 w2 = rdf32(w + 8u);

    wrf32(w + 8u, w2 + x2);
    wrf32(w + 4u, w1 + x1);
    wrf32(w, w0 + x0);
}

/* W (frame+0x110) = vector at x (bit copy). */
static void w_copy(u32 fp, u32 x)
{
    copy_vec(fp + 0x110u, x);
}

/* pa[2], pa[1], pa[0] = W * (1 / count). */
static void w_scale_store(u32 fp, u32 pa, s32 count)
{
    u32 w = fp + 0x110u;
    f32 cnt = (f32)count;
    f32 inv = 1.0f / cnt;
    f32 w0 = rdf32(w);
    f32 w1 = rdf32(w + 4u);
    f32 w2 = rdf32(w + 8u);

    wrf32(pa + 8u, w2 * inv);
    wrf32(pa + 4u, w1 * inv);
    wrf32(pa, w0 * inv);
}

/* call 0x8c07dd46: r4..r7, stack arg s0 pushed at frame-4. */
static u32 call_dd46(u32 fp, u32 r4, u32 r5, u32 r6, u32 r7, u32 s0)
{
    TcArgs a = { { 0u, 0u, 0u, 0u },
                 { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                 { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
                 { 0u, 0u, 0u, 0u } };
    u32 sp = fp - 4u;
    u32 k;

    wr32(sp, s0);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    for (k = 0u; k < 8u; k++) {
        a.s[k] = rd32(sp + 4u * k);
    }
    return tc_call(0x8c07dd46u, &a);
}

/* call 0x8c0612cc: r4, r5, returns fr0. */
static f32 call_0612cc(u32 fp, u32 r4, u32 r5)
{
    TcArgs a = { { 0u, 0u, 0u, 0u },
                 { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                 { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
                 { 0u, 0u, 0u, 0u } };
    u32 k;

    a.r[0] = r4;
    a.r[1] = r5;
    for (k = 0u; k < 8u; k++) {
        a.s[k] = rd32(fp + 4u * k);
    }
    return tc_callf(0x8c0612ccu, &a);
}

void fn_8c07de6c(u32 param_r4, u32 param_r5, u32 param_r6, u32 param_r7, u32 param_s0)
{
    const u32 fp = 0x8cffdec8u;
    u32 pa;
    u32 q;
    u32 qq;
    u32 cb;
    u32 ab;
    u32 cur;
    u32 r8;
    u32 r9;
    u32 r10;
    u32 r12;
    s32 r11;

    /* prologue pushes: r13, r12, r11, r10, r9, r8, PR (values not modelled: 0) */
    wr32(0x8cffdffcu, 0u);
    wr32(0x8cffdff8u, 0u);
    wr32(0x8cffdff4u, 0u);
    wr32(0x8cffdff0u, 0u);
    wr32(0x8cffdfecu, 0u);
    wr32(0x8cffdfe8u, 0u);
    wr32(0x8cffdfe4u, 0u);

    wr32(fp, param_r4);
    wr32(fp + 0x10u, param_r5);
    wr32(fp + 0x0cu, param_r6);
    wr32(fp + 0x18u, param_r7);
    pa = rd32(fp);
    wrf32(pa + 0x18u, -rdf32(0x8c0a0ee4u));
    wr32(fp + 0x20u, 6u);
    wr32(fp + 0x24u, 0x8c0ad6ecu);
    wr32(fp + 0x30u, 0x8c0ad6d4u);
    wr32(fp + 0x08u, rd32(fp + 0x18u));

    /* ---- section 1 (outer loop over F+0x20) ---- */
    while ((s32)rd32(fp + 0x20u) > 0) {
        f32 t0;
        f32 t;
        f32 d;
        f32 f4;
        f32 fr2;
        f32 fr3;
        f32 c;
        f32 g;

        r11 = 0;
        wrf32(fp + 0x04u, -rdf32(0x8c0a0ee4u));
        q = rd32(fp + 0x24u);
        r12 = rd32(fp + 0x10u);
        r10 = vec_at(r12, rd8s(q));
        r8 = vec_at(r12, rd8s(q + 1u));
        r9 = vec_at(r12, rd8s(q + 2u));
        wr32(fp + 0x3cu, vec_at(r12, rd8s(q + 3u)));

        qq = rd32(fp + 0x30u);
        cb = rd32(fp + 0x18u);
        wr32(fp + 0x38u, vec_at(cb, rd8s(qq)));
        wr32(fp + 0x40u, vec_at(cb, rd8s(qq + 1u)));
        wr32(fp + 0x44u, vec_at(cb, rd8s(qq + 2u)));
        wr32(fp + 0x34u, vec_at(cb, rd8s(qq + 3u)));

        cur = rd32(fp + 0x08u);
        t0 = call_0612cc(fp, r10, cur);
        wrf32(fp + 0x4cu, t0);
        wr32(fp + 0x2cu, 6u);
        wr32(fp + 0x28u, 0x8c0ad6ecu);

        /* ---- inner loop J1 over F+0x2c ---- */
        while ((s32)rd32(fp + 0x2cu) > 0) {
            q = rd32(fp + 0x28u);
            ab = rd32(fp + 0x0cu);
            copy_vec(fp + 0xb0u, vec_at(ab, rd8s(q)));
            copy_vec(fp + 0xbcu, vec_at(ab, rd8s(q + 1u)));
            copy_vec(fp + 0xc8u, vec_at(ab, rd8s(q + 2u)));
            copy_vec(fp + 0xd4u, vec_at(ab, rd8s(q + 3u)));

            {
                u32 tp = fp + 0x50u;
                u32 n1;
                u32 n2;
                u32 n3;
                u32 n4;

                n1 = call_dd46(fp, fp + 0xb0u, tp, 4u, r10, rd32(fp + 0x38u));
                if (n1 != 0u) {
                    n2 = call_dd46(fp, tp, fp + 0xb0u, n1, r8, rd32(fp + 0x40u));
                    if (n2 != 0u) {
                        n3 = call_dd46(fp, fp + 0xb0u, tp, n2, r9, rd32(fp + 0x44u));
                        if (n3 != 0u) {
                            n4 = call_dd46(fp, tp, fp + 0xb0u, n3,
                                           rd32(fp + 0x3cu), rd32(fp + 0x34u));
                            wr32(fp + 0x1cu, n4);
                            if (n4 != 0u) {
                                r12 = fp + 0xb0u;
                                /* ---- K loop over F+0x1c ---- */
                                while ((s32)rd32(fp + 0x1cu) > 0) {
                                    t = call_0612cc(fp, r12, rd32(fp + 0x08u));
                                    d = rdf32(fp + 0x4cu) - t;
                                    c = rdf32(0x8c07e088u);
                                    f4 = rdf32(fp + 0x04u);
                                    fr2 = abs_f32(d - f4);
                                    fr3 = f4 * c;
                                    if (fr3 > fr2) {
                                        if (d > rdf32(fp + 0x04u)) {
                                            wrf32(fp + 0x04u, d);
                                        }
                                        w_add(fp, r12);
                                        r11 = r11 + 1;
                                    } else {
                                        if (d > rdf32(fp + 0x04u)) {
                                            wrf32(fp + 0x04u, d);
                                            r11 = 1;
                                            w_copy(fp, r12);
                                        }
                                    }
                                    r12 = r12 + 12u;
                                    wr32(fp + 0x1cu, rd32(fp + 0x1cu) - 1u);
                                }
                            }
                        }
                    }
                }
            }

            /* J1 continue (8c07e0b8) */
            wr32(fp + 0x2cu, rd32(fp + 0x2cu) - 1u);
            wr32(fp + 0x28u, rd32(fp + 0x28u) + 4u);
        }

        /* post 1 (8c07e0ce) */
        c = rdf32(0x8c07e174u);
        f4 = rdf32(fp + 0x04u);
        if (f4 > c) {
            if (0.0f > f4) {
                wrf32(fp + 0x04u, 0.0f);
            }
        }
        f4 = rdf32(fp + 0x04u);
        if (!(0.0f > f4)) {
            pa = rd32(fp);
            g = -rdf32(pa + 0x18u);
            if (g > f4) {
                w_scale_store(fp, pa, r11);
                wrf32(pa + 0x18u, -rdf32(fp + 0x04u));
                cur = rd32(fp + 0x08u);
                wr32(pa + 0x0cu, rd32(cur));
                wr32(pa + 0x10u, rd32(cur + 4u));
                wr32(pa + 0x14u, rd32(cur + 8u));
            }
        }

        /* update (8c07e13c) */
        wr32(fp + 0x20u, rd32(fp + 0x20u) - 1u);
        wr32(fp + 0x24u, rd32(fp + 0x24u) + 4u);
        wr32(fp + 0x30u, rd32(fp + 0x30u) + 4u);
        wr32(fp + 0x08u, rd32(fp + 0x08u) + 12u);
    }

    /* ---- section 2 (outer loop over F+0x20, second table) ---- */
    wr32(fp + 0x20u, 6u);
    wr32(fp + 0x24u, 0x8c0ad6ecu);
    wr32(fp + 0x18u, 0x8c0ad6d4u);
    wr32(fp + 0x08u, param_s0);

    while ((s32)rd32(fp + 0x20u) > 0) {
        f32 t0;
        f32 t;
        f32 d;
        f32 f14;
        f32 fr2;
        f32 g;

        wrf32(fp + 0x14u, -rdf32(0x8c0a0ee4u));
        r11 = 0;
        q = rd32(fp + 0x24u);
        r12 = rd32(fp + 0x0cu);
        r10 = vec_at(r12, rd8s(q));
        r8 = vec_at(r12, rd8s(q + 1u));
        r9 = vec_at(r12, rd8s(q + 2u));
        wr32(fp + 0x3cu, vec_at(r12, rd8s(q + 3u)));

        qq = rd32(fp + 0x18u);
        wr32(fp + 0x44u, vec_at(param_s0, rd8s(qq)));
        wr32(fp + 0x38u, vec_at(param_s0, rd8s(qq + 1u)));
        wr32(fp + 0x40u, vec_at(param_s0, rd8s(qq + 2u)));
        wr32(fp + 0x34u, vec_at(param_s0, rd8s(qq + 3u)));

        cur = rd32(fp + 0x08u);
        t0 = call_0612cc(fp, r10, cur);
        wrf32(fp + 0x48u, t0);
        wr32(fp + 0x2cu, 6u);
        wr32(fp + 0x28u, 0x8c0ad6ecu);

        /* ---- inner loop J2 over F+0x2c ---- */
        while ((s32)rd32(fp + 0x2cu) > 0) {
            q = rd32(fp + 0x28u);
            ab = rd32(fp + 0x10u);
            copy_vec(fp + 0xb0u, vec_at(ab, rd8s(q)));
            copy_vec(fp + 0xbcu, vec_at(ab, rd8s(q + 1u)));
            copy_vec(fp + 0xc8u, vec_at(ab, rd8s(q + 2u)));
            copy_vec(fp + 0xd4u, vec_at(ab, rd8s(q + 3u)));

            {
                u32 tp = fp + 0x50u;
                u32 n1;
                u32 n2;
                u32 n3;
                u32 n4;

                n1 = call_dd46(fp, fp + 0xb0u, tp, 4u, r10, rd32(fp + 0x44u));
                if (n1 != 0u) {
                    n2 = call_dd46(fp, tp, fp + 0xb0u, n1, r8, rd32(fp + 0x38u));
                    if (n2 != 0u) {
                        n3 = call_dd46(fp, fp + 0xb0u, tp, n2, r9, rd32(fp + 0x40u));
                        if (n3 != 0u) {
                            n4 = call_dd46(fp, tp, fp + 0xb0u, n3,
                                           rd32(fp + 0x3cu), rd32(fp + 0x34u));
                            wr32(fp + 0x1cu, n4);
                            if (n4 != 0u) {
                                r12 = fp + 0xb0u;
                                /* ---- K2 loop over F+0x1c ---- */
                                while ((s32)rd32(fp + 0x1cu) > 0) {
                                    t = call_0612cc(fp, r12, rd32(fp + 0x08u));
                                    d = rdf32(fp + 0x48u) - t;
                                    f14 = rdf32(fp + 0x14u);
                                    fr2 = abs_f32(d - f14);
                                    if (1.0f > fr2) {
                                        if (d > rdf32(fp + 0x14u)) {
                                            wrf32(fp + 0x14u, d);
                                        }
                                        w_add(fp, r12);
                                        r11 = r11 + 1;
                                    } else {
                                        if (d > rdf32(fp + 0x14u)) {
                                            wrf32(fp + 0x14u, d);
                                            r11 = 1;
                                            w_copy(fp, r12);
                                        }
                                    }
                                    r12 = r12 + 12u;
                                    wr32(fp + 0x1cu, rd32(fp + 0x1cu) - 1u);
                                }
                            }
                        }
                    }
                }
            }

            /* J2 continue (8c07e376) */
            wr32(fp + 0x2cu, rd32(fp + 0x2cu) - 1u);
            wr32(fp + 0x28u, rd32(fp + 0x28u) + 4u);
        }

        /* post 2 (8c07e38c) */
        f14 = rdf32(fp + 0x14u);
        if (f14 > -1.0f) {
            if (0.0f > f14) {
                wrf32(fp + 0x14u, 0.0f);
            }
        }
        f14 = rdf32(fp + 0x14u);
        if (!(0.0f > f14)) {
            pa = rd32(fp);
            g = -rdf32(pa + 0x18u);
            if (g > f14) {
                w_scale_store(fp, pa, r11);
                wrf32(pa + 0x18u, -rdf32(fp + 0x14u));
                cur = rd32(fp + 0x08u);
                wrf32(pa + 0x14u, -rdf32(cur + 8u));
                wrf32(pa + 0x10u, -rdf32(cur + 4u));
                wrf32(pa + 0x0cu, -rdf32(cur));
            }
        }

        /* update (8c07e408) */
        wr32(fp + 0x20u, rd32(fp + 0x20u) - 1u);
        wr32(fp + 0x24u, rd32(fp + 0x24u) + 4u);
        wr32(fp + 0x18u, rd32(fp + 0x18u) + 4u);
        wr32(fp + 0x08u, rd32(fp + 0x08u) + 12u);
    }
}
