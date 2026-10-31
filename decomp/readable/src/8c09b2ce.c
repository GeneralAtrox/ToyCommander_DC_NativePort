#include "game.h"

/* Reads the next 32-bit big-endian word from a decoder's byte stream, each byte
 * XORed with the next byte of its cycling 4-byte key; advances the stream by 4. */
s32 Movie_ReadKeyedWord(s32 decoder_addr)
{
    s32 param_1 = decoder_addr;
    u8 *decoder_local = (u8 *)(uintptr_t)(u32)param_1;
    u8 **stream = (u8 **)(decoder_local + 0x1044);
    u8 *key = decoder_local + 0x10f8;
    u32 *key_pos = (u32 *)(decoder_local + 0x10fc);
    u8 *src = *stream;
    u32 value = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        u32 pos = *key_pos;
        u8 byte = src[i];

        *key_pos = pos + 1;
        value = (value << 8) + ((u32)(byte ^ key[pos & 3]) & 0xffu);
    }
    *stream += 4;
    return (s32)value;
}
