#include "tc_rt.h"

/* Argument block for a call made with r15 = sp: r4..r7, and the stack words at sp..sp+28. */
static TcArgs args_at(u32 sp, u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs a;
    u32 i;

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    for (i = 0; i < 8; i++) {
        a.fr[i] = 0.0f;
        a.s[i] = rd32(sp + 4 * i);
    }
    return a;
}

static u32 call_r(u32 target, u32 sp, u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs a = args_at(sp, r4, r5, r6, r7);
    return tc_call(target, &a);
}

static u32 call_r_fr4(u32 target, u32 sp, u32 r4, u32 r5, u32 r6, u32 r7, f32 fr4)
{
    TcArgs a = args_at(sp, r4, r5, r6, r7);
    a.fr[0] = fr4;
    return tc_call(target, &a);
}

static f32 callf_r(u32 target, u32 sp, u32 r4)
{
    TcArgs a = args_at(sp, r4, 0u, 0u, 0u);
    return tc_callf(target, &a);
}

/* fsqrt, correctly rounded (the runtime has no sqrt). Newton iteration gives y within about one ulp
 * of sqrt(x); then the exact residual x - y*y (Dekker product, all f32) picks the neighbour of y
 * that is nearest to sqrt(x). */
static f32 fsqrt_f32(f32 x)
{
    f32 y;
    f32 u;
    f32 ulp;
    f32 ulp_dn;
    f32 c;
    f32 yh;
    f32 yl;
    f32 p;
    f32 e;
    f32 r;
    u32 i;

    if (x == 0.0f || x != x || x > 3.4028234e38f) {
        return x;
    }
    if (x < 0.0f) {
        return (x - x) / (x - x);
    }
    y = 1.0f;
    for (i = 0; i < 100; i++) {
        y = 0.5f * (y + x / y);
    }
    /* u = 2^E with 2^E <= y < 2^(E+1); ulp = 2^(E-23) */
    u = 1.0f;
    while (u * 2.0f <= y) {
        u = u * 2.0f;
    }
    while (u > y) {
        u = u * 0.5f;
    }
    ulp = u / 8388608.0f;
    ulp_dn = (y == u) ? ulp * 0.5f : ulp;
    c = 4097.0f * y;
    yh = c - (c - y);
    yl = y - yh;
    p = y * y;
    e = (((yh * yh - p) + yh * yl) + yl * yh) + yl * yl;
    r = (x - p) - e;
    if (r > y * ulp) {
        return y + ulp;
    }
    if (r < -(y * ulp_dn)) {
        return y - ulp_dn;
    }
    return y;
}

