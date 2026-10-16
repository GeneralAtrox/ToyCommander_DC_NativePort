/* BROKEN CONTROL: the two arguments are swapped (param_1 in r4, the list in r5). */
#include "game.h"

u32 fn_8c05cc40(u32 param_1)
{
    return fn_8c06eba6((s32)(uintptr_t)&g_list, param_1);
}
