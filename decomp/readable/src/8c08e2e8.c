#include "game.h"

/* Copies a five-word record from src to dst; does nothing when dst is null. */
void Lib_CopyRecord(void *dst, void *src)
{
    u32 param_1 = (u32)(uintptr_t)dst;
    u32 param_2 = (u32)(uintptr_t)src;
    u32 *dst_local = (u32 *)(uintptr_t)param_1;
    const u32 *src_local = (const u32 *)(uintptr_t)param_2;
    int i;

    if (dst_local == 0) {
        return;
    }
    for (i = 0; i < 5; i++) {
        dst_local[i] = src_local[i];
    }
}
