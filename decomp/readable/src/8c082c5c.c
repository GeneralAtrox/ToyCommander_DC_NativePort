#include "game.h"

/* Copies the string at src to dst (the game's unaligned-safe string copy). */
void fn_8c082c5c(u32 param_r4, u32 param_r5)
{
    Shc_StrCpyUnaligned((char *)(uintptr_t)param_r4,
                        (const char *)(uintptr_t)param_r5,
                        param_r4);
}
