#include "game.h"

/* Reads the next big-endian 16-bit word from a decoder's input stream, unscrambling each byte by XOR with the
 * next byte of the 4-byte rolling key, and advances the stream by two bytes. */
s32 fn_8c09b366(s32 param_1)
{
    u8 *decoder = (u8 *)(uintptr_t)param_1;
    u32 *stream_pos = (u32 *)(decoder + 0x1044);
    u8 *key = decoder + 0x10f8;
    u32 *key_index = (u32 *)(decoder + 0x10fc);
    u8 *src = (u8 *)(uintptr_t)*stream_pos;
    u32 high;
    u32 low;
    u32 key_high;
    u32 key_low;

    high = src[0];
    key_high = key[*key_index & 3u];
    (*key_index)++;
    key_low = key[*key_index & 3u];
    (*key_index)++;
    low = src[1];

    *stream_pos += 2u;
    return (s32)((((high ^ key_high) & 0xffu) << 8) + ((low ^ key_low) & 0xffu));
}
