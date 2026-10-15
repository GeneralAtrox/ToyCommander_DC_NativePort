#include "game.h"

/* Copies the default font sheet over the buffer at param_1, if one was given. */
void Font_GetDefault(FontSheet *out)
{
    s32 param_1 = (s32)(uintptr_t)out;
    void *dst;

    if (param_1 == 0) {
        return;
    }

    dst = (void *)(uintptr_t)(u32)param_1;
    (void)Mem_Copy(dst, &g_defaultFont, sizeof(FontSheet));
}
