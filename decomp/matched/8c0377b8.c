#include "tc_rt.h"

/* Calls 8c062e1e(r4, r5) and returns its r0. */
static u32 call_u32(u32 target, u32 arg0, u32 arg1)
{
    TcArgs args = { { 0, 0, 0, 0 }, { 0 }, { 0 } };

    args.r[0] = arg0;
    args.r[1] = arg1;
    return tc_call(target, &args);
}

/* Calls 8c0612cc(r4, r5) and returns its fr0. */
static f32 call_f32(u32 target, u32 arg0, u32 arg1)
{
    TcArgs args = { { 0, 0, 0, 0 }, { 0 }, { 0 } };

    args.r[0] = arg0;
    args.r[1] = arg1;
    return tc_callf(target, &args);
}

static f32 fabs_f32(f32 x)
{
    if (x < 0.0f) {
        return -x;
    }
    return x;
}

/* Three-word copy, in the same load/store order as the original. */
static void copy3(u32 dst, u32 src)
{
    u32 w0 = rd32(src);
    u32 w1 = rd32(src + 0x4);

    wr32(dst, w0);
    wr32(dst + 0x4, w1);
    wr32(dst + 0x8, rd32(src + 0x8));
}

/* Multiplies the three floats at base by -1.0f (fldi1; fneg; fmul). */
static void negate3(u32 base)
{
    f32 m1 = 1.0f;
    f32 x0;
    f32 x1;
    f32 x2;

    m1 = -m1;
    x0 = rdf32(base);
    x1 = rdf32(base + 0x4);
    x2 = rdf32(base + 0x8);
    x0 = x0 * m1;
    x1 = x1 * m1;
    x2 = x2 * m1;
    wrf32(base + 0x8, x2);
    wrf32(base + 0x4, x1);
    wrf32(base, x0);
}

void fn_8c0377b8(f32 param_2, u32 param_3)
{
    /* r15 after the prologue: entry 0x8cffe000, minus 12 bytes of pushes, minus 0x48. */
    u32 sp = 0x8cffdfac;
    u32 r12 = param_3;
    f32 fr0;
    f32 fr2;
    f32 fr3;
    f32 fr4;

    wrf32(sp + 0x8, param_2);
    (void)call_u32(0x8c062e1e, sp + 0x24, rd32(sp + 0x8));

    fr0 = call_f32(0x8c0612cc, sp + 0x3c, r12);
    wrf32(sp + 0x4, fr0);
    copy3(sp + 0x18, r12);
    fr0 = call_f32(0x8c0612cc, sp + 0x3c, r12 + 0xc);
    fr3 = fr0;
    fr2 = rdf32(sp + 0x4);
    fr4 = fr0;
    if (fabs_f32(fr3) > fabs_f32(fr2)) {
        wrf32(sp + 0x4, fr4);
        copy3(sp + 0x18, r12 + 0xc);
    }

    fr0 = call_f32(0x8c0612cc, sp + 0x3c, r12 + 0x18);
    fr3 = fr0;
    fr2 = rdf32(sp + 0x4);
    fr4 = fr0;
    if (fabs_f32(fr3) > fabs_f32(fr2)) {
        wrf32(sp + 0x4, fr4);
        copy3(sp + 0x18, r12 + 0x18);
    }

    fr3 = 0.0f;
    fr2 = rdf32(sp + 0x4);
    if (fr3 > fr2) {
        negate3(sp + 0x18);
    }

    fr0 = call_f32(0x8c0612cc, sp + 0x30, r12);
    wrf32(sp, fr0);
    copy3(sp + 0xc, r12);
    fr0 = call_f32(0x8c0612cc, sp + 0x30, r12 + 0xc);
    fr3 = fr0;
    fr2 = rdf32(sp);
    fr4 = fr0;
    if (fabs_f32(fr3) > fabs_f32(fr2)) {
        wrf32(sp, fr4);
        copy3(sp + 0xc, r12 + 0xc);
    }

    fr0 = call_f32(0x8c0612cc, sp + 0x30, r12 + 0x18);
    fr3 = fr0;
    fr2 = rdf32(sp);
    fr4 = fr0;
    if (fabs_f32(fr3) > fabs_f32(fr2)) {
        wrf32(sp, fr4);
        copy3(sp + 0xc, r12 + 0x18);
    }

    fr2 = rdf32(sp);
    fr3 = 0.0f;
    if (fr3 > fr2) {
        negate3(sp + 0xc);
    }

    copy3(r12 + 0xc, sp + 0xc);
    copy3(r12 + 0x18, sp + 0x18);
}
