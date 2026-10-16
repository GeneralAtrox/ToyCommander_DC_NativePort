#include "tc_rt.h"

s32 fn_8c022562(u32 param_r4, u32 param_r5, u32 param_r6, u32 param_r7)
{
    TcArgs args = { { param_r4, param_r5, param_r6, param_r7 }, { 0.0f } };

    /* mov.l 0x8c02266c,r3 ; jmp @r3 ; nop: tail call to 0x8c067730 with r4-r7 unchanged */
    return (s32)tc_call(0x8c067730u, &args);
}
