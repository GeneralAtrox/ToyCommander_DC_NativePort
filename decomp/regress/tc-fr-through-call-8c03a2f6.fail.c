#include "tc_rt.h"

/* FPSCR.DN=1: a denormal operand or result is a signed zero. Only arithmetic and compares use this. */
static f32 dn(f32 x)
{
    union {
        f32 f;
        u32 u;
    } v;

    v.f = x;
    if ((v.u & 0x7f800000u) == 0u) {
        v.u &= 0x80000000u;
    }
    return v.f;
}

/* fabs: clears the sign bit only, so a denormal stays a denormal and a NaN keeps its payload. */
static f32 fabs_bits(f32 x)
{
    union {
        f32 f;
        u32 u;
    } v;

    v.f = x;
    v.u &= 0x7fffffffu;
    return v.f;
}

/* fcmp/gt: a > b, with denormal operands as zero. */
static int fgt(f32 a, f32 b)
{
    return dn(a) > dn(b);
}

static f32 f_add(f32 a, f32 b)
{
    return dn(dn(a) + dn(b));
}

static f32 f_sub(f32 a, f32 b)
{
    return dn(dn(a) - dn(b));
}

static f32 f_mul(f32 a, f32 b)
{
    return dn(dn(a) * dn(b));
}

static f32 f_div(f32 a, f32 b)
{
    return dn(dn(a) / dn(b));
}

/* fmac FR0,FRm,FRn: FRn = FR0 * FRm + FRn */
static f32 f_fmac(f32 a, f32 b, f32 c)
{
    return f_add(f_mul(a, b), c);
}

/* The +-1.0 wrap at the end of each lane: x - 1.0 when x >= 1.0 (or NaN), x + 1.0 when x <= -1.0,
 * otherwise x unchanged (a move, so a denormal stays a denormal). */
static f32 wrap_unit(f32 x)
{
    if (fgt(1.0f, x)) {
        if (!fgt(x, -1.0f)) {
            return f_add(x, 1.0f);
        }
        return x;
    }
    return f_sub(x, 1.0f);
}

void fn_8c03a2f6(s32 param_r4, f32 param_fr8)
{
    u32 r11 = (u32)param_r4;
    u32 r4 = rd32(r11 + 0x10c);
    u32 r13 = rd32(r4 + 0x20c);
    u32 sp_local = 0x8cffe000u - 24u;
    u32 r2;
    u32 r5;
    u32 r6;
    u32 r10;
    u32 r12;
    u32 k;
    TcArgs args = {0};
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    /* BROKEN CONTROL: the entry fr8 ignored on the k != 10 path (0.0 instead of param_fr8). */
    f32 fr8 = 0.0f;

    (void)param_fr8;

    if (r13 == 0) {
        return;
    }
    r2 = rd32(r13 + 0x48);
    if ((r2 & 0x40000u) == 0) {
        return;
    }
    wr32(sp_local, rd32(r4 + 0x210));
    r10 = rd32(r11 + 0x108);
    r12 = r10;
    fr6 = rdf32(r12 + 0x20);
    fr5 = rdf32(r12 + 0x14);
    fr4 = rdf32(r12 + 0x8);

    args.r[0] = r10 + 0xa8u;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    fr0 = tc_callf(0x8c061394u, &args);

    fr3 = fabs_bits(fr0);
    r5 = rd32(r13 + 0x94);
    fr2 = rdf32(0x8c03a3bcu);
    r4 = rd32(sp_local);
    r4 = rd32(r4 + 0x18);
    r6 = 0x8c0a76ccu;
    fr6 = fr0;

    if (fgt(fr3, fr2)) {
        fr0 = rdf32(r6);
        fr3 = f_mul(fr6, fr0);
        fr0 = rdf32(r5);
        fr5 = rdf32(r4);
        fr5 = f_fmac(fr0, fr3, fr5);
        fr5 = wrap_unit(fr5);
        wrf32(r4, fr5);

        fr0 = rdf32(r6);
        fr5 = rdf32(r4 + 4);
        fr6 = f_mul(fr6, fr0);
        fr0 = rdf32(r5 + 4);
        fr5 = f_fmac(fr0, fr6, fr5);
        fr5 = wrap_unit(fr5);
        wrf32(r4 + 4, fr5);
    } else {
        k = rd32(rd32(r11 + 0x100));
        if (k == 10u) {
            r5 = rd32(r11 + 0x108);
            fr3 = rdf32(r5 + 0x140);
            fr1 = rdf32(0x8c03a49cu);
            if (fgt(fr1, fabs_bits(fr3))) {
                return;
            }
            fr3 = rdf32(r5 + 0x140);
            fr2 = rdf32(r6);
            fr2 = f_mul(fr2, fr3);
            fr3 = rdf32(r5 + 0x124);
            fr8 = fr2;
            fr8 = f_div(fr8, fabs_bits(fr3));
        }

        fr6 = rdf32(r4);
        fr3 = rdf32(0x8c03a4a0u);
        fr5 = rdf32(r4 + 4);
        fr8 = f_mul(fr8, fr3);
        fr6 = f_add(fr6, fr8);
        fr5 = f_sub(fr5, fr8);
        fr6 = wrap_unit(fr6);
        wrf32(r4, fr6);
        fr5 = wrap_unit(fr5);
        wrf32(r4 + 4, fr5);
    }
}
