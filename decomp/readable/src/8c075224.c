#include "game.h"

// Writes the two floats at src to dst, each one plus 1.0 and halved.
void Lib_RemapVec2Unit(void *dst, void *src)
{
    u32 param_1 = (u32)(uintptr_t)dst;
    u32 param_2 = (u32)(uintptr_t)src;
    f32 *dst_local = (f32 *)(uintptr_t)param_1;
    f32 *src_local = (f32 *)(uintptr_t)param_2;

    dst_local[0] = (src_local[0] + 1.0f) * 0.5f;
    dst_local[1] = (src_local[1] + 1.0f) * 0.5f;
}
