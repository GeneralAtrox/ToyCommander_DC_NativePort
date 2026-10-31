#include "game.h"

/* Decoder state words (no struct is declared for it yet):
 *   0x05d  u8   header byte
 *   0x05e  u16  header value
 *   0x2a4  u8 * entry 0x80 of the code table
 *   0x844  u8[] code table, 8 bytes per entry
 *   0x1044 u8 * read cursor into the input stream */

/* The stream read cursor. */
static u8 **cursor_of(u8 *state)
{
    return (u8 **)(state + 0x1044);
}

/* The code table entry `entry` (8 bytes each). */
static u8 *code_entry(u8 *state, s32 entry)
{
    return state + 0x844 + entry * 8;
}

/* Takes the next stream byte. The cursor stays in the state: the table writes may run over it. */
static u8 next_byte(u8 *state)
{
    u8 **cursor = cursor_of(state);
    u8 *p = *cursor;

    *cursor = p + 1;
    return *p;
}

/* Reads one code entry: a signed length, then that many bytes stored shifted left by one; the last byte gets
 * bit 0 set as an end marker. */
static void read_code_entry(u8 *state, s32 entry)
{
    u8 *codes = code_entry(state, entry);
    s32 length = (s8)next_byte(state);
    s32 i = 0;

    for (; i < length; i++) {
        u8 value = next_byte(state);
        codes[i] = (u8)(value << 1);
    }
    codes[i - 1] |= 1;
}

/* Reads a code table header and its entries from the stream: entries 0x80..0xff first, then 0..count-0x81. */
u32 Lib_MovieReadCodeTable(void *state)
{
    s32 param_1 = (s32)(uintptr_t)state;
    u8 *state_local = (u8 *)(uintptr_t)(u32)param_1;
    u32 found;
    s16 count;
    s32 entry;
    s32 low_count;

    found = Stream_ExpectTag(param_1, (s32)0xa0000105u);
    if ((s32)found < 0) {
        found = Stream_ExpectTag(param_1, (s32)0xa000010au);
        if ((s32)found < 0) {
            return 0xffffffffu;
        }
        if (found == 0u) {
            return 0u;
        }
        state_local[0x5d] = next_byte(state_local);
        *(u16 *)(state_local + 0x5e) = (u16)Lib_ReadU16BE(param_1);
        Lib_FillPowerTable(param_1);
    }
    if (found == 0u) {
        return 0u;
    }

    Lib_ReadU16BE(param_1);
    count = (s16)Lib_ReadU16BE(param_1);
    (*cursor_of(state_local))++; /* skipped byte */
    *(u8 **)(state_local + 0x2a4) = code_entry(state_local, 0x80);

    for (entry = 0x80; entry < 0x100; entry++) {
        read_code_entry(state_local, entry);
    }

    low_count = count - 0x80;
    for (entry = 0; entry < low_count; entry++) {
        read_code_entry(state_local, entry);
    }
    return 0u;
}
