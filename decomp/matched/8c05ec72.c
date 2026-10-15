#include "tc_rt.h"

/* lds Rm,FPUL then fsts FPUL,FRn: the 32-bit pattern is read as a float. */
static f32 bits_to_f32(u32 bits)
{
    union {
        u32 u;
        f32 f;
    } v;

    v.u = bits;
    return v.f;
}

/* Integer argument registers r4..r7; float and stack argument slots are zero. */
static TcArgs int_args(u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs a = { { r4, r5, r6, r7 }, { 0.0f }, { 0u }, { 0u } };
    return a;
}

u32 fn_8c05ec72(u32 param_1, u32 param_2, u32 param_3)
{
    /* r15 at 8c05eca0: 0x8cffe000 - 28 (7 pushes) - 220 (frame). */
    u32 sp = 0x8cffdf08u;
    u32 r12;
    u32 r13;
    TcArgs a;
    u32 r0;
    f32 fr2;

    wr32(sp, param_1);
    r12 = rd32(param_3) + 4u;
    r13 = rd32(param_2) + 4u;

    /* 8c05eca0: fn_8c05d566(sp+16, *p2+4, p2+4) */
    a = int_args(sp + 16u, r13, param_2 + 4u, 0u);
    (void)tc_call(0x8c05d566u, &a);

    /* 8c05ecae: fn_8c05d566(sp+4, *p3+4, p3+4) */
    a = int_args(sp + 4u, r12, param_3 + 4u, 0u);
    (void)tc_call(0x8c05d566u, &a);

    /* 8c05ecc0: fn_8c07eadc(sp+16, sp+4, fr4 = [*p2+16], fr5 = [*p3+16]) */
    a = int_args(sp + 16u, sp + 4u, 0u, 0u);
    a.fr[0] = rdf32(r13 + 12u);
    a.fr[1] = rdf32(r12 + 12u);
    r0 = tc_call(0x8c07eadc, &a);
    if (r0 == 0u) {
        return 0u;
    }

    /* 8c05ecd6: fn_8c05d7b8(sp+0x7c, *p2+0x14, p2+4) */
    a = int_args(sp + 0x7cu, r13 + 0x10u, param_2 + 4u, 0u);
    (void)tc_call(0x8c05d7b8u, &a);

    /* 8c05ece8: fn_8c05d7b8(sp+0x1c, *p3+0x14, p3+4) */
    a = int_args(sp + 0x1cu, r12 + 0x10u, param_3 + 4u, 0u);
    (void)tc_call(0x8c05d7b8u, &a);

    /* 8c05ecf8: fn_8c07dcca(sp+0x7c, sp+0x1c, *p2+0x74, *p3+0x74) */
    a = int_args(sp + 0x7cu, sp + 0x1cu, r13 + 0x70u, r12 + 0x70u);
    r0 = tc_call(0x8c07dcca, &a);
    if (r0 == 0u) {
        return 0u;
    }

    /* 8c05ed28: push *p3+0x74, then fn_8c07de6c(p1, sp+0x7c, sp+0x1c, *p2+0x74) */
    wr32(sp - 4u, r12 + 0x70u);
    a = int_args(rd32(sp), sp + 0x7cu, sp + 0x1cu, r13 + 0x70u);
    a.s[0] = r12 + 0x70u;
    (void)tc_call(0x8c07de6cu, &a);

    /* 8c05ed36: fr2 = [p1+0x18]; T = fr2 > bits 0xb8d1b717 */
    r0 = rd32(sp);
    fr2 = rdf32(r0 + 0x18u);
    if (fr2 > bits_to_f32(0xb8d1b717u)) {
        return 0u;
    }
    return 1u;
}
