/* BROKEN CONTROL: the helper's two arguments are swapped (first in r0, second in r1). */
#include "game.h"

u32 fn_8c01c278(u32 param_1)
{
    u32 first = (u32)fn_8c01ca2c(param_1);
    u32 second = (u32)fn_8c01ca2c(param_1);
    if (second == 0u) {
        return 0u;
    }
    return (u32)fn_8c067c64(first, second);
}
