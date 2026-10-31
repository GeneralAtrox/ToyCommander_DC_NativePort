#include "game.h"

/* Reads quantisation-style tables from a decoder stream: while Stream_ExpectTag finds another table marker, reads
 * an obfuscated id byte (xored with the 4-byte key), a row count, then fills the 16-bit table entries
 * (table 0x2c4, or 0x344 for id 8) with each value read shifted left by 8. */
u32 Lib_MovieReadQuantTables(void *decoder)
{
    s32 param_1 = (s32)(uintptr_t)decoder;
    u8 *decoder_local = (u8 *)(uintptr_t)param_1;
    u8 **cursor = (u8 **)(decoder_local + 0x1044);
    u32 *key_pos = (u32 *)(decoder_local + 0x10fc);
    const u8 *key = decoder_local + 0x10f8;

    while ((s32)Stream_ExpectTag(param_1, (s32)0xa0000112u) > 0) {
        u32 id;
        s32 rows;
        s32 columns;
        s32 filled;
        u16 *entry;

        id = (u32)(**cursor ^ key[*key_pos & 3u]);
        *cursor += 2;
        *key_pos += 2;

        rows = (s16)Lib_MovieReadKeyedWord(param_1);
        entry = (u16 *)(decoder_local + 0x2c4);
        if (id == 8u) {
            entry += 0x40;
        }
        columns = (s32)id - 1;

        /* filled counts every entry read, not the rows */
        filled = 0;
        if (rows > 0) {
            do {
                s32 column;
                for (column = 0; column < columns; column++) {
                    s16 value = (s16)Lib_MovieReadKeyedWord(param_1);
                    *entry++ = (u16)((u32)(s32)value << 8);
                    filled++;
                }
                entry++;
            } while (filled < rows);
        }
    }
    return 0u;
}
