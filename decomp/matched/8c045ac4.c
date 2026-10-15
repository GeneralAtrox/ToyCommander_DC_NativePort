#include "tc_rt.h"

/* fsqrt without a math header: correctly rounded single-precision square root (round to nearest,
 * ties to even) done on the bit pattern with integer arithmetic. Negative non-zero input gives the
 * SH-4 default NaN 0x7FBFFFFF; NaN input is returned unchanged. */
typedef union {
    f32 f;
    u32 u;
} FloatBits;

static f32 fsqrt_f32(f32 x)
{
    FloatBits in;
    FloatBits out;
    u32 exp = 0u;
    u32 frac = 0u;
    u32 m = 0u;
    s32 e = 0;
    s32 h = 0;
    uint64_t n = 0;
    uint64_t root = 0;
    uint64_t rem = 0;
    uint64_t bit = 0;
    u32 shift = 0u;
    u32 q = 0u;
    u32 rbits = 0u;
    u32 half = 0u;

    in.f = x;
    exp = (in.u >> 23) & 0xffu;
    frac = in.u & 0x7fffffu;
    if (exp == 0xffu && frac != 0u) {
        return x;
    }
    if ((in.u & 0x80000000u) != 0u && (in.u & 0x7fffffffu) != 0u) {
        out.u = 0x7fbfffffu;
        return out.f;
    }
    if (exp == 0xffu || (in.u & 0x7fffffffu) == 0u) {
        return x;
    }

    if (exp == 0u) {
        m = frac;
        e = -149;
    } else {
        m = frac | 0x800000u;
        e = (s32)exp - 150;
    }
    while (m < 0x800000u) {
        m <<= 1;
        e -= 1;
    }
    if ((e & 1) != 0) {
        m <<= 1;
        e -= 1;
    }

    /* sqrt(m * 2^e) = sqrt(m << 32) * 2^((e - 32) / 2), with e - 32 even here */
    n = (uint64_t)m << 32;
    bit = (uint64_t)1 << 62;
    while (bit > n) {
        bit >>= 2;
    }
    rem = n;
    while (bit != 0u) {
        if (rem >= root + bit) {
            rem -= root + bit;
            root = (root >> 1) + bit;
        } else {
            root >>= 1;
        }
        bit >>= 2;
    }

    /* root has 28 or 29 bits; keep the top 24 and round using the dropped bits and the sticky remainder */
    shift = (root >= ((uint64_t)1 << 28)) ? 5u : 4u;
    q = (u32)(root >> shift);
    rbits = (u32)(root & (((uint64_t)1 << shift) - 1u));
    half = 1u << (shift - 1u);
    h = (e - 32) / 2;
    if (rbits > half || (rbits == half && (rem != 0u || (q & 1u) != 0u))) {
        q += 1u;
        if (q == (1u << 24)) {
            q >>= 1;
            h += 1;
        }
    }
    out.u = ((u32)(150 + (s32)shift + h) << 23) | (q & 0x7fffffu);
    return out.f;
}

static u32 call_r(u32 target, u32 a0, u32 a1, u32 a2)
{
    TcArgs args = {0};
    args.r[0] = a0;
    args.r[1] = a1;
    args.r[2] = a2;
    return tc_call(target, &args);
}

static f32 call_f(u32 target, u32 a0, u32 a1)
{
    TcArgs args = {0};
    args.r[0] = a0;
    args.r[1] = a1;
    return tc_callf(target, &args);
}

