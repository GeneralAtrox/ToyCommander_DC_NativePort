#include "game.h"

/* Copies a five-word record from src to dst; does nothing when dst is null. */
void fn_8c08e2e8(u32 param_1, u32 param_2)
{
    u32 *dst = (u32 *)(uintptr_t)param_1;
    const u32 *src = (const u32 *)(uintptr_t)param_2;
    int i;

    if (dst == 0) {
        return;
    }
    for (i = 0; i < 5; i++) {
        dst[i] = src[i];
    }
}
