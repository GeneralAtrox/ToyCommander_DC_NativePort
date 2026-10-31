#include "game.h"

/* Copies three words of the source record (pointer at +0x04) into the record:
 * source +0x4c -> +0x10, source +0x64 -> +0x14, and word +0x20 of the block
 * the source points to at +0x44 -> +0x0c. */
void Lib_MovieFillStreamRecord(void *record)
{
    s32 param_1 = (s32)(uintptr_t)record;
    u8 *record_local = (u8 *)(uintptr_t)(u32)param_1;
    u8 *source = *(u8 **)(record_local + 0x4);
    u8 *block;

    *(u32 *)(record_local + 0x10) = *(u32 *)(source + 0x4c);
    *(u32 *)(record_local + 0x14) = *(u32 *)(source + 0x64);
    block = *(u8 **)(source + 0x44);
    *(u32 *)(record_local + 0xc) = *(u32 *)(block + 0x20);
}
