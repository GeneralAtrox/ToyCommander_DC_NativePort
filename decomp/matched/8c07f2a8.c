#include "tc_rt.h"

/* Bit pattern of a float (for the compare, so denormals count as zero with DN=1). */
static u32 f32_bits(f32 x)
{
    union {
        f32 f;
        u32 u;
    } v;
    v.f = x;
    return v.u;
}

/* fcmp/gt fr3,fr0 with fr3 = 0.0f: T = (x > 0.0f), DN=1 (denormal is zero), NaN is false. */
static u32 fgt0(f32 x)
{
    u32 b = f32_bits(x);
    u32 e = (b >> 23) & 0xffu;
    if (e == 0u) {
        return 0u;
    }
    if (e == 0xffu && (b & 0x7fffffu) != 0u) {
        return 0u;
    }
    if ((b & 0x80000000u) != 0u) {
        return 0u;
    }
    return 1u;
}

/* Build the call arguments: r4, r5, and the stack words at @(0..28,r15) at the call. */
static TcArgs mk_args(u32 r4, u32 r5, u32 sp)
{
    TcArgs a;
    u32 i;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = 0u;
    a.r[3] = 0u;
    for (i = 0u; i < 8u; i++) {
        a.fr[i] = 0.0f;
    }
    for (i = 0u; i < 8u; i++) {
        a.s[i] = rd32(sp + 4u * i);
    }
    for (i = 0u; i < 4u; i++) {
        a.rlo[i] = 0u;
    }
    return a;
}

u32 fn_8c07f2a8(u32 param_1, s32 param_2, u32 param_3)
{
    u32 sp0 = 0x8cffe000u;
    u32 sp;
    u32 r8;
    u32 r12;
    u32 r13;
    u32 p2;
    TcArgs a;
    f32 f;

    /* Prologue: mov.l r13,@-r15 ... r8,@-r15 ; sts.l PR,@-r15 ; add #-8,r15 */
    wr32(sp0 - 4u, sh4_r(13));
    wr32(sp0 - 8u, sh4_r(12));
    wr32(sp0 - 12u, sh4_r(11));
    wr32(sp0 - 16u, sh4_r(10));
    wr32(sp0 - 20u, sh4_r(9));
    wr32(sp0 - 24u, sh4_r(8));
    wr32(sp0 - 28u, 0u); /* PR at entry: not observable here, stored as 0 */
    sp = sp0 - 36u;

    r8 = param_1;
    p2 = (u32)param_2;
    r12 = param_3;
    r13 = p2;

    /* Block 1 */
    wr32(sp + 0u, p2 + 12u);
    a = mk_args(p2 + 12u, 0u, sp);
    tc_call(0x8c063588u, &a);
    a = mk_args(r13, 0u, sp);
    tc_call(0x8c063606u, &a);
    a = mk_args(r12, 0u, sp);
    tc_callf(0x8c061238u, &a);
    a = mk_args(r8, r13, sp);
    f = tc_callf(0x8c061280u, &a);
    if (fgt0(f) != 0u) {
        return 0u;
    }

    /* Block 2 */
    wr32(sp + 4u, p2 + 0x18u);
    a = mk_args(p2 + 0x18u, 0u, sp);
    tc_call(0x8c063588u, &a);
    a = mk_args(rd32(sp + 0u), 0u, sp);
    tc_call(0x8c063606u, &a);
    a = mk_args(r12, 0u, sp);
    tc_callf(0x8c061238u, &a);
    a = mk_args(r8, rd32(sp + 0u), sp);
    f = tc_callf(0x8c061280u, &a);
    if (fgt0(f) != 0u) {
        return 0u;
    }

    /* Block 3 */
    wr32(sp + 0u, p2 + 0x24u);
    a = mk_args(p2 + 0x24u, 0u, sp);
    tc_call(0x8c063588u, &a);
    a = mk_args(rd32(sp + 4u), 0u, sp);
    tc_call(0x8c063606u, &a);
    a = mk_args(r12, 0u, sp);
    tc_callf(0x8c061238u, &a);
    a = mk_args(r8, rd32(sp + 4u), sp);
    f = tc_callf(0x8c061280u, &a);
    if (fgt0(f) != 0u) {
        return 0u;
    }

    /* Block 4 */
    a = mk_args(r13, 0u, sp);
    tc_call(0x8c063588u, &a);
    a = mk_args(rd32(sp + 0u), 0u, sp);
    tc_call(0x8c063606u, &a);
    a = mk_args(r12, 0u, sp);
    tc_callf(0x8c061238u, &a);
    a = mk_args(r8, rd32(sp + 0u), sp);
    f = tc_callf(0x8c061280u, &a);
    if (fgt0(f) != 0u) {
        return 0u;
    }
    return 1u;
}
