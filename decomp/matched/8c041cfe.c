#include "tc_rt.h"

u32 fn_8c041cfe(u32 param_2, s32 param_3, u32 param_r4)
{
    TcArgs call_cd8 = {0};
    TcArgs call_0ff2 = {0};
    TcArgs call_ba3a = {0};
    /* r15 after sts.l PR,@-r15 (-4) and add #-0xc,r15 (-12), from entry r15 0x8cffe000. */
    u32 sp = 0x8cffdff0u;
    u32 r4_val;
    u32 u1;
    u32 i;

    wr32(sp + 4, param_2);
    wr32(sp, (u32)param_3);
    if (rd32(0x8c0a7304) != 0) {
        return 0;
    }
    if (param_3 != 0) {
        call_cd8.r[0] = param_r4;
        if (tc_call(0x8c041cd8, &call_cd8) != 0) {
            r4_val = rd32(sp);
        } else {
            r4_val = 0;
        }
    } else {
        r4_val = 0;
    }
    wrf32(sp + 8, 0.0f);
    wr32(sp, r4_val);
    call_0ff2.r[0] = rd32(sp + 4);
    u1 = tc_call(0x8c040ff2, &call_0ff2);

    /* mov.l r2,@-r15 pushes the constant 1; the callee sees it as its stack argument s0. */
    wr32(sp - 4, 1);
    call_ba3a.r[0] = u1;
    call_ba3a.r[1] = rd32(sp);
    call_ba3a.r[2] = 0;
    call_ba3a.r[3] = 0;
    call_ba3a.fr[0] = rdf32(sp + 8);
    for (i = 0; i < 8; i++) {
        call_ba3a.s[i] = rd32(sp - 4 + 4 * i);
    }
    return tc_call(0x8c04ba3a, &call_ba3a);
}
