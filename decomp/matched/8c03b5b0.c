#include "tc_rt.h"

static u32 call_r4(u32 target, u32 r4)
{
    TcArgs a = {0};
    a.r[0] = r4;
    return tc_call(target, &a);
}

static u32 call_r4_r5_r6(u32 target, u32 r4, u32 r5, u32 r6)
{
    TcArgs a = {0};
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    return tc_call(target, &a);
}

static f32 call_fr4_fr5(u32 target, f32 fr4, f32 fr5)
{
    TcArgs a = {0};
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    return tc_callf(target, &a);
}

static f32 call_r4_fr4_fr5_fr6(u32 target, u32 r4, f32 fr4, f32 fr5, f32 fr6)
{
    TcArgs a = {0};
    a.r[0] = r4;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    return tc_callf(target, &a);
}

/* fabs: clear the sign bit. */
static f32 fabs_f(f32 x)
{
    union { f32 f; u32 u; } v;
    v.f = x;
    v.u &= 0x7fffffffu;
    return v.f;
}

/* fsqrt, correctly rounded (round to nearest even), integer-only root.
 * Negative input gives the SH-4 default NaN. */
static f32 sqrt_rn(f32 x)
{
    union { f32 f; u32 u; } v;
    u32 e;
    u32 m;
    s32 ee;
    s32 t;
    s32 half;
    int s;
    uint64_t n;
    uint64_t res;
    uint64_t bit;
    u32 mant;
    u32 guard;
    u32 sticky;

    v.f = x;
    e = (v.u >> 23) & 0xffu;
    m = v.u & 0x7fffffu;
    if (e == 0xffu) {
        if (m == 0u && (v.u >> 31) != 0u) {
            v.u = 0x7fbfffffu;
            return v.f;
        }
        return x;
    }
    if (e == 0u && m == 0u) {
        return x;
    }
    if ((v.u >> 31) != 0u) {
        v.u = 0x7fbfffffu;
        return v.f;
    }
    if (e == 0u) {
        ee = -126;
        while ((m & 0x800000u) == 0u) {
            m <<= 1;
            ee -= 1;
        }
    } else {
        ee = (s32)e - 127;
        m |= 0x800000u;
    }
    /* x = m * 2^t, m in [2^23, 2^24) */
    t = ee - 23;
    if ((t & 1) != 0) {
        m <<= 1;
        t -= 1;
    }
    half = t / 2;

    /* sqrt(x) = sqrt(m * 2^28) * 2^(half - 14); res = floor(sqrt(n)), n keeps the remainder */
    n = (uint64_t)m << 28;
    res = 0u;
    bit = (uint64_t)1 << 62;
    while (bit > n) {
        bit >>= 2;
    }
    while (bit != 0u) {
        if (n >= res + bit) {
            n -= res + bit;
            res = (res >> 1) + bit;
        } else {
            res >>= 1;
        }
        bit >>= 2;
    }

    s = (res >= ((uint64_t)1 << 26)) ? 3 : 2;
    mant = (u32)(res >> s);
    guard = (u32)((res >> (s - 1)) & 1u);
    sticky = (((res & (((uint64_t)1 << (s - 1)) - 1u)) != 0u) || (n != 0u)) ? 1u : 0u;
    if (guard != 0u && (sticky != 0u || (mant & 1u) != 0u)) {
        mant += 1u;
    }
    if (mant == 0x1000000u) {
        mant = 0x800000u;
        s += 1;
    }
    v.u = ((u32)(136 + s + half) << 23) | (mant & 0x7fffffu);
    return v.f;
}

