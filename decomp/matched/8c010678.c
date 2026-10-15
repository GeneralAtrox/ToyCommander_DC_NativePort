#include "tc_rt.h"

void fn_8c010678(s32 param_1, s32 param_2)
{
    /* Stack spills of r4/r5 (param_1/param_2) are kept as locals: r15 is not an input. */
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};
    u32 uVar1;
    u32 uVar2;
    u32 uVar3;

    if (param_2 > 0) {
        args.r[0] = (u32)param_2;
        args.r[1] = (u32)param_2;
        uVar1 = tc_call(0x8c040fae, &args);
    }
    else {
        uVar1 = 0;
    }
    uVar2 = rd32((u32)param_1 + 0x108);
    uVar3 = rd32(0x8c0a76c4);
    args.r[0] = uVar2;
    args.r[1] = uVar1;
    args.r[2] = uVar3;
    args.r[3] = uVar2;
    (void)tc_call(0x8c05083e, &args);
    return;
}
