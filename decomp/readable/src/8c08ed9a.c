#include "game.h"

/* Thin wrapper: fill param_r6 bytes at address param_r4 with the byte value param_r5. */
void Lib_MemFill(void *dst, s32 value, u32 size)
{
    u32 param_r5 = value;
    (void)memset(dst, (s32)param_r5, size);
}
