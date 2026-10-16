#include "game.h"

/* fn_8c06eba6(s32 param_1, u32 param_r4): param_r4 names r4, so param_1 is in r5 (readable.name_storage; the
 * callee has no harness of its own to say). */
u32 fn_8c05cc40(u32 param_1)
{
    return fn_8c06eba6((s32)param_1, (u32)(uintptr_t)&g_list);
}
