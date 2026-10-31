#include "game.h"

/* Function the decoder tail-jumps to: state, count, target, mask. */
typedef void (*DecodeTailFn)(u32 state, u32 count, u32 target, u32 mask);

/* The code byte at addr (signed). */
static s32 code_byte(u32 addr)
{
    return *(const s8 *)(uintptr_t)addr;
}

/* The 32-bit entry at table + 4 * index; index may be negative. */
static u32 table_word(u32 table, s32 index)
{
    return *(const u32 *)(uintptr_t)(table + (u32)index * 4u);
}

/* The 32-bit word at table + offset (a byte offset). */
static u32 table_word_at_byte(u32 table, s32 offset)
{
    return *(const u32 *)(uintptr_t)(table + (u32)offset);
}

/* Reads the code byte at the cursor and moves the cursor past it. */
static s32 read_code(u32 *cursor)
{
    s32 code = code_byte(*cursor);
    *cursor += 1u;
    return code;
}

/* An escape code: the cursor jumps to the node at state's base + 8 * the next alternate byte. */
static void take_escape(u32 *cursor, u32 *alt_cursor, u32 state)
{
    u32 base = *(const u32 *)(uintptr_t)state;
    *cursor = base + ((u32)code_byte(*alt_cursor) << 3);
    *alt_cursor += 1u;
}

/* The low 24 bits of a word, with its second byte also placed in the top byte. */
static u32 pack_word(u32 word)
{
    u32 low = word & 0x00ffffffu;
    return low + ((low & 0xff00u) << 16);
}

/* A store-queue prefetch: copies the 32-byte block sent to the queue from the block before it. */
static void sq_pref_copy(u32 addr)
{
    u32 block = addr & 0xffffffe0u;
    u32 offset;
    if ((addr & 0xfc000000u) != 0xe0000000u)
        return;
    for (offset = addr & 0x1fu; offset < 32u; offset += 4u) {
        u32 *dst = (u32 *)(uintptr_t)(block + offset);
        const u32 *src = (const u32 *)(uintptr_t)(block - 0x40u + offset);
        *dst = *src;
    }
}

/* Decodes a run of 8-byte records and then count pairs of output words from the code streams, and
 * tail-jumps to the target stored in the state. */
void Lib_DecodeRun(u32 state, s32 key)
{
    u32 *state_local = (u32 *)(uintptr_t)state;
    u32 key_local = (u32)key;
    u32 out = sh4_r(14);
    u32 table8 = sh4_r(8);
    u32 alt = sh4_r(9);
    u32 cur = sh4_r(10);
    u32 sum_b = sh4_r(11);
    u32 sum_a = sh4_r(12);
    u32 src = sh4_r(13);
    u32 record;
    u32 count;
    u32 table;
    u32 found;
    s32 head;
    u32 target;

    /* state[1] is the record cursor, state[2] the table of values, state[4] the value found. */
    record = state_local[1];
    count = (u32)*(const u8 *)(uintptr_t)(record + 2u);
    head = *(const s16 *)(uintptr_t)record;
    table = state_local[2];
    if ((head & 1) != 0)
        src = out + *(const u32 *)(uintptr_t)(record + 4u);

    /* Step over records while their table value equals key; count sums the records passed. */
    for (;;) {
        s32 next_head;
        record += 8u;
        next_head = *(const s16 *)(uintptr_t)record;
        found = table_word_at_byte(table, next_head >> 1);
        if ((next_head & 1) != 0 || found != key_local)
            break;
        count += (u32)*(const u8 *)(uintptr_t)(record + 2u);
    }
    state_local[1] = record;
    state_local[4] = found;

    /* Each pass writes two output words and reads six code bytes. */
    do {
        s32 code;
        s32 hi;
        u32 word;

        sq_pref_copy(out);

        code = read_code(&cur);
        if ((code & 1) != 0)
            take_escape(&cur, &alt, state);
        sum_a += table_word(table8, (code >> 1) - 128);

        code = read_code(&cur);
        if ((code & 1) != 0)
            take_escape(&cur, &alt, state);
        hi = (code >> 1) - 128;

        code = read_code(&cur);
        sum_a += table_word(table8, hi) << 16;
        if ((code & 1) != 0)
            take_escape(&cur, &alt, state);
        hi = code >> 1;

        word = *(const u32 *)(uintptr_t)src;
        src += 4u;
        sum_b += table_word(table8, hi);
        code = read_code(&cur);
        *(u32 *)(uintptr_t)out = sum_a + sum_b + pack_word(word);
        if ((code & 1) != 0)
            take_escape(&cur, &alt, state);
        sum_a += table_word(table8, (code >> 1) - 128);

        code = read_code(&cur);
        if ((code & 1) != 0)
            take_escape(&cur, &alt, state);
        hi = (code >> 1) - 128;

        code = read_code(&cur);
        sum_a += table_word(table8, hi) << 16;
        if ((code & 1) != 0)
            take_escape(&cur, &alt, state);

        word = *(const u32 *)(uintptr_t)src;
        src += 4u;
        sum_b += table_word(table8, code >> 1);
        *(u32 *)(uintptr_t)(out + 4u) = sum_a + sum_b + pack_word(word);
        out += 8u;
        count -= 1u;
    } while (count != 0u);

    sh4_set_r(9, alt);
    sh4_set_r(10, cur);
    sh4_set_r(11, sum_b);
    sh4_set_r(12, sum_a);
    sh4_set_r(13, src);
    sh4_set_r(14, out);

    target = state_local[4];
    ((DecodeTailFn)(uintptr_t)target)(state, count, target, 0x00ffffffu);
}
