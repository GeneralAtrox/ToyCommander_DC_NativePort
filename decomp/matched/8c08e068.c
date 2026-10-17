#include "tc_rt.h"

u32 fn_8c08e068(u32 param_1, u32 param_2)
{
    TcArgs a = {0};
    u32 r0;

    /* frame locals: param_1 at r15+4 (E-12), param_2 at r15 (E-16) */
    wr32(0x8cffe000u - 12u, param_1);
    wr32(0x8cffe000u - 16u, param_2);

    /* first call: fn_8c04c18c(param_1, 0x54, 0), global 8c1146e8 = param_1 before the jsr */
    wr32(0x8c1146e8u, param_1);
    a.r[0] = param_1;
    a.r[1] = 0x54u;
    a.r[2] = 0u;
    r0 = tc_call(0x8c04c18cu, &a);

    /* global 8c1146e0 = r0 (always, delay slot of bt/s) */
    wr32(0x8c1146e0u, r0);
    if (r0 == 0u) {
        return 0xffffffffu;
    }

    /* second call: fn_8c04c18c(param_2, 0x20, 0), global 8c1146ec = param_2 before the jsr */
    wr32(0x8c1146ecu, param_2);
    a.r[0] = param_2;
    a.r[1] = 0x20u;
    a.r[2] = 0u;
    r0 = tc_call(0x8c04c18cu, &a);

    /* global 8c1146e4 = r0 (always, delay slot of bf/s) */
    wr32(0x8c1146e4u, r0);
    if (r0 != 0u) {
        return 0u;
    }

    /* third call: fn_8c04c1be(*8c1146e0) */
    a.r[0] = rd32(0x8c1146e0u);
    (void)tc_call(0x8c04c1beu, &a);
    wr32(0x8c1146e0u, 0u);
    return 0xffffffffu;
}
