#include "tc_rt.h"

/* FAIL fixture: the batch-5 matched C, whose hand-written square root rounds to nearest. Toy Commander runs with
 * FPSCR.RM=1 (round toward zero; fpscr_model on for this fixture): where the root is not exact it is one ulp high. */

/* fsqrt has no helper in tc_rt.h: correctly rounded single-precision square root on the bit pattern.
 * A denormal input counts as a signed zero (FPSCR.DN=1). */
static f32 fsqrt_sw(f32 x)
{
    union {
        f32 f;
        u32 u;
    } v;
    u32 bits;
    u32 ef;
    u32 frac;
    u32 mm;
    u32 h;
    u32 i;
    u32 pair;
    u32 q;
    u32 r;
    u32 t;
    u32 sig;
    s32 e;
    s32 k;

    v.f = x;
    bits = v.u;
    ef = (bits >> 23) & 0xff;
    frac = bits & 0x7fffff;
    if (ef == 0xff) {
        if (frac != 0) {
            v.u = bits | 0x400000; /* quiet NaN propagates */
        } else if (bits & 0x80000000) {
            v.u = 0x7fbfffff; /* default NaN */
        }
        return v.f;
    }
    if (ef == 0) {
        v.u = bits & 0x80000000; /* zero or denormal: signed zero */
        return v.f;
    }
    if (bits & 0x80000000) {
        v.u = 0x7fbfffff; /* sqrt of a negative number: default NaN */
        return v.f;
    }

    /* x = mm * 2^e with mm a 24-bit integer. An odd e doubles mm so that the exponent becomes even. */
    mm = frac | 0x800000;
    e = (s32)ef - 150;
    if (e & 1) {
        mm <<= 1;
        h = 13;
        k = -11 + (e - 1) / 2;
    } else {
        h = 14;
        k = -12 + e / 2;
    }

    /* Bit-pair square root of N = mm * 2^(2h): q = floor(sqrt(N)) has 26 bits and r = N - q*q. */
    q = 0;
    r = 0;
    for (i = 26; i > 0; i--) {
        pair = 0;
        if (i - 1 >= h) {
            pair = (mm >> (2 * (i - 1 - h))) & 3;
        }
        r = (r << 2) | pair;
        t = (q << 2) | 1;
        q <<= 1;
        if (r >= t) {
            r -= t;
            q |= 1;
        }
    }

    /* Round to 24 bits, nearest even. Round bit is bit 1 of q, sticky is bit 0 of q or r != 0. */
    sig = q >> 2;
    if (((q >> 1) & 1) && ((q & 1) || r != 0 || (sig & 1))) {
        sig += 1;
    }
    if (sig == 0x1000000) {
        sig = 0x800000;
        k += 1;
    }
    v.u = ((u32)(k + 150) << 23) | (sig & 0x7fffff);
    return v.f;
}

