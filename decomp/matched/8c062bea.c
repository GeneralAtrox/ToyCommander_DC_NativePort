#include "tc_rt.h"

u32 fn_8c062bea(u32 param_1, u32 param_2)
{
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};
    f32 fr7;
    f32 fr9;
    f32 fr6;
    f32 fr8;
    f32 fr4;
    f32 fr5;
    u32 r2;

    /* Loads in the original order. The stack spills (mov.l r2,@r15 and the
       register pushes) are not modelled: the stack is not read back here. */
    fr7 = rdf32(param_2);
    fr9 = rdf32(param_1);
    fr6 = rdf32(param_2 + 4);
    fr8 = rdf32(param_1 + 4);
    fr4 = rdf32(param_2 + 8);
    fr5 = rdf32(param_1 + 8);

    /* fcmp/eq chain: the first three words of each vector must be equal. */
    if (fr9 == fr7 && fr8 == fr6 && fr5 == fr4) {
        r2 = 1;
    } else {
        r2 = 0;
    }

    if (r2 == 0) {
        return 0;
    }

    args.r[0] = param_1 + 0xc;
    args.r[1] = param_2 + 0xc;
    if (tc_call(0x8c0622d4, &args) == 0) {
        return 0;
    }

    args.r[0] = param_1 + 0x18;
    args.r[1] = param_2 + 0x18;
    if (tc_call(0x8c0622d4, &args) == 0) {
        return 0;
    }

    return 1;
}