void fn_8c03b5b0(s32 param_r4, f32 param_fr4)
{
    u32 sp;
    u32 r0;
    u32 r2;
    u32 r3;
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r9;
    u32 r10;
    u32 r11;
    u32 r12;
    u32 r13;
    u32 r1;
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    s32 fpul;
    int t_gt;
    int t_ge;
    int t_pos;

    /* Prologue: save r13..r8 and PR, then reserve 0x20 bytes.
     * The entry values of r8..r13 and PR are not inputs of this function; 0 is written. */
    sp = 0x8cffe000u;
    wr32(sp - 0x04u, 0u);
    wr32(sp - 0x08u, 0u);
    wr32(sp - 0x0cu, 0u);
    wr32(sp - 0x10u, 0u);
    wr32(sp - 0x14u, 0u);
    wr32(sp - 0x18u, 0u);
    wr32(sp - 0x1cu, 0u);
    sp -= 0x3cu;

    r10 = (u32)param_r4;
    wrf32(sp + 0x00u, param_fr4);
    r9 = rd32(r10 + 0x10cu);
    r3 = rd32(r10 + 0x108u);
    wr32(sp + 0x10u, r3);
    r13 = rd32(r9 + 0x20cu);
    if (r13 == 0u) {
        goto lab_epilogue;
    }
    r2 = rd32(r13 + 0x38u);
    if (r2 == 0u) {
        goto lab_epilogue;
    }
    r3 = rd32(r9 + 0x210u);
    wr32(sp + 0x04u, r3);
    r0 = call_r4(0x8c0104feu, r10);
    wr32(sp + 0x0cu, r0);
    r11 = rd32(sp + 0x04u);
    r3 = rd32(r13 + 0x38u);
    r11 = rd32(r11 + 0x34u);
    r12 = rd32(r13 + 0x3cu);
    wr32(sp + 0x08u, r3);
    goto lab_loop_test;

lab_loop_body:
    /* LAB_8c03b614 */
    r3 = rd32(r12);
    r2 = rd32(sp + 0x0cu);
    r2 = r3 * 24u + r2 + 0x24u;
    wr32(sp - 0x04u, r2);
    r0 = call_r4(0x8c014aecu, r11);
    r1 = rd32(sp - 0x04u);
    wr16(r1, (u16)r0);
    r3 = rd32(r12 + 0x08u);
    wr32(sp + 0x18u, r3);
    r0 = rd32(r10 + 0x64u);
    if ((r0 & 1u) == 0u) {
        goto lab_8c03b772;
    }
    r0 = rd32(rd32(r10 + 0x100u));
    if (r0 != 10u) {
        goto lab_8c03b772;
    }
    r13 = rd32(r9 + 0x140u);
    if (r13 == 0u) {
        goto lab_8c03b772;
    }

    /* LAB_8c03b660 */
    r2 = rd32(r10 + 0x10cu);
    wr32(sp + 0x14u, r2);
    r3 = rd32(r10 + 0x108u);
    wr32(sp + 0x04u, r3);
    fr6 = rdf32(r3 + 0x20u);
    fr5 = rdf32(r3 + 0x14u);
    fr4 = rdf32(r3 + 0x08u);
    fr0 = call_r4_fr4_fr5_fr6(0x8c061394u, rd32(sp + 0x10u) + 0xa8u, fr4, fr5, fr6);
    fr3 = 0.0f;
    fr4 = fr0;
    if (fr3 > fr4) {
        goto lab_8c03b772;
    }
    r2 = rd32(0x8c0a5ac4u);
    if (r2 == 0u) {
        fr5 = rdf32(0x8c03b6f4u);
    } else {
        fr5 = rdf32(0x8c03b6f0u);
    }

    /* LAB_8c03b69e */
    r3 = rd32(sp + 0x14u);
    fr3 = rdf32(r3 + 0x2d0u);
    fr4 = fr4 / fr3;
    if (!(fr4 > fr5)) {
        goto lab_8c03b772;
    }

    /* LAB_8c03b6aa */
    (void)call_r4(0x8c060f04u, r13 + 0x0cu);
    (void)call_r4(0x8c0610f6u, r13 + 0x184u);
    r0 = rd32(r9 + 0x240u);
    if (r0 != 1u) {
        goto lab_8c03b704;
    }

    /* LAB_8c03b6c2 */
    r2 = rd32(r9 + 0x270u);
    fr3 = rdf32(0x8c0a72c4u + (r2 << 2));
    fr3 = sqrt_rn(fr3);
    goto lab_8c03b706;

lab_8c03b704:
    fr3 = 0.0f;

lab_8c03b706:
    wrf32(sp + 0x1cu, fr3);
    r3 = rd32(r13 + 0x68u);
    fr2 = rdf32(r13 + 0x78u);
    fr5 = 1.0f;
    fr3 = (f32)(s32)r3;
    fr2 = fr2 - fr3;
    fr3 = rdf32(sp + 0x1cu);
    r3 = rd32(r13 + 0x70u);
    fr2 = fr2 + fr3;
    fr3 = (f32)(s32)r3;
    fr4 = rdf32(0x8c0fd618u);
    fr2 = fr2 / fr3;
    fr4 = fr4 - fr2;
    fr0 = call_fr4_fr5(0x8c067fe0u, fr4, fr5);
    fr1 = 1.0f;
    fr3 = rdf32(0x8c03b814u);
    r4 = rd32(r11 + 0x0cu);
    fr0 = fr0 * fr3;
    fpul = sh4_ftrc(fr0);
    fr2 = (f32)fpul;
    t_gt = (s32)r4 > 0x8000;
    fr2 = fr2 * fr1;
    fr2 = -fr2;
    fpul = sh4_ftrc(fr2);
    r6 = (u32)fpul;
    if (t_gt) {
        r4 -= 0x10000u;
    }

    /* LAB_8c03b758 */
    t_ge = (s32)r4 >= (s32)r6;
    r3 = 0u - r6;
    wr32(sp + 0x18u, r3);
    if (t_ge) {
        goto lab_8c03b772;
    }

    /* LAB_8c03b760 */
    fr2 = rdf32(sp + 0x00u);
    fr3 = 0.0f;
    if (fr2 > fr3) {
        goto lab_8c03b772;
    }
    r5 = rd32(r12 + 0x0cu);
    (void)call_r4_r5_r6(0x8c014a74u, r11, r5, r6);
    goto lab_8c03b7a2;

lab_8c03b772:
    fr2 = rdf32(sp + 0x00u);
    fr3 = 0.0f;
    if (!(fr2 == fr3)) {
        goto lab_8c03b780;
    }
    /* LAB_8c03b77a */
    r6 = 0u;
    r5 = 0u;
    (void)call_r4_r5_r6(0x8c014a74u, r11, r5, r6);
    goto lab_8c03b7a2;

lab_8c03b780:
    r3 = rd32(r12 + 0x0cu);
    fr1 = rdf32(sp + 0x00u);
    fr1 = fabs_f(fr1);
    fr2 = (f32)(s32)r3;
    fr2 = fr2 * fr1;
    fr1 = rdf32(sp + 0x00u);
    t_pos = fr1 > fr3;
    fpul = sh4_ftrc(fr2);
    r5 = (u32)fpul;
    if (t_pos) {
        r6 = rd32(r12 + 0x04u);
    } else {
        r6 = rd32(sp + 0x18u);
    }
    r6 = 0u - r6;
    (void)call_r4_r5_r6(0x8c014a74u, r11, r5, r6);

lab_8c03b7a2:
    r3 = rd32(sp + 0x08u);
    r11 += 0x14u;
    r12 += 0x10u;
    r3 = r3 - 1u;
    wr32(sp + 0x08u, r3);

lab_loop_test:
    r3 = rd32(sp + 0x08u);
    if ((s32)r3 > 0) {
        goto lab_loop_body;
    }

lab_epilogue:
    return;
}
