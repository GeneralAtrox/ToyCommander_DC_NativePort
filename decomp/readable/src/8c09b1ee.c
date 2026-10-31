#include "game.h"

/* Reads a big-endian 32-bit word from the reader's byte cursor (the word at +0x1044) and advances it. */
u32 Lib_MovieReadBigEndianU32(s32 player_addr)
{
    s32 param_1 = player_addr;
    u32 *cursor = (u32 *)((u8 *)(uintptr_t)param_1 + 0x1044);
    const u8 *bytes = (const u8 *)(uintptr_t)*cursor;
    u32 value = ((u32)bytes[0] << 24) + ((u32)bytes[1] << 16) + ((u32)bytes[2] << 8) + bytes[3];

    *cursor += 4;
    return (s32)value;
}
