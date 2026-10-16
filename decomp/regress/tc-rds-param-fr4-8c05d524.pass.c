#include "game.h"

/* param_1 is a 32-bit int Ghidra keeps in fr4 (the thunk passes fr4's bits), param_2 is in r4. */
u32 fn_8c05d524(u32 param_1, u32 param_2)
{
    u32 *v = (u32 *)(uintptr_t)param_2;
    v[0] = param_1;
    v[2] = param_1;
    v[1] = param_1;
    return param_2;
}
