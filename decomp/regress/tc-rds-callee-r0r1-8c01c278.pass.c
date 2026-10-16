#include "game.h"

/* fn_8c067c64 is an SHC runtime helper taking r1 / r0 (param_r0, param_r1): called by name, the call trap puts
 * each argument in the register its raw signature names. */
u32 fn_8c01c278(u32 param_1)
{
    u32 first = (u32)fn_8c01ca2c(param_1);
    u32 second = (u32)fn_8c01ca2c(param_1);
    if (second == 0u) {
        return 0u;
    }
    return (u32)fn_8c067c64(second, first);
}
