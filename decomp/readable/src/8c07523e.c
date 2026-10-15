#include "game.h"

/* Copies the two UV floats (as raw 32-bit words) from uv to out_uv. */
void Lib_MeshUvCopy(f32 *out_uv, const f32 *uv)
{
    u32 *dst = (u32 *)out_uv;
    const u32 *src = (const u32 *)uv;

    dst[0] = src[0];
    dst[1] = src[1];
}