void fn_8c01ac9a(u32 param_1, u32 param_2)
{
    /* r15 at entry is 0x8cffe000. sts.l PR,@-r15 then add #-0x20,r15 give the frame base. */
    u32 r15 = 0x8cffe000u - 0x24u;
    u32 fpul;
    u32 i;
    TcArgs args = {0};
    f32 fr0 = 0.0f;
    f32 fr1 = 0.0f;
    f32 fr2 = 0.0f;
    f32 fr3 = 0.0f;
    f32 fr4 = 0.0f;
    f32 fr5 = 0.0f;

    /* mov.l r4,@(0x14,r15); mov.l r5,@(0x10,r15) */
    wr32(r15 + 0x14, param_1);
    wr32(r15 + 0x10, param_2);
    /* fmov.s @r3,fr3 with r3 = param_1; fmov fr3,@(0x1c,r15) */
    fr3 = rdf32(param_1);
    wrf32(r15 + 0x1c, fr3);
    /* fmov.s @r3,fr3 with r3 = param_2; fmov fr3,@(0x18,r15) */
    fr3 = rdf32(param_2);
    wrf32(r15 + 0x18, fr3);
    /* r3 = r4 = r15 + 0x18; mov.l r3,@r15 */
    wr32(r15, r15 + 0x18);
    fr3 = 1.0f; /* fldi1 */
    fr5 = rdf32(r15 + 0x18); /* fmov.s @r4+,fr5 */
    fr5 = fr5 * fr5; /* fmul fr5,fr5 */
    fr4 = rdf32(r15 + 0x1c); /* fmov.s @r4,fr4 */
    fr0 = fr4; /* fmov fr4,fr0 */
    fr5 = fr0 * fr4 + fr5; /* fmac fr0,fr4,fr5 */
    fr4 = fr5; /* fmov fr5,fr4 */
    fr4 = fsqrt_sw(fr4); /* fsqrt fr4 */
    fr2 = fr4; /* fmov fr4,fr2 */
    wrf32(r15 + 4, fr4); /* bf/s delay slot: fmov fr4,@(r0,r15) with r0 = 4 */
    if (1.0f > fr2) {
        /* LAB_8c01acd4 */
        wr32(r15, r15 + 0x18); /* mov.l r2,@r15 */
        fr4 = rdf32(r15 + 0x18); /* fmov.s @r4+,fr4 */
        fr5 = rdf32(r15 + 0x1c); /* jsr delay slot: fmov.s @r4,fr5 */
        args.r[0] = r15 + 0x1c; /* r4 at the jsr */
        args.r[1] = param_2; /* r5 is not written before the jsr */
        args.fr[0] = fr4;
        args.fr[1] = fr5;
        for (i = 0; i < 8; i++) {
            args.s[i] = rd32(r15 + 4 * i);
        }
        fr0 = tc_callf(0x8c067fe0u, &args); /* jsr @r3 (r3 = 0x8c067fe0) */

        fr3 = rdf32(0x8c01adb8u); /* mova 0x8c01adb8,r0; fmov.s @r0,fr3 */
        fr0 = fr0 * fr3; /* fmul fr3,fr0 */
        fpul = (u32)sh4_ftrc(fr0); /* ftrc fr0,FPUL; sts FPUL,r3 */
        wr32(r15, fpul); /* mov.l r3,@r15 */
        fr5 = rdf32(r15 + 4); /* fmov.s @(r0,r15),fr5 with r0 = 4 */
        fr3 = fr5; /* fmov fr5,fr3 */
        fr3 = fr3 * fr5; /* fmul fr5,fr3 */
        fr0 = rdf32(0x8c01adbcu); /* mova 0x8c01adbc,r0; fmov.s @r0,fr0 */
        fr2 = fr5; /* fmov fr5,fr2 */
        /* lds r1,FPUL: r1 is the value just stored at @r15, so FPUL = fpul */
        fr3 = fr3 * fr5; /* fmul fr5,fr3 */
        fr2 = fr0 * fr3 + fr2; /* fmac fr0,fr3,fr2 */
        fr3 = rdf32(0x8c01adc0u); /* mova 0x8c01adc0,r0; fmov.s @r0,fr3 */
        sh4_fsca(fpul, &fr0, &fr1); /* fsca FPUL,dr0 */
        fr4 = fr2; /* fmov fr2,fr4 */
        fr4 = fr4 * fr3; /* fmul fr3,fr4 */
        wrf32(r15 + 8, fr0); /* fmov.s fr0,@r2 with r2 = r15 + 8 */
        wrf32(r15 + 0xc, fr1); /* fmov.s fr1,@r3 with r3 = r15 + 0xc */
        fr2 = rdf32(r15 + 0xc); /* fmov.s @(r0,r15),fr2 with r0 = 0xc */
        fr1 = fr4; /* fmov fr4,fr1 */
        fr1 = fr1 * fr2; /* fmul fr2,fr1 */
        wrf32(rd32(r15 + 0x14), fr1); /* mov.l @(0x14,r15),r3; fmov.s fr1,@r3 */
        fr2 = rdf32(r15 + 8); /* fmov.s @(r0,r15),fr2 with r0 = 8 */
        fr4 = fr4 * fr2; /* fmul fr2,fr4 */
        wrf32(rd32(r15 + 0x10), fr4); /* mov.l @(0x10,r15),r3; fmov.s fr4,@r3 */
    }
}
