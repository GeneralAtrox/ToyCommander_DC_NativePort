#include "game.h"

typedef void (*PixelRunFn)(void *record, u32 count, u32 handler, u32 mask);

/* Reads the next delta code from the code stream. An odd code ends the current 8-byte block: the stream then
 * continues at the block the next block index selects (relative to the record's block base). */
static s32 next_code(void *record, u8 **codes, s8 **blocks)
{
    s32 code = *(s8 *)*codes;

    *codes += 1;
    if (code & 1) {
        u8 *base = (u8 *)(uintptr_t)*(u32 *)record;
        s32 block = **blocks;

        *blocks += 1;
        *codes = base + block * 8;
    }
    return code >> 1;
}

/* Decodes delta-coded pixel pairs into the output (r14), adding them to the source words (r13), for the run
 * entries of the record whose value matches key; then jumps to the handler of the next entry.
 * Register state shared with the caller: r8 delta table, r9 block indices, r10 code stream, r11/r12 running
 * sums, r13 source words, r14 output. */
void Gfx_DecodePixelRun(void *record, s32 key)
{
    u8 *rec = (u8 *)record;
    const s32 *deltas = (const s32 *)(uintptr_t)sh4_r(8);
    s8 *blocks = (s8 *)(uintptr_t)sh4_r(9);
    u8 *codes = (u8 *)(uintptr_t)sh4_r(10);
    u32 sum_lo = sh4_r(11);
    u32 sum_hi = sh4_r(12);
    u32 *src = (u32 *)(uintptr_t)sh4_r(13);
    u32 *out = (u32 *)(uintptr_t)sh4_r(14);
    u8 *entry = (u8 *)(uintptr_t)*(u32 *)(rec + 4);
    u8 *values = (u8 *)(uintptr_t)*(u32 *)(rec + 8);
    u32 count = entry[2];
    u32 added = 0;
    u32 value;
    u32 mask = 0xff00ff00u;
    u32 handler;
    s16 head = *(s16 *)entry;

    if (head & 1) {
        src = (u32 *)((u8 *)out + *(u32 *)(entry + 4));
    }

    /* Merge the following entries while they carry the same key. */
    for (;;) {
        count += added;
        entry += 8;
        head = *(s16 *)entry;
        value = *(u32 *)(values + (head >> 1));
        if (head & 1) {
            break;
        }
        if (value != (u32)key) {
            break;
        }
        added = entry[2];
    }

    *(u32 *)(rec + 4) = (u32)(uintptr_t)entry;
    *(u32 *)(rec + 0x10) = value;

    do {
        u32 delta;
        u32 word;
        s32 code;

        /* pref: a store-queue slot never written holds the block 0x40 bytes earlier */
        if (((u32)(uintptr_t)out & 0xfc000000u) == 0xe0000000u && ((u32)(uintptr_t)out & 0x1fu) == 0) {
            u32 i;

            for (i = 0; i < 8; i++) {
                out[i] = out[i - 16];
            }
        }

        code = next_code(record, &codes, &blocks) - 0x80;
        sum_hi += (u32)deltas[code];
        code = next_code(record, &codes, &blocks) - 0x80;
        sum_hi += (u32)deltas[code] << 16;

        code = next_code(record, &codes, &blocks);
        word = *src++;
        sum_lo += (u32)deltas[code];
        word += sum_lo;

        code = next_code(record, &codes, &blocks);
        delta = (u32)deltas[code];
        sum_lo += delta;
        word += (delta << 16) + sum_hi;
        out[0] = word;
        word = (word & ~mask) + (*src++ & mask);

        code = next_code(record, &codes, &blocks);
        sum_lo += (u32)deltas[code];
        word += sum_lo;

        code = next_code(record, &codes, &blocks);
        delta = (u32)deltas[code];
        count--;
        sum_lo += delta;
        out[1] = (delta << 16) + word;
        out += 2;
    } while (count != 0);

    handler = *(u32 *)(rec + 0x10);

    sh4_set_r(8, (u32)(uintptr_t)deltas);
    sh4_set_r(9, (u32)(uintptr_t)blocks);
    sh4_set_r(10, (u32)(uintptr_t)codes);
    sh4_set_r(11, sum_lo);
    sh4_set_r(12, sum_hi);
    sh4_set_r(13, (u32)(uintptr_t)src);
    sh4_set_r(14, (u32)(uintptr_t)out);

    ((PixelRunFn)(uintptr_t)handler)(record, count, handler, mask);
}
