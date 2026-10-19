#include "game.h"

/* Thin wrapper: copies byte_count bytes from src to dst (tail call to Sdk_MemCpyDuck). */
void fn_8c08ed94(u32 param_r4, u32 param_r5, u32 param_r6)
{
    void *dst = (void *)(uintptr_t)param_r4;
    const void *src = (const void *)(uintptr_t)param_r5;
    u32 byte_count = param_r6;

    (void)Sdk_MemCpyDuck(dst, src, byte_count);
}
