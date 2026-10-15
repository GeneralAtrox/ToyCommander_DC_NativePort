#include "tc_rt.h"

void fn_8c077a96(u32 param_1, u32 param_r4, u32 param_r5)
{
    TcArgs args = {
        { param_r4, param_r5, param_1, 0u },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { param_1, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
        { 0u, 0u, 0u, 0u }
    };
    u32 ret;
    u32 r3;

    /* sts.l PR,@-r15 ; add #-4,r15 ; bsr 0x8c077098 ; mov.l r6,@r15 (delay slot) */
    wr32(0x8cffdff8u, param_1);
    ret = tc_call(0x8c077098u, &args);

    /* mov r0,r4 ; tst r4,r4 ; bt skip */
    if (ret != 0u) {
        /* mov.l @r15,r3 ; mov #0x4c,r0 ; mov.l r3,@(r0,r4) */
        r3 = rd32(0x8cffdff8u);
        wr32(ret + 0x4cu, r3);
    }
    /* add #4,r15 ; lds.l @r15+,PR ; rts ; nop */
}
