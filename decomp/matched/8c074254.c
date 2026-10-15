#include "tc_rt.h"

static u32 pow2ge(u32 n)
{
    u32 r = 1u;
    while (r < n) {
        r = r << 1;
    }
    return r;
}

static TcArgs mk_args(u32 base, u32 a4, u32 a5, u32 a6, u32 a7)
{
    TcArgs a;
    u32 i;
    a.r[0] = a4;
    a.r[1] = a5;
    a.r[2] = a6;
    a.r[3] = a7;
    for (i = 0u; i < 8u; i++) {
        a.fr[i] = 0.0f;
        a.s[i] = rd32(base + 4u * i);
    }
    for (i = 0u; i < 4u; i++) {
        a.rlo[i] = 0u;
    }
    return a;
}

/* fldi0 if the pointer is 0, otherwise fmov.s @(off,x) */
static f32 fld_at(u32 x, u32 off)
{
    if (x == 0u) {
        return 0.0f;
    }
    return rdf32(x + off);
}

u32 fn_8c074254(u32 param_r4, u32 param_r5, u32 param_r6)
{
    u32 sp = 0x8cffdf0cu; /* r15 after "add #-244" from entry 0x8cffe000 */
    u32 p4 = param_r4;
    u32 p5 = param_r5;
    u32 p6 = param_r6;
    u32 gl = 0x8c111fe4u;
    u32 gflag = 0x8c0a7788u;
    TcArgs a;
    u32 t12 = 0u;
    u32 cur = 0u;
    u32 x = 0u;
    u32 b176 = 0u;
    u32 b177 = 0u;
    u32 product = 0u;
    u32 ret67 = 0u;
    u32 ret1078 = 0u;
    u32 ret10bc = 0u;
    u32 rv = 0u;
    u32 r4 = 0u;
    u32 r5 = 0u;
    u32 r6 = 0u;
    u32 r9 = 0u;
    u32 r10 = 0u;
    u32 optr = 0u;
    u32 pp = 0u;
    u32 cc = 0u;
    u32 w = 0u;
    u32 v = 0u;
    u32 count = 0u;
    s32 fpul = 0;
    f32 f4 = 0.0f;
    f32 f3c = 0.0f;
    f32 f3d = 0.0f;
    f32 f2 = 0.0f;
    f32 f5 = 0.0f;
    f32 f3 = 0.0f;

    /* frame locals and first two calls */
    wr32(sp + 28u, p4);
    wr32(sp + 4u, p5);
    wr32(sp + 16u, p6);
    wr32(sp + 0u, p6);
    a = mk_args(sp, p5, p6, sp + 176u, 0u);
    (void)tc_call(0x8c0c1374u, &a);

    a = mk_args(sp, sp + 180u, 36u, 0u, 0u);
    (void)tc_call(0x8c04eed8u, &a);

    wr32(sp + 188u, 1u);
    wr32(sp + 192u, 5u);
    wr32(sp + 196u, 5u);
    wr32(sp + 200u, 5u);

    b177 = (u32)rd8(sp + 177u);
    wr32(sp + 8u, pow2ge(b177 + 1u));
    b176 = (u32)rd8(sp + 176u);
    wr32(sp + 12u, pow2ge(b176 + 1u));

    wr32(sp + 0u, 1u);
    wr32(sp + 20u, sp + 180u);
    a = mk_args(sp, 60u, 0u, 0u, 0u);
    t12 = tc_call(0x8c04f0ccu, &a);

    if (t12 != 0u) {
        a = mk_args(sp, t12, 60u, 0u, 0u);
        (void)tc_call(0x8c04eed8u, &a);
    }

    cur = 0u;
    if (t12 != 0u) {
        if (rd32(gflag) == 2u) {
            wr32(sp - 4u, rd32(sp + 0u));
            a = mk_args(sp - 4u, t12, rd32(sp + 20u), rd32(sp + 12u), rd32(sp + 8u));
            r4 = tc_call(0x8c058cbeu, &a);
            if (r4 != 0u) {
                cur = t12;
            } else {
                a = mk_args(sp, t12, 0u, 0u, 0u);
                (void)tc_call(0x8c04f102u, &a);
                cur = 0u;
            }
        } else {
            a = mk_args(sp, t12, 0u, 0u, 0u);
            (void)tc_call(0x8c04f102u, &a);
            cur = 0u;
        }
    }

    wr32(p4, cur);
    if (cur == 0u) {
        return 0u;
    }

    /* main block (8c07434e) */
    wr32(sp + 24u, sp + 48u);
    wr32(sp + 20u, sp + 48u);
    b177 = (u32)rd8(sp + 177u);
    b176 = (u32)rd8(sp + 176u);
    product = b176 * b177;
    wr32(sp + 0u, product);
    a = mk_args(sp, cur, 0u, 0u, 0u);
    a.rlo[0] = 8u;
    a.rlo[1] = product;
    a.rlo[2] = product;
    a.rlo[3] = 0x8c067c64u;
    ret67 = tc_call(0x8c067c64u, &a);
    wr32(sp + 12u, ret67);

    wr32(sp + 44u, rd32(sp + 16u));
    wr32(sp + 8u, rd32(sp + 4u));
    a = mk_args(sp, 0u, 0u, 0u, 0u);
    ret1078 = tc_call(0x8c0c1078u, &a);
    wr32(sp + 40u, ret1078);
    wr32(sp - 4u, ret1078);
    a = mk_args(sp - 4u, rd32(sp + 8u), rd32(sp + 44u), 0u, 0u);
    ret10bc = tc_call(0x8c0c10bcu, &a);
    wr32(sp + 4u, ret10bc + ret1078);

    do {
        a = mk_args(sp, 0u, 0u, 0u, 0u);
        rv = tc_call(0x8c0c108cu, &a);
    } while (rv != 0u);

    a = mk_args(sp, rd32(sp + 24u), rd32(sp + 4u), rd32(sp + 12u), 0u);
    (void)tc_call(0x8c04efa8u, &a);
    a = mk_args(sp, 0u, 0u, 0u, 0u);
    (void)tc_call(0x8c0c10a0u, &a);

    /* block A: fpul = ftrc(*(X+40)) - byte176 -> F+4 */
    x = rd32(p4);
    f4 = fld_at(x, 40u);
    fpul = sh4_ftrc(f4);
    wr32(sp + 4u, (u32)fpul - (u32)rd8(sp + 176u));

    /* block B: optr = gl + 2*(u16)ftrc(*(X+40)) + 2 */
    x = rd32(p4);
    f4 = fld_at(x, 40u);
    fpul = sh4_ftrc(f4);
    optr = gl + (((u32)(u16)fpul) << 1) + 2u;

    /* block C: F+36 = *(X+40) */
    x = rd32(p4);
    f3c = fld_at(x, 40u);
    wrf32(sp + 36u, f3c);

    /* block D: F+32 = *(X+44) */
    x = rd32(p4);
    f3d = fld_at(x, 44u);
    wrf32(sp + 32u, f3d);

    /* block E: call gl, 2*ftrc(F+36 * f3d) */
    f2 = rdf32(sp + 36u);
    f2 = f2 * f3d;
    fpul = sh4_ftrc(f2);
    r5 = ((u32)fpul) << 1;
    a = mk_args(sp, gl, r5, 0u, 0u);
    (void)tc_call(0x8c04eed8u, &a);

    /* bit-stream loop */
    r9 = 1u;
    r10 = 0u;
    while ((s32)rd32(sp + 0u) > 0) {
        r9 = r9 - 1u;
        if (r9 == 0u) {
            pp = rd32(sp + 20u);
            r9 = 8u;
            wr32(sp + 20u, pp + 1u);
            r5 = (u32)(s32)(s8)rd8(pp);
        }
        r4 = ((r5 & 0x80u) != 0u) ? 0xffffu : 0u;
        wr16(optr, (u16)r4);
        if ((u16)r4 != 0u) {
            wr16(optr - 2u, (u16)r4);
            x = rd32(p4);
            f4 = fld_at(x, 40u);
            v = (u32)(u16)sh4_ftrc(f4);
            wr16(optr - 2u * v, (u16)r4);
            x = rd32(p4);
            f4 = fld_at(x, 40u);
            v = (u32)(u16)sh4_ftrc(f4);
            wr16(optr - 2u * v - 2u, (u16)r4);
        }
        r10 = r10 + 1u;
        cc = (u32)rd8(sp + 176u);
        optr = optr + 2u;
        if ((s32)r10 >= (s32)cc) {
            w = rd32(sp + 4u);
            r10 = 0u;
            optr = optr + (w << 1);
        }
        r5 = r5 << 1;
        count = rd32(sp + 0u) - 1u;
        wr32(sp + 0u, count);
    }

    /* exit path */
    x = rd32(p4);
    if (x != 0u && rd32(gflag) == 2u) {
        a = mk_args(sp, x, gl, 0u, 0u);
        r6 = tc_call(0x8c058abcu, &a);
    } else {
        r6 = 0u;
    }

    if (r6 != 0u) {
        wr32(rd32(sp + 28u) + 36u, rd32(sp + 16u));
        wrf32(p4 + 4u, 0.0f);
        wrf32(p4 + 8u, 0.0f);
        x = rd32(p4);
        f5 = fld_at(x, 40u);
        b176 = (u32)rd8(sp + 176u);
        f3 = (f32)(s32)(b176 + 1u);
        f3 = f3 / f5;
        wrf32(p4 + 12u, f3);
        x = rd32(p4);
        f5 = fld_at(x, 44u);
        b177 = (u32)rd8(sp + 177u);
        f3 = (f32)(s32)(b177 + 1u);
        f3 = f3 / f5;
        wrf32(p4 + 16u, f3);
        wrf32(p4 + 20u, 0.0f);
        wrf32(p4 + 24u, 0.0f);
        return 1u;
    }

    x = rd32(p4);
    if (x != 0u) {
        if (rd32(gflag) == 2u) {
            a = mk_args(sp, x, 0u, 0u, 0u);
            (void)tc_call(0x8c058d26u, &a);
        }
        a = mk_args(sp, x, 0u, 0u, 0u);
        (void)tc_call(0x8c04f102u, &a);
    }
    wr32(p4, 0u);
    return 0u;
}
