#include "game.h"

// Writes the two floats at src to dst, each one plus 1.0 and halved.
void fn_8c075224(u32 param_1, u32 param_2)
{
    f32 *dst = (f32 *)(uintptr_t)param_1;
    f32 *src = (f32 *)(uintptr_t)param_2;

    dst[0] = (src[0] + 1.0f) * 0.5f;
    dst[1] = (src[1] + 1.0f) * 0.5f;
}
