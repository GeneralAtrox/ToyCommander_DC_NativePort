#include "game.h"

/* Copies the string at src to dst (the game's unaligned-safe string copy). */
void Lib_CopyStringUnaligned(void *dst, const void *src)
{
    u32 param_r4 = (u32)(uintptr_t)dst;
    u32 param_r5 = (u32)(uintptr_t)src;
    Shc_StrCpyUnaligned((char *)(uintptr_t)param_r4,
                        (const char *)(uintptr_t)param_r5,
                        param_r4);
}
