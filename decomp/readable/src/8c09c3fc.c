#include "game.h"

/* Byte size of a buffer holding width * (rows + 1) 16-bit entries, rounded up to
 * a 32-byte multiple, plus a 0x40-byte header. */
s32 Lib_CalcBufferSize(s32 width, s32 rows)
{
    u32 entries = (u32)width * ((u32)rows + 1u);
    u32 data_size = (entries * 2u + 31u) & ~31u;

    return (s32)(data_size + 0x40u);
}
