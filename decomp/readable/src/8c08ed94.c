#include "game.h"

/* Thin wrapper: copies byte_count bytes from src to dst (tail call to Sdk_MemCpyDuck). */
void Lib_MemCopy(void *dst, void *src, u32 byte_count)
{
    u32 param_r5 = (u32)(uintptr_t)src;
    const void *src_local = (const void *)(uintptr_t)param_r5;

    (void)Sdk_MemCpyDuck(dst, src_local, byte_count);
}
