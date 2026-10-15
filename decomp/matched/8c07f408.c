#include "tc_rt.h"

/* fcmp/gt operands with FPSCR.DN=1: a denormal counts as a zero. */
static u32 fcmp_gt0(f32 x)
{
    return (x > 0.0f && x >= 1.17549435e-38f) ? 1u : 0u;
}

static u32 fcmp_lt0(f32 x)
{
    return (x < 0.0f && x <= -1.17549435e-38f) ? 1u : 0u;
}

static TcArgs mk_args(u32 a0, u32 a1)
{
    TcArgs a;
    u32 i;
    a.r[0] = a0;
    a.r[1] = a1;
    a.r[2] = 0u;
    a.r[3] = 0u;
    for (i = 0u; i < 8u; i++) {
        a.fr[i] = 0.0f;
        a.s[i] = 0u;
    }
    for (i = 0u; i < 4u; i++) {
        a.rlo[i] = 0u;
    }
    return a;
}

u32 fn_8c07f408(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5, u32 param_6)
{
    TcArgs a;
    f32 x;

    /* locals: @(0,r15) = param_4, @(4,r15) = param_3 (r15 = 0x8cffdfdc after the prologue) */
    wr32(0x8cffdfdcu, param_4);
    wr32(0x8cffdfe0u, param_3);

    a = mk_args(param_6, 0u);
    (void)tc_call(0x8c063588u, &a);
    a = mk_args(param_1, param_2);
    x = tc_callf(0x8c061280u, &a);
    if (fcmp_lt0(x)) {
        return 0u;
    }

    a = mk_args(param_3, 0u);
    (void)tc_call(0x8c063588u, &a);
    a = mk_args(param_2, 0u);
    (void)tc_call(0x8c063606u, &a);
    a = mk_args(param_6, 0u);
    (void)tc_callf(0x8c061238u, &a);
    a = mk_args(param_1, param_2);
    x = tc_callf(0x8c061280u, &a);
    if (fcmp_gt0(x)) {
        return 0u;
    }

    a = mk_args(param_4, 0u);
    (void)tc_call(0x8c063588u, &a);
    a = mk_args(param_3, 0u);
    (void)tc_call(0x8c063606u, &a);
    a = mk_args(param_6, 0u);
    (void)tc_callf(0x8c061238u, &a);
    a = mk_args(param_1, param_3);
    x = tc_callf(0x8c061280u, &a);
    if (fcmp_gt0(x)) {
        return 0u;
    }

    a = mk_args(param_5, 0u);
    (void)tc_call(0x8c063588u, &a);
    a = mk_args(param_4, 0u);
    (void)tc_call(0x8c063606u, &a);
    a = mk_args(param_6, 0u);
    (void)tc_callf(0x8c061238u, &a);
    a = mk_args(param_1, param_4);
    x = tc_callf(0x8c061280u, &a);
    if (fcmp_gt0(x)) {
        return 0u;
    }

    a = mk_args(param_2, 0u);
    (void)tc_call(0x8c063588u, &a);
    a = mk_args(param_5, 0u);
    (void)tc_call(0x8c063606u, &a);
    a = mk_args(param_6, 0u);
    (void)tc_callf(0x8c061238u, &a);
    a = mk_args(param_1, param_5);
    x = tc_callf(0x8c061280u, &a);
    if (fcmp_gt0(x)) {
        return 0u;
    }
    return 1u;
}
