#include "tc_rt.h"

static TcArgs targs(u32 a0, u32 a1, u32 a2, u32 a3)
{
    TcArgs t;
    u32 i;

    for (i = 0; i < 4; i++) {
        t.r[i] = 0;
        t.rlo[i] = 0;
    }
    for (i = 0; i < 8; i++) {
        t.fr[i] = 0.0f;
        t.s[i] = 0;
    }
    t.r[0] = a0;
    t.r[1] = a1;
    t.r[2] = a2;
    t.r[3] = a3;
    return t;
}

/* the original's "shift until r4 >= r5" loop: smallest 1<<k that is >= v (v is a byte) */
static u32 pow2_ge(u32 v)
{
    u32 p = 1u;

    while (p < v) {
        p = p << 1;
    }
    return p;
}

u32 fn_8c074596(u32 param_r4, u32 param_r5, u32 param_r6)
{
    /* F = r15 after the frame allocation: entry 0x8cffe000 - 28 (saves) - 212 */
    u32 F = 0x8cffdf10u;
    u32 r4 = 0u;
    u32 r5 = 0u;
    u32 r6 = 0u;
    u32 r9 = 0u;
    u32 r10 = 0u;
    u32 r11 = 0u;
    u32 r12 = 0u;
    u32 r1v = 0u;
    u32 r2v = 0u;
    u32 r3v = 0u;
    u32 prod = 0u;
    u32 ret = 0u;
    u32 ret1078 = 0u;
    u32 ret10bc = 0u;
    u32 ret67 = 0u;
    u32 p = 0u;
    u32 xval = 0u;
    u32 x4 = 0u;
    u32 x7 = 0u;
    s32 fpul = 0;
    f32 fr2 = 0.0f;
    f32 fr3 = 0.0f;
    f32 fr4 = 0.0f;
    f32 fr5 = 0.0f;
    TcArgs a;

    wr32(F + 0x1cu, param_r4);
    wr32(F + 0x08u, param_r5);
    wr32(F + 0x14u, param_r6);
    wr32(F + 0x00u, param_r6);

    /* 0x8c0c1374(param_r5, param_r6, F+172) */
    a = targs(param_r5, param_r6, F + 0xacu, 0u);
    (void)tc_call(0x8c0c1374u, &a);

    /* 0x8c04eed8(F+176, 36) */
    a = targs(F + 0xb0u, 0x24u, 0u, 0u);
    (void)tc_call(0x8c04eed8u, &a);

    wr32(F + 0xb8u, 1u);
    wr32(F + 0xbcu, 5u);
    wr32(F + 0xc0u, 5u);
    wr32(F + 0xc4u, 5u);
    wr32(F + 0x0cu, pow2_ge(rd8(F + 0xadu)));
    wr32(F + 0x04u, pow2_ge(rd8(F + 0xacu)));
    wr32(F + 0x10u, 1u);
    wr32(F + 0x00u, F + 0xb0u);

    /* 0x8c04f0cc(60) */
    a = targs(60u, 0u, 0u, 0u);
    r11 = tc_call(0x8c04f0ccu, &a);

    if (r11 != 0u) {
        /* 0x8c04eed8(r11, 60) */
        a = targs(r11, 60u, 0u, 0u);
        (void)tc_call(0x8c04eed8u, &a);
    }

    r12 = 0u;
    xval = 0u;
    if (r11 != 0u) {
        if (rd32(0x8c0a7788u) == 2u) {
            wr32(F - 4u, rd32(F + 0x10u));
            a = targs(r11, rd32(F), rd32(F + 0x04u), rd32(F + 0x0cu));
            a.s[0] = rd32(F - 4u);
            ret = tc_call(0x8c058cbeu, &a);
            if (ret != 0u) {
                xval = r11;
            } else {
                a = targs(r11, 0u, 0u, 0u);
                (void)tc_call(0x8c04f102u, &a);
                xval = 0u;
            }
        } else {
            a = targs(r11, 0u, 0u, 0u);
            (void)tc_call(0x8c04f102u, &a);
        }
    }

    wr32(param_r4, xval);
    if (xval == 0u) {
        return 0u;
    }

    /* LAB_8c074692: main body */
    r11 = 0u;
    wr32(F + 0x18u, F + 0x2cu);
    wr32(F + 0x10u, F + 0x2cu);
    r9 = rd8(F + 0xadu);
    r2v = rd8(F + 0xacu);
    prod = r9 * r2v;
    r9 = prod;

    /* 0x8c067c64(r0 = 8, r1 = prod) */
    a = targs(0u, 0u, 0u, 0u);
    a.rlo[0] = 8u;
    a.rlo[1] = prod;
    ret67 = tc_call(0x8c067c64u, &a);
    wr32(F + 0x20u, ret67);
    wr32(F + 0x04u, rd32(F + 0x14u));
    wr32(F + 0x0cu, rd32(F + 0x08u));

    /* 0x8c0c1078() */
    a = targs(0u, 0u, 0u, 0u);
    ret1078 = tc_call(0x8c0c1078u, &a);
    wr32(F + 0x00u, ret1078);
    wr32(F - 4u, ret1078);

    /* 0x8c0c10bc(rd32(F+12), rd32(F+4)) */
    a = targs(rd32(F + 0x0cu), rd32(F + 0x04u), 0u, 0u);
    ret10bc = tc_call(0x8c0c10bcu, &a);
    r2v = rd32(F - 4u);
    wr32(F + 0x08u, ret10bc + r2v);

    /* LAB_8c0746d8: do { r0 = 0x8c0c108c() } while (r0 != 0) */
    do {
        a = targs(0u, 0u, 0u, 0u);
        ret = tc_call(0x8c0c108cu, &a);
    } while (ret != 0u);

    /* 0x8c04efa8(rd32(F+24), rd32(F+8), rd32(F+32)) */
    a = targs(rd32(F + 0x18u), rd32(F + 0x08u), rd32(F + 0x20u), 0u);
    (void)tc_call(0x8c04efa8u, &a);

    /* 0x8c0c10a0() */
    a = targs(0u, 0u, 0u, 0u);
    (void)tc_call(0x8c0c10a0u, &a);

    x4 = rd32(param_r4);
    if (x4 != 0u) {
        fr4 = rdf32(x4 + 0x28u);
    } else {
        fr4 = 0.0f;
    }
    fpul = sh4_ftrc(fr4);
    r2v = rd8(F + 0xacu);
    r3v = (u32)fpul - r2v;
    wr32(F + 0x04u, r3v);
    wr32(F + 0x00u, 0x8c111fe4u);

    x4 = rd32(param_r4);
    if (x4 != 0u) {
        fr3 = rdf32(x4 + 0x28u);
    } else {
        fr3 = 0.0f;
    }
    wrf32(F + 0x28u, fr3);

    x4 = rd32(param_r4);
    if (x4 != 0u) {
        fr3 = rdf32(x4 + 0x2cu);
    } else {
        fr3 = 0.0f;
    }
    wrf32(F + 0x24u, fr3);

    fr2 = rdf32(F + 0x28u);
    fr2 = fr2 * fr3;
    fpul = sh4_ftrc(fr2);

    /* 0x8c04eed8(0x8c111fe4, FPUL << 1) */
    a = targs(0x8c111fe4u, (u32)fpul << 1, 0u, 0u);
    (void)tc_call(0x8c04eed8u, &a);

    r6 = rd32(F + 0x04u) << 1;
    r5 = 128u;

    if ((s32)r9 > 0) {
        r10 = 1u;
        do {
            r10 = r10 - 1u;
            if (r10 == 0u) {
                p = rd32(F + 0x10u);
                r10 = 8u;
                wr32(F + 0x10u, p + 1u);
                r4 = (u32)(s32)(s8)rd8(p);
            }
            r1v = r4 & 0xffu;
            p = rd32(F);
            wr32(F, p + 2u);
            if ((r1v & r5) == 0u) {
                r2v = 0u;
            } else {
                r2v = 65535u;
            }
            wr16(p, (u16)r2v);
            r11 = r11 + 1u;
            r3v = rd8(F + 0xacu);
            if ((s32)r11 >= (s32)r3v) {
                r2v = rd32(F);
                r11 = r12;
                r2v = r2v + r6;
                wr32(F, r2v);
            }
            r9 = r9 - 1u;
            r4 = r4 << 1;
        } while ((s32)r9 > 0);
    }

    /* LAB_8c0747c0 */
    x4 = rd32(param_r4);
    r6 = 0u;
    if (x4 != 0u && rd32(0x8c0a7788u) == 2u) {
        a = targs(x4, 0x8c111fe4u, 0u, 0u);
        r6 = tc_call(0x8c058abcu, &a);
    }

    if (r6 != 0u) {
        fr4 = 0.0f;
        wr32(rd32(F + 0x1cu) + 0x24u, rd32(F + 0x14u));
        wrf32(param_r4 + 0x04u, fr4);
        wrf32(param_r4 + 0x08u, fr4);

        x4 = rd32(param_r4);
        if (x4 != 0u) {
            fr5 = rdf32(x4 + 0x28u);
        } else {
            fr5 = fr4;
        }
        r3v = rd8(F + 0xacu);
        fr3 = (f32)(s32)r3v;
        fr3 = fr3 / fr5;
        wrf32(param_r4 + 0x0cu, fr3);

        x4 = rd32(param_r4);
        if (x4 != 0u) {
            fr5 = rdf32(x4 + 0x2cu);
        } else {
            fr5 = 0.0f;
        }
        r3v = rd8(F + 0xadu);
        fr3 = (f32)(s32)r3v;
        fr3 = fr3 / fr5;
        wrf32(param_r4 + 0x10u, fr3);
        wrf32(param_r4 + 0x14u, fr4);
        wrf32(param_r4 + 0x18u, fr4);
        return 1u;
    }

    /* LAB_8c074838 */
    x7 = rd32(param_r4);
    if (x7 != 0u) {
        if (rd32(0x8c0a7788u) == 2u) {
            a = targs(x7, 0u, 0u, 0u);
            (void)tc_call(0x8c058d26u, &a);
        }
        a = targs(x7, 0u, 0u, 0u);
        (void)tc_call(0x8c04f102u, &a);
    }
    wr32(param_r4, r12);
    return 0u;
}