u32 fn_8c017978(s32 param_r4)
{
    /* r15 after the prologue: entry r15 is 0x8cffe000, less 6 pushes and 0x38. */
    u32 sp = 0x8cffe000u - 0x50u;
    u32 r10 = (u32)param_r4;
    u32 r9 = 0u;
    u32 r12;
    u32 r13;
    u32 t;
    u32 t2;
    u32 p;
    u32 i;
    f32 f;

    r13 = rd32(rd32(r10 + 444u) + 264u);
    wr32(r10 + 548u, rd32(0x8c0a76c4u));
    wr32(r10 + 556u, rd32(0x8c0a76c4u));
    t = call_r(0x8c0393dc, sp, rd32(r10 + 536u), 0u, 0u, 0u);
    if (t == 2u || t == 3u) {
        call_r(0x8c0113b8, sp, r10, r13, rd32(r10 + 544u), 0u);
    } else if (t == 4u) {
        call_r(0x8c016c1c, sp, rd32(r10 + 444u), r10, 0u, 0u);
    }

    wr32(r10 + 560u, rd32(r10 + 36u));
    wr32(r10 + 564u, rd32(r10 + 40u));
    wr32(r10 + 568u, rd32(r10 + 44u));
    r12 = call_r(0x8c03941c, sp, rd32(r10 + 536u), rd32(r10 + 540u), 0u, 0u);
    if (r12 != 0u) {
        wr32(sp - 4u, 0x8c011502u);
        wr32(sp - 8u, r9);
        wr32(sp - 12u, rd32(r10 + 544u));
        wr32(sp - 16u, r13);
        t = call_r(0x8c040f5a, sp - 16u, r12, 0u, 0u, 0u);
        call_r(0x8c065df6, sp - 12u, t, 0u, r10, r13);
    }

    if ((rd32(r10 + 436u) & 0x200u) != 0u) {
        t = call_r(0x8c039550, sp, rd32(r10 + 536u), rd32(r10 + 540u), 0u, 0u);
        r13 = t;
        if (r13 != 0u) {
            wr32(sp, r10 + 36u);
            if (rd32(0x8c0a7304u) == 0u) {
                wrf32(sp + 4u, 0.0f);
                t = call_r(0x8c040ff2, sp, r13, 0u, 0u, 0u);
                wr32(sp - 4u, 1u);
                call_r_fr4(0x8c04ba3a, sp - 4u, t, rd32(sp), 0u, 0u, rdf32(sp + 4u));
            }
        }
    }

    t = call_r(0x8c039584, sp, rd32(r10 + 536u), rd32(r10 + 540u), 0u, 0u);
    if (t != 0u) {
        wr32(sp, r10);
        wr32(sp + 12u, 0x8c042060u);
        wrf32(sp + 16u, 0.0f);
        wr32(sp + 8u, r10 + 36u);
        t2 = call_r(0x8c040ff2, sp, t, 0u, 0u, 0u);
        wr32(sp - 4u, r9);
        t = call_r_fr4(0x8c04ba3a, sp - 4u, t2, rd32(sp + 8u), rd32(sp + 12u), rd32(sp),
                       rdf32(sp + 16u));
        wr32(r10 + 576u, t);
    }

    if ((rd32(r10 + 436u) & 0x20u) != 0u) {
        r12 = r10 + 0x54u;
        t = call_r(0x8c0396c8, sp, rd32(r10 + 536u), rd32(r10 + 540u), 0u, 0u);
        r13 = t;
        if (r13 != 0u) {
            f32 fr5 = rdf32(r13);

            wrf32(sp + 52u, fr5);
            wrf32(sp + 48u, 0.0f);
            wrf32(sp + 44u, 0.0f);
            p = rd32(r10 + 444u);
            if ((rd32(p + 100u) & 0x20u) != 0u) {
                f = callf_r(0x8c0612e4, sp, rd32(p + 264u) + 168u);
                f = fsqrt_f32(f);
                wrf32(sp + 52u, rdf32(sp + 52u) + f);
            }
            call_r(0x8c062d38, sp, r12 + 0x54u, r10, sp + 44u, 0u);
            wrf32(r10 + 0xd8u, rdf32(r13 + 4u));
        } else {
            wrf32(r10 + 0xa8u, 0.0f);
            wrf32(r10 + 0xb0u, 0.0f);
            wrf32(r10 + 0xacu, 0.0f);
        }
        wrf32(r10 + 0x9cu, 0.0f);
        wrf32(r10 + 0xa4u, 0.0f);
        wrf32(r10 + 0xa0u, 0.0f);
        wrf32(r10 + 0xb4u, 0.0f);
        wrf32(r10 + 0xbcu, 0.0f);
        wrf32(r10 + 0xb8u, 0.0f);
        wrf32(r10 + 0xc0u, 0.0f);
        wrf32(r10 + 0xc8u, 0.0f);
        wrf32(r10 + 0xc4u, 0.0f);
    }

    t = call_r(0x8c039474, sp, rd32(r10 + 536u), rd32(r10 + 540u), 0u, 0u);
    if (t != 0u) {
        wr32(r10 + 436u, rd32(r10 + 436u) | 0x800u);
        wr32(r10 + 572u, r9);
        if ((rd32(r10 + 436u) & 0x40u) != 0u) {
            wr32(r10 + 436u, rd32(r10 + 436u) | 0x1000u);
            wr32(r10 + 460u, r10 + 464u);
            call_r(0x8c017208, sp, r10 + 464u, 0u, 0u, 0u);
        }
    }

    t = call_r(0x8c039446, sp, rd32(r10 + 536u), rd32(r10 + 540u), 0u, 0u);
    if (t != 0u) {
        wr32(r10 + 436u, rd32(r10 + 436u) | 0x10u);
        wr32(r10 + 556u, rd32(r10 + 548u));
    }

    t = call_r(0x8c039526, sp, rd32(r10 + 536u), rd32(r10 + 540u), 0u, 0u);
    if ((s32)t > 0) {
        wr32(r10 + 436u, rd32(r10 + 436u) | 2u);
        wr32(r10 + 552u, t + rd32(r10 + 548u));
    }

    t = call_r(0x8c0393f2, sp, rd32(r10 + 536u), rd32(r10 + 540u), 0u, 0u);
    if (t != 0u) {
        wr32(r10 + 52u, call_r(0x8c040f38, sp, t, 0u, 0u, 0u));
    }

    wr32(r10 + 48u, 2u);
    if (rd32(r10 + 52u) != 0u) {
        if ((rd8(r10 + 48u) & 1u) != 1u) {
            f32 f5;
            f32 f6;
            f32 f7;

            call_r(0x8c062d38, sp, sp + 44u, r10, rd32(r10 + 52u) + 12u, 0u);
            f5 = rdf32(r10 + 36u);
            f7 = rdf32(r10 + 40u);
            f5 = f5 + rdf32(sp + 44u);
            f7 = f7 + rdf32(sp + 48u);
            f6 = rdf32(r10 + 44u);
            f6 = f6 + rdf32(sp + 52u);
            wrf32(r10 + 44u, f6);
            wrf32(r10 + 40u, f7);
            wrf32(r10 + 36u, f5);
            wr32(r10 + 48u, rd32(r10 + 48u) | 1u);
        }
    }

    call_r_fr4(0x8c0622f6, sp, sp + 20u, 0u, 0u, 0u, 1.0f);
    for (i = 0; i < 9; i++) {
        wr32(r10 + 84u + 4u * i, rd32(sp + 20u + 4u * i));
    }
    for (i = 0; i < 9; i++) {
        wr32(r10 + 120u + 4u * i, rd32(sp + 20u + 4u * i));
    }

    call_r(0x8c05ba5a, sp, r10, rd32(r10 + 460u), 3u, 0u);
    wr32(rd32(0x8c0c78a0u) + 184u, rd32(0x8c0fcfe0u));

    t = call_r(0x8c044156, sp, r10 + 248u, 0u, 0u, 0u);
    if (t == 0u) {
        call_r(0x8c016dc0, sp, r10, 0u, 0u, 0u);
        return 0u;
    }

    if ((rd32(r10 + 436u) & 0x800u) != 0u) {
        t = call_r(0x8c039474, sp, rd32(r10 + 536u), rd32(r10 + 540u), 0u, 0u);
        r13 = t;
        if (r13 != 0u) {
            call_r(0x8c011498, sp, sp + 44u, r10, rd32(r13), 0u);
            call_r(0x8c011498, sp, sp + 32u, r10, rd32(r13 + 4u), 0u);
            wr32(sp - 4u, r9);
            wr32(sp - 8u, r9);
            wr32(sp - 12u, sp + 32u);
            wr32(sp - 16u, sp + 44u);
            t2 = call_r(0x8c040f5a, sp - 16u, rd32(r13 + 8u), 0u, 0u, 0u);
            t = call_r(0x8c065df6, sp - 12u, t2, 0u, r10, sp + 44u);
            wr32(r10 + 572u, t);
        }
    }

    wr32(r10 + 436u, rd32(r10 + 436u) & 0xfffffff7u);
    return 1u;
}
