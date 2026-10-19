#include "game.h"

/* Reads XOR-keyed table records from a decoder stream while fn_8c09b3b0 reports more data: each record is a
 * table index byte and a count byte (both XORed with the rolling 4-byte key), then count 16-bit values that
 * fn_8c09b366 decodes into that 0x100-byte table at state + 0x60. */
u32 fn_8c09b9b4(s32 param_1)
{
    u8 *state = (u8 *)(uintptr_t)param_1;
    u32 *cursor = (u32 *)(state + 0x1044);
    u8 *key = state + 0x10f8;
    u32 *key_pos = (u32 *)(state + 0x10fc);
    const s32 marker = (s32)0xa0000102u;

    while ((s32)fn_8c09b3b0(param_1, marker) > 0) {
        u8 *src;
        u32 table;
        s32 count;
        u16 *dest;

        src = (u8 *)(uintptr_t)(*cursor)++;
        table = (u8)(*src ^ key[(*key_pos)++ & 3u]);
        src = (u8 *)(uintptr_t)(*cursor)++;
        count = (u8)(*src ^ key[(*key_pos)++ & 3u]);

        dest = (u16 *)(state + 0x60 + (table << 8));
        while (count-- > 0) {
            *dest++ = (u16)fn_8c09b366(param_1);
        }
    }
    return 0u;
}