u32 fn_8c045ac4(s32 param_r4)
{
    /* r15 is 0x8cffe000 at entry; the seven pushes and sub #0x48 put the frame base at 0x8cffdf9c.
     * The saved-register slots are not written here: their values are the caller's registers. */
    u32 sp = 0x8cffdf9cu;
    u32 r13 = (u32)param_r4;
    u32 r8 = 0u;
    u32 r10 = 0u;
    u32 r11 = 0u;
    u32 r12 = 0u;
    u32 r1 = 0u;
    u32 r2 = 0u;
    u32 r3 = 0u;
    u32 r4 = 0u;
    u32 t = 0u;
    u32 q = 0u;
    f32 g1 = 0.0f;
    f32 g2 = 0.0f;
    f32 f3 = 0.0f;
    f32 f4 = 0.0f;

    if (rd32(r13 + 0x34u) == 0u) {
        return 0u;
    }
    r4 = rd32(0x8c0c78a0u);
    r2 = rd32(r4 + 0xccu);
    r8 = r13 + 0x100u;
    wr32(sp, r2);
    r1 = r2 + 0xacu;
    wr32(sp + 0x28u, r1);
    if (rd32(r8) == 0xffffffffu) {
        return 0u;
    }

    /* LAB_8c045b00 */
    r4 = rd32(r4 + 0xccu);
    wr32(r4, rd32(r4) + 1u);
    r2 = rd32(sp);
    r4 = r2;
    r3 = rd32(r2 + 0x40u);
    r4 = rd32(r2 + 0x3cu);
    r3 = r3 * r4;
    wr32(sp + 0x08u, r3);
    r2 = rd32(r8 + 0x08u);
    r1 = r3 * r2;
    wr32(sp + 0x10u, r1);
    r3 = rd32(r8 + 0x04u);
    r4 = r4 * r3;
    wr32(sp + 0x24u, r4);
    r3 = rd32(r8 + 0x08u);
    wr32(sp + 0x0cu, r3);
    goto L_d18;

    /* LAB_8c045b30 */
L_b30:
    r1 = rd32(sp + 0x24u);
    wr32(sp + 0x18u, r1);
    wr32(sp + 0x14u, rd32(r8 + 0x04u));
    goto L_cfe;

    /* LAB_8c045b3a */
L_b3a:
    wr32(sp + 0x04u, rd32(r8));
    goto L_ce2;

    /* LAB_8c045b40 */
L_b40:
    r3 = rd32(sp + 0x10u);
    r2 = rd32(sp + 0x18u);
    r11 = rd32(sp + 0x04u) + r3 + r2;
    r1 = r11;
    r11 = (r11 << 1) + r1;
    r11 = r11 << 2;
    r11 = rd32(rd32(sp + 0x28u) + r11);
    goto L_cd4;

    /* LAB_8c045b58 */
L_b58:
    t = rd32(r11 + 0x08u);
    if (t != 1u) {
        goto L_c20;
    }
    r12 = rd32(r11 + 0x04u);
    q = rd32(sp);
    r2 = rd32(q);
    r1 = rd32(r12 + 0x6cu);
    if (r1 == r2) {
        goto L_cd2;
    }
    /* LAB_8c045b70 */
    q = rd32(sp);
    wr32(r12 + 0x6cu, rd32(q));
    if (rd32(r13 + 0x1bcu) != r12) {
        goto L_b94;
    }
    /* LAB_8c045b80 */
    r2 = rd32(r13 + 0x224u) + 0x7d0u;
    if (rd32(0x8c0a76c4u) >= r2) {
        goto L_b94;
    }
    goto L_cd2;

    /* LAB_8c045b94 */
L_b94:
    r2 = rd32(r13 + 0x1b4u);
    if ((r2 & 0x20u) != 0u) {
        goto L_bae;
    }
    r1 = rd32(r12 + 0x100u);
    r2 = rd32(r1);
    if ((s32)r2 >= 7) {
        goto L_bae;
    }
    goto L_cd2;

    /* LAB_8c045bae */
L_bae:
    r4 = rd32(r12 + 0x64u);
    if ((r4 & 2u) != 0u) {
        goto L_cd2;
    }
    if ((r4 & 4u) == 0u) {
        goto L_cd2;
    }
    /* LAB_8c045bc8 */
    r10 = rd32(r12 + 0x108u);
    r4 = rd32(r12 + 0x10cu);
    if (rd32(r10 + 0x34u) == 0u) {
        goto L_cd2;
    }
    /* LAB_8c045bda */
    wr32(r4 + 0xb4u, r13);
    if (call_r(0x8c05ed5c, sp + 0x2cu, r13, r10) == 0u) {
        goto L_cd2;
    }
    /* LAB_8c045bee */
    call_r(0x8c016ff0, r13, r12, sp + 0x2cu);
    return 1u;

    /* LAB_8c045c20 */
L_c20:
    if (t != 5u) {
        goto L_cd2;
    }
    r12 = rd32(r11 + 0x04u);
    if (r12 == r13) {
        goto L_cd2;
    }
    /* LAB_8c045c2a */
    r3 = rd32(r12 + 0x1b4u);
    if ((r3 & 8u) != 0u) {
        goto L_cd2;
    }
    /* LAB_8c045c34 */
    r3 = rd32(r12 + 0x1b4u);
    if ((r3 & 0x100u) == 0u) {
        goto L_c9c;
    }
    /* LAB_8c045c40 */
    wr32(sp + 0x1cu, r12);
    g1 = fsqrt_f32(call_f(0x8c061378u, r13 + 0x24u, r12 + 0x24u));
    wrf32(sp + 0x20u, g1);
    g2 = call_f(0x8c039698u, rd32(r12 + 0x218u), rd32(r12 + 0x21cu));
    f4 = g2;
    f3 = rdf32(sp + 0x20u);
    if (f3 > f4) {
        goto L_cd2;
    }
    /* LAB_8c045c6a */
    r2 = rd32(sp + 0x1cu);
    wr32(sp + 0x2cu, rd32(r2 + 0x24u));
    wr32(sp + 0x30u, rd32(r2 + 0x28u));
    wr32(sp + 0x34u, rd32(r2 + 0x2cu));
    call_r(0x8c016e8e, r13, 0u, sp + 0x2cu);
    call_r(0x8c016e8e, r12, 0u, sp + 0x2cu);
    call_r(0x8c016dc0, r13, 0u, 0u);
    call_r(0x8c016dc0, r12, 0u, 0u);
    return 1u;

    /* LAB_8c045c9c */
L_c9c:
    if (rd32(r12 + 0x34u) == 0u) {
        goto L_cd2;
    }
    /* LAB_8c045ca2 */
    if (call_r(0x8c05ed5c, sp + 0x2cu, r13, r12) == 0u) {
        goto L_cd2;
    }
    /* LAB_8c045cb2 */
    call_r(0x8c016e8e, r13, 0u, sp + 0x2cu);
    call_r(0x8c016e8e, r12, 0u, sp + 0x2cu);
    call_r(0x8c016dc0, r13, 0u, 0u);
    call_r(0x8c016dc0, r12, 0u, 0u);
    return 1u;

    /* LAB_8c045cd2 */
L_cd2:
    r11 = rd32(r11);
    /* LAB_8c045cd4 */
L_cd4:
    if (r11 == 0u) {
        goto L_cdc;
    }
    goto L_b58;

    /* LAB_8c045cdc */
L_cdc:
    wr32(sp + 0x04u, rd32(sp + 0x04u) + 1u);
    /* LAB_8c045ce2 */
L_ce2:
    if ((s32)rd32(sp + 0x04u) >= (s32)rd32(r8 + 0x0cu)) {
        goto L_cee;
    }
    goto L_b40;

    /* LAB_8c045cee */
L_cee:
    wr32(sp + 0x14u, rd32(sp + 0x14u) + 1u);
    q = rd32(sp);
    wr32(sp + 0x18u, rd32(sp + 0x18u) + rd32(q + 0x3cu));
    /* LAB_8c045cfe */
L_cfe:
    if ((s32)rd32(sp + 0x14u) >= (s32)rd32(r8 + 0x10u)) {
        goto L_d0a;
    }
    goto L_b3a;

    /* LAB_8c045d0a */
L_d0a:
    wr32(sp + 0x0cu, rd32(sp + 0x0cu) + 1u);
    wr32(sp + 0x10u, rd32(sp + 0x10u) + rd32(sp + 0x08u));
    /* LAB_8c045d18 */
L_d18:
    if ((s32)rd32(sp + 0x0cu) >= (s32)rd32(r8 + 0x14u)) {
        return 0u;
    }
    goto L_b30;
}
