#include "game.h"

/* Copies three words of the source record (pointer at +0x04) into the record:
 * source +0x4c -> +0x10, source +0x64 -> +0x14, and word +0x20 of the block
 * the source points to at +0x44 -> +0x0c. */
void fn_8c0990da(s32 param_1)
{
    u8 *record = (u8 *)(uintptr_t)(u32)param_1;
    u8 *source = *(u8 **)(record + 0x4);
    u8 *block;

    *(u32 *)(record + 0x10) = *(u32 *)(source + 0x4c);
    *(u32 *)(record + 0x14) = *(u32 *)(source + 0x64);
    block = *(u8 **)(source + 0x44);
    *(u32 *)(record + 0xc) = *(u32 *)(block + 0x20);
}
