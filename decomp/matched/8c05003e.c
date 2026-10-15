#include "tc_rt.h"

u32 fn_8c05003e(u32 param_1)
{
    /* r15 after sts.l PR,@-r15 (slot 0x8cffdffc, PR is not visible to C) and
       add r0,r15 with r0 = -0x500: 0x8cffe000 - 4 - 0x500 */
    u32 sp = 0x8cffdafcu;
    TcArgs a_067e = {0};
    TcArgs a_c9d6 = {0};
    TcArgs a_ca6e = {0};
    TcArgs a_f7b0 = {0};
    TcArgs a_ca3c = {0};
    TcArgs a_6829 = {0};
    TcArgs a_6829b = {0};
    TcArgs a_f8ee = {0};
    u32 r0_ca6e;
    u32 r0_f7b0;
    u32 r0_ca3c;

    if (param_1 == 0u || rd8(param_1) == 0u) {
        return 0u;
    }

    /* 0x8c067e88: r0 = r15+0x400, r1 = param_1, r4 = param_1 */
    a_067e.r[0] = param_1;
    a_067e.rlo[0] = sp + 0x400u;
    a_067e.rlo[1] = param_1;
    (void)tc_call(0x8c067e88u, &a_067e);

    /* 0x8c04c9d6(r15+0x400, ".A5D") */
    a_c9d6.r[0] = sp + 0x400u;
    a_c9d6.r[1] = 0x8c0a06f0u;
    (void)tc_call(0x8c04c9d6u, &a_c9d6);

    /* 0x8c04ca6e(r15+0x400) */
    a_ca6e.r[0] = sp + 0x400u;
    r0_ca6e = tc_call(0x8c04ca6eu, &a_ca6e);

    /* 0x8c04f7b0(".A5D", r0 from 0x8c04ca6e) */
    a_f7b0.r[0] = 0x8c0a06f0u;
    a_f7b0.r[1] = r0_ca6e;
    r0_f7b0 = tc_call(0x8c04f7b0u, &a_f7b0);

    if (r0_f7b0 != 0u) {
        /* error path: pushes 336 at sp-4 and "Anim.c" at sp-8 */
        wr32(sp - 4u, 336u);
        wr32(sp - 8u, 0x8c0a0554u);
        /* 0x8c04ca3c(r4 = 0x408 + (sp-8)) */
        a_ca3c.r[0] = sp + 0x400u;
        r0_ca3c = tc_call(0x8c04ca3cu, &a_ca3c);
        wr32(sp - 12u, r0_ca3c);
        wr32(sp - 16u, 0x8c0a06f8u);
        /* 0x8c06829c(r4 = sp-16+0x10, s0 = @(0,r15) = 0x8c0a06f8) */
        a_6829.r[0] = sp;
        a_6829.s[0] = 0x8c0a06f8u;
        (void)tc_call(0x8c06829cu, &a_6829);
        wr32(0x8c0dfb50u, 9u);
        wr32(sp - 20u, sp);
        wr32(sp - 24u, 0x8c0a0604u);
        /* 0x8c06829c(r4 = 0x8c0dfb54, s0 = @(0,r15) = 0x8c0a0604) */
        a_6829b.r[0] = 0x8c0dfb54u;
        a_6829b.s[0] = 0x8c0a0604u;
        (void)tc_call(0x8c06829cu, &a_6829b);
        return 0u;
    }

    /* bsr 0x8c04f8ee(r15+0x400); r8 is runtime state for this callee */
    sh4_set_r(8, sh4_r(8));
    a_f8ee.r[0] = sp + 0x400u;
    return tc_call(0x8c04f8eeu, &a_f8ee);
}
