#include "tc_rt.h"

u32 fn_8c07e448(u32 param_1, u32 param_2)
{
    u32 src0 = rd32(param_2);
    u32 src1 = rd32(param_2 + 4);
    u32 src2 = rd32(param_2 + 8);

    /* fneg: flip the sign bit only */
    wr32(param_1 + 8, src2 ^ 0x80000000u);
    wr32(param_1 + 4, src1 ^ 0x80000000u);
    wr32(param_1, src0 ^ 0x80000000u);

    return param_1;
}
