#include "game.h"

/* Thin wrapper: fill param_r6 bytes at address param_r4 with the byte value param_r5. */
void fn_8c08ed9a(u32 param_r4, u32 param_r5, u32 param_r6)
{
    void *dst = (void *)(uintptr_t)param_r4;

    (void)memset(dst, (s32)param_r5, param_r6);
}
