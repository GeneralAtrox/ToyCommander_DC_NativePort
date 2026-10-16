/* BROKEN CONTROL: the middle word gets the pointer instead of the value. */
#include "game.h"

u32 fn_8c05d524(u32 param_1, u32 param_2)
{
    u32 *v = (u32 *)(uintptr_t)param_2;
    v[0] = param_1;
    v[2] = param_1;
    v[1] = param_2;
    return param_2;
}
