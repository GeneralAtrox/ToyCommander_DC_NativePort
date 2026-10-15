#include "game.h"

/* Builds a clip parameter block in the guest stack frame below the caller's r14, then leaves r14 at the top of
 * the block for the next call. The block holds pcw, four zero words, the float constants, and the clip rectangle. */
void Pvr_EmitListClip(u32 pcw, s32 x0, s32 y0, s32 x1, s32 y1)
{
    u8 *block = (u8 *)(uintptr_t)sh4_r(14);

    *(u32 *)(block + 0x00) = pcw;
    *(u32 *)(block + 0x04) = 0;
    *(u32 *)(block + 0x08) = 0;
    *(u32 *)(block + 0x0c) = 0;

    *(u32 *)(block + 0x20) = 0xf0000000u;
    *(f32 *)(block + 0x24) = -1.5f;
    *(f32 *)(block + 0x28) = -1.0f;
    *(f32 *)(block + 0x2c) = 0.099999994f;
    *(f32 *)(block + 0x30) = -0.5f;
    *(f32 *)(block + 0x34) = -1.0f;
    *(f32 *)(block + 0x38) = 0.099999994f;
    *(f32 *)(block + 0x3c) = -0.5f;
    *(f32 *)(block + 0x40) = -0.5f;
    *(f32 *)(block + 0x44) = 0.099999994f;
    *(f32 *)(block + 0x48) = -1.5f;
    *(f32 *)(block + 0x4c) = -0.5f;

    *(u32 *)(block + 0xa0) = 0x20000000u;

    *(s32 *)(block + 0xb0) = x0;
    *(s32 *)(block + 0xb4) = y0;
    *(s32 *)(block + 0xb8) = x1;
    *(s32 *)(block + 0xbc) = y1;

    sh4_set_r(14, (u32)(uintptr_t)(block + 0xc0));
}
