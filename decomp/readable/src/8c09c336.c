#include "game.h"

/* Returns the address of the current row in an object's word buffer (buffer at 0x10ac, row stride in words at
 * 0x2b0). In mode 2 (low bits of the word at 0x1104) with nothing at 0x10b4, the row is offset by the signed
 * index at 0x50 plus 2. */
s32 Gfx_GetCurrentRow(void *object)
{
    s32 param_1 = (s32)(uintptr_t)object;
    u8 *obj = (u8 *)(uintptr_t)(u32)param_1;
    u32 stride = *(u32 *)(obj + 0x2b0);
    u32 buffer = *(u32 *)(obj + 0x10ac);
    u16 mode_flags = *(u16 *)(obj + 0x1104);
    u32 pending = *(u32 *)(obj + 0x10b4);

    if ((mode_flags & 3u) == 2u && pending == 0u) {
        s32 index = *(s16 *)(obj + 0x50);
        return (s32)(buffer + (u32)(index + 2) * stride * 4u);
    }
    return (s32)(buffer + stride * 4u);
}
