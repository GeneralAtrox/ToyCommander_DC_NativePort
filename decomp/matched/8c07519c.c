#include "tc_rt.h"

/* FPSCR.DN=1: a denormal operand or result is a signed zero. */
static f32 dn_u2f(u32 b)
{
    union {
        u32 u;
        f32 f;
    } v;
    v.u = b;
    return v.f;
}

static u32 dn_f2u(f32 x)
{
    union {
        u32 u;
        f32 f;
    } v;
    v.f = x;
    return v.u;
}

static f32 dn(f32 x)
{
    u32 b = dn_f2u(x);
    if ((b & 0x7f800000u) == 0u) {
        b &= 0x80000000u;
    }
    return dn_u2f(b);
}

static f32 fadd_dn(f32 a, f32 b)
{
    return dn(dn(a) + dn(b));
}

static f32 fmul_dn(f32 a, f32 b)
{
    return dn(dn(a) * dn(b));
}

void fn_8c07519c(u32 param_2, u32 param_r5, u32 param_r6)
{
    TcArgs a = {0};
    u32 sp = 0x8cffdfdcu; /* r15 (0x8cffe000) - 0x24: saved PR, r13 and the 0x1c frame */
    u32 r13 = param_2;
    u32 s0;
    u32 r7;
    u32 p;
    u32 q;
    f32 f4;
    f32 f5;
    f32 f6;
    f32 f7;
    f32 f8;
    f32 f9;

    /* mov.l r4,@r15 ; jsr @r3 with r4 = sp+4 (delay slot) */
    wr32(sp, param_2);
    a.r[0] = sp + 4u;
    a.r[1] = param_r5;
    a.r[2] = param_r6;
    (void)tc_call(0x8c053fd8u, &a);

    s0 = rd32(sp);
    f6 = rdf32(sp + 4u);
    f9 = rdf32(0x8c0fc3c8u);
    r7 = s0 + 12u;
    f7 = rdf32(sp + 8u);
    f8 = rdf32(0x8c0fc3ccu);
    f4 = rdf32(sp + 12u);
    f5 = rdf32(0x8c0fc3d0u);
    f9 = fadd_dn(f9, f6);
    f5 = fadd_dn(f5, f4);
    f8 = fadd_dn(f8, f7);
    f4 = 0.0f; /* fldi0 */
    wrf32(r7 + 8u, f5);
    f5 = f4;   /* fmov fr4,fr5 */
    wrf32(r7 + 4u, f8);
    wrf32(r7, f9);
    wrf32(r13, f5);
    wrf32(r13 + 8u, f5);
    wrf32(r13 + 4u, f5);

    p = rd32(0x8c0fc398u);
    q = rd32(p);
    if ((q & 4u) == 0u) {
        /* bt 0x8c075212 */
        wrf32(r13, f4);
        wrf32(r13 + 8u, f4);
        wrf32(r13 + 4u, f4);
        return;
    }

    /* LAB_8c0751ec */
    f4 = rdf32(sp + 16u);
    f8 = rdf32(p + 28u);
    f5 = rdf32(sp + 20u);
    f7 = rdf32(p + 32u);
    f4 = fmul_dn(f4, f8);
    f6 = rdf32(sp + 24u);
    f9 = rdf32(p + 36u);
    f5 = fmul_dn(f5, f7);
    f6 = fmul_dn(f6, f9);
    wrf32(r13 + 8u, f6);  /* fmov.s fr6,@r4 with r4 = r13+8 */
    wrf32(r13 + 4u, f5);  /* fmov.s fr5,@-r4 */
    wrf32(r13, f4);       /* delay slot of bra */
}
