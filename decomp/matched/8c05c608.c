#include "tc_rt.h"

void fn_8c05c608(u32 param_1)
{
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};

    /* jsr @r3 (8c073888) with r4 = *(u32 *)param_1, loaded in the delay slot */
    args.r[0] = rd32(param_1);
    tc_call(0x8c073888, &args);

    /* r4 = *(u32 *)(param_1 + 4), then jmp @r3 (8c0566da) as a tail call */
    args.r[0] = rd32(param_1 + 4);
    tc_call(0x8c0566da, &args);
    return;
}
