/* BROKEN CONTROL: r14 changes before the call, so the callee sees another r14. */
#include "game.h"

u32 fn_8c0268a2(u32 param_r4, u32 param_r5)
{
    sh4_set_r(14, sh4_r(14) ^ 1u);
    return fn_8c0417f4(param_r4, param_r5);
}
