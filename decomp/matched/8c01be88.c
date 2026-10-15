#include "tc_rt.h"

s32 fn_8c01be88(u32 param_1)
{
    u32 r2;
    u32 r3;
    s32 r0;

    r2 = rd32(param_1);
    r2 = (r2 + 1u) & 0xfffffffeu;
    r3 = r2 + 2u;
    /* mov.l r2,@r15 (stack spill, never read back) is not reproduced. */
    wr32(param_1, r2);
    r0 = (s32)(s16)rd16(r2);
    wr32(param_1, r3);
    return r0;
}
