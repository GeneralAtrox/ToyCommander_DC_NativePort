#include "game.h"

/* Reads one byte of the stream and decodes it with the rolling 4-byte key. */
static u8 read_keyed_byte(u32 *cursor, u8 *key, u32 *key_pos)
{
    u8 *src = (u8 *)(uintptr_t)*cursor;
    u8 key_byte = key[*key_pos & 3u];

    *cursor += 1u;
    *key_pos += 1u;
    return (u8)(*src ^ key_byte);
}

/* Reads XOR-keyed table records from a decoder stream while Stream_ExpectTag reports more data: each record is a
 * table index byte and a count byte, then count 16-bit values that Lib_MovieReadKeyedWord decodes into that
 * 0x100-byte table at state + 0x60. */
u32 Lib_MovieLoadTables(void *decoder_state)
{
    s32 decoder_addr = (s32)(uintptr_t)decoder_state;
    u8 *state = (u8 *)decoder_state;
    u32 *cursor = (u32 *)(state + 0x1044);
    u8 *key = state + 0x10f8;
    u32 *key_pos = (u32 *)(state + 0x10fc);
    s32 tag = (s32)0xa0000102u;

    while (Stream_ExpectTag(decoder_addr, tag) > 0) {
        u8 table = read_keyed_byte(cursor, key, key_pos);
        s32 count = read_keyed_byte(cursor, key, key_pos);
        u16 *values = (u16 *)(state + 0x60 + ((u32)table << 8));
        s32 i;

        for (i = 0; i < count; i++) {
            values[i] = (u16)Lib_MovieReadKeyedWord(decoder_addr);
        }
    }
    return 0u;
}
