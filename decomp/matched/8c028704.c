#include "tc_rt.h"

s32 fn_8c028704(u32 param_r4)
{
    TcArgs args = { { 0 }, { 0 } };

    /* mov.l 0x8c0287e0,r3 ; jmp @r3 ; _nop : tail call to 0x8c0679e8 with r4 unchanged */
    args.r[0] = param_r4;
    return (s32)tc_call(0x8c0679e8u, &args);
}
