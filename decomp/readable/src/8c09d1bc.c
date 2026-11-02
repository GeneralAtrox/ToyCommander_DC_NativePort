#include "game.h"

typedef void (*VertexHandler)(u32 control_block, u32 count, u32 handler, u32 last_color);

/* Moves the code stream to the next segment: base + 8 * (next signed index byte). */
static const s8 *Gfx_NextCodeSegment(const u8 *block, const s8 **index)
{
    s32 segment = **index;
    const u8 *base = *(u8 *const *)(block + 0x00);

    *index += 1;
    return (const s8 *)(base + segment * 8);
}

/*
 * Decodes packed vertices into the output (r14). The control block's record list gives the vertex count; each
 * vertex takes four code bytes (deltas from the table in r8, added to the accumulators r12 and r11) and two
 * colour words. A code byte with bit 0 set moves the code stream (r10) to the segment named by the next index
 * byte (r9). Then chains to the handler of the record found for search_key.
 */
void Gfx_DecodeVertices(u32 control_block, s32 search_key)
{
    u8 *block = (u8 *)(uintptr_t)control_block;
    const u32 *deltas = (const u32 *)(uintptr_t)sh4_r(8);
    const s8 *index = (const s8 *)(uintptr_t)sh4_r(9);
    const s8 *code = (const s8 *)(uintptr_t)sh4_r(10);
    u32 acc_hi = sh4_r(11);
    u32 acc_lo = sh4_r(12);
    const u32 *colors = (const u32 *)(uintptr_t)sh4_r(13);
    u32 *out = (u32 *)(uintptr_t)sh4_r(14);
    const u8 *keys = *(u8 **)(block + 0x08);
    const u8 *record = *(u8 **)(block + 0x04);
    u32 count = *(const u8 *)(record + 2);
    u32 next_count = 0;
    u32 handler;
    u32 sq_last = 0xffffffffu;
    u32 last_color = 0;
    s16 entry;

    if (*(const s16 *)record & 1) {
        colors = (const u32 *)((u8 *)out + *(const u32 *)(record + 4));
    }

    /* Add up the counts of the following records while their key matches. */
    for (;;) {
        record += 8;
        count += next_count;
        entry = *(const s16 *)record;
        handler = *(const u32 *)(keys + (entry >> 1));
        if (entry & 1) {
            break;
        }
        if (handler != (u32)search_key) {
            break;
        }
        next_count = *(const u8 *)(record + 2);
    }
    *(const u8 **)(block + 0x04) = record;
    *(u32 *)(block + 0x10) = handler;

    do {
        s32 byte;
        u32 color;
        u32 word;
        u32 green;

        byte = *code++;
        if (((u32)(uintptr_t)out & 0xfc000000u) == 0xe0000000u) {
            /* pref into the store queue: the first pref of a block sends the queue's stale buffer, which still
             * holds the block sent 0x40 bytes earlier. */
            u32 *sq_block = (u32 *)((uintptr_t)out & ~(uintptr_t)0x1f);
            u32 k;

            if ((u32)(uintptr_t)sq_block != sq_last) {
                for (k = 0; k < 8; k++) {
                    sq_block[k] = sq_block[k - 16];
                }
                sq_last = (u32)(uintptr_t)sq_block;
            }
        }
        if (byte & 1) {
            code = Gfx_NextCodeSegment(block, &index);
        }
        acc_lo += deltas[(byte >> 1) - 0x80];

        byte = *code++;
        if (byte & 1) {
            code = Gfx_NextCodeSegment(block, &index);
        }
        acc_lo += deltas[(byte >> 1) - 0x80] << 16;

        byte = *code++;
        color = *colors++;
        if (byte & 1) {
            code = Gfx_NextCodeSegment(block, &index);
        }
        acc_hi += deltas[byte >> 1];

        byte = *code++;
        color &= 0x00ffffffu;
        word = color + ((color << 16) & 0xff000000u) + (acc_lo + acc_hi);
        last_color = *colors++;
        out[0] = word;
        if (byte & 1) {
            code = Gfx_NextCodeSegment(block, &index);
        }
        acc_hi += deltas[byte >> 1];

        count--;
        green = last_color & 0x0000ff00u;
        last_color = green + (green << 16);
        out[1] = (word & 0x00ff00ffu) + last_color + acc_hi;
        out += 2;
    } while (count != 0);

    handler = *(u32 *)(block + 0x10);
    sh4_set_r(8, (u32)(uintptr_t)deltas);
    sh4_set_r(9, (u32)(uintptr_t)index);
    sh4_set_r(10, (u32)(uintptr_t)code);
    sh4_set_r(11, acc_hi);
    sh4_set_r(12, acc_lo);
    sh4_set_r(13, (u32)(uintptr_t)colors);
    sh4_set_r(14, (u32)(uintptr_t)out);
    ((VertexHandler)(uintptr_t)handler)(control_block, count, handler, last_color);
}
