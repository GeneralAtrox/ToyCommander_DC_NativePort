#include "tc_rt.h"

void fn_8c05bf46(u32 param_1, u32 param_2, u32 param_r6)
{
    /* r15 after sts.l PR,@-r15 and add #-0x5c,r15 (entry r15 is 0x8cffe000). */
    u32 sp = 0x8cffdfa0u;
    TcArgs a = { 0 };

    wr32(sp, param_1);
    wr32(sp + 0x4u, param_2);

    a.r[0] = sp + 0x50u;
    a.r[1] = param_1;
    a.r[2] = param_r6;
    tc_call(0x8c062d5au, &a);

    a.r[0] = sp + 0x8u;
    a.r[1] = sp + 0x50u;
    tc_call(0x8c062310u, &a);

    a.r[0] = sp + 0x2cu;
    a.r[1] = sp + 0x8u;
    tc_call(0x8c062e1eu, &a);

    a.r[0] = sp + 0x8u;
    a.r[1] = rd32(sp);
    a.r[2] = sp + 0x2cu;
    tc_call(0x8c06161cu, &a);

    a.r[0] = sp + 0x2cu;
    a.r[1] = 0x8c0fd58cu;
    a.r[2] = sp + 0x8u;
    tc_call(0x8c06161cu, &a);

    a.r[0] = sp + 0x2cu;
    a.r[1] = rd32(sp + 0x4u);
    tc_call(0x8c05bee8u, &a);
}
