#include "game.h"

/* Reads a big-endian 16-bit value at the reader's cursor (word 0x1044 of the
 * reader state) and advances the cursor past it. */
u16 Lib_ReadU16BE(s32 reader_addr)
{
    s32 param_1 = reader_addr;
    u8 *reader_local = (u8 *)(uintptr_t)param_1;
    u8 **cursor = (u8 **)(reader_local + 0x1044);
    const u8 *bytes = *cursor;
    s32 value = (bytes[0] << 8) + bytes[1];

    *cursor += 2;
    return (u16)value;
}
