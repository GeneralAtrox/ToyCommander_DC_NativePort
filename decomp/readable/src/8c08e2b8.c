#include "game.h"

/* Bitwise OR of two 5-word (160-bit) masks into a third; does nothing without a destination. */
void Lib_MaskOr(void *mask_a, void *mask_b, void *out_mask)
{
    u32 param_1 = (u32)(uintptr_t)mask_a;
    u32 param_2 = (u32)(uintptr_t)mask_b;
    u32 param_3 = (u32)(uintptr_t)out_mask;
    const u32 *a = (const u32 *)(uintptr_t)param_1;
    const u32 *b = (const u32 *)(uintptr_t)param_2;
    u32 *out = (u32 *)(uintptr_t)param_3;
    int i;

    if (out == NULL) {
        return;
    }
    for (i = 0; i < 5; i++) {
        out[i] = a[i] | b[i];
    }
}
