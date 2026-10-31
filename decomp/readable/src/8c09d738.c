#include "game.h"

/* Reads one code from the bit stream. The byte's low bit says whether the cursor jumps to the next entry named by
 * the index stream; the code is the byte shifted down by one. */
static s32 take_code(u8 *ctx, u32 *bit_cursor, u32 *index_cursor)
{
    s32 byte = *(s8 *)(uintptr_t)*bit_cursor;
    s32 code = byte >> 1;

    *bit_cursor += 1;
    if ((byte & 1) != 0) {
        s32 index = *(s8 *)(uintptr_t)*index_cursor;

        *bit_cursor = *(u32 *)ctx + ((u32)index << 3);
        *index_cursor += 1;
    }
    return code;
}

/* Walks the record list for the entry equal to param_2, writes pixel pairs from the source words, then tail-calls
 * the entry the walk found. */
void Gfx_DecodeStrip(void *ctx, s32 entry_id)
{
    u32 param_1 = (u32)(uintptr_t)ctx;
    u8 *ctx_local = (u8 *)(uintptr_t)param_1;
    u32 *table = (u32 *)(uintptr_t)sh4_r(8);
    u32 index_cursor = sh4_r(9);
    u32 bit_cursor = sh4_r(10);
    u32 acc_hi = sh4_r(11);
    u32 acc_lo = sh4_r(12);
    u32 src = sh4_r(13);
    u32 dst = sh4_r(14);
    u8 *header = (u8 *)(uintptr_t)*(u32 *)(ctx_local + 0x04);
    u8 *entries = (u8 *)(uintptr_t)*(u32 *)(ctx_local + 0x08);
    u8 *record = header;
    u32 count = header[2];
    s32 flags = *(s16 *)header;
    u32 found = 0;
    u32 pending = 0;
    u32 pixel0 = 0;
    u32 pixel1 = 0;
    u32 mixed = 0;
    u32 target = 0;
    u32 high = 0;
    u32 low = 0;
    s32 code_a = 0;
    s32 code_b = 0;
    s32 code_c = 0;
    s32 code_d = 0;

    if ((flags & 1) != 0) {
        src = dst + *(u32 *)(header + 4);
    }

    /* Walk the records: each step adds the previous record's count byte and takes the entry it links to. */
    for (;;) {
        s32 link;

        count += pending;
        record += 8;
        link = *(s16 *)record;
        found = *(u32 *)(entries + (link >> 1));
        if ((link & 1) != 0) {
            break;
        }
        if (found != (u32)entry_id) {
            break;
        }
        pending = record[2];
    }

    *(u32 *)(ctx_local + 0x04) = (u32)(uintptr_t)record;
    *(u32 *)(ctx_local + 0x10) = found;
    count = (u32)((s32)count >> 1);

    /* Each pass writes four words (two pixel pairs) from two source words and four bit-coded table entries. */
    do {
        u32 *out = (u32 *)(uintptr_t)dst;
        u32 *in = (u32 *)(uintptr_t)src;

        code_a = take_code(ctx_local, &bit_cursor, &index_cursor);
        acc_lo += table[code_a - 128];
        code_b = take_code(ctx_local, &bit_cursor, &index_cursor);
        acc_lo += table[code_b - 128] << 16;
        code_c = take_code(ctx_local, &bit_cursor, &index_cursor);
        acc_hi += table[code_c];

        low = in[0] & 0x00ffffffu;
        low += (low << 16) & 0xff000000u;
        pixel0 = low + acc_lo + acc_hi;
        out[0] = pixel0;
        out[1] = pixel0;

        code_d = take_code(ctx_local, &bit_cursor, &index_cursor);
        high = in[2] & 0x0000ff00u;
        acc_hi += table[code_d];
        mixed = pixel0 & 0x00ff00ffu;
        pixel1 = high + (high << 16) + mixed + acc_hi;
        out[2] = pixel1;
        out[3] = pixel1;

        count -= 1;
        src += 16;
        dst += 16;
    } while (count != 0);

    target = *(u32 *)(ctx_local + 0x10);

    sh4_set_r(9, index_cursor);
    sh4_set_r(10, bit_cursor);
    sh4_set_r(11, acc_hi);
    sh4_set_r(12, acc_lo);
    sh4_set_r(13, src);
    sh4_set_r(14, dst);

    ((void (*)(u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32))(uintptr_t)target)(
        param_1, count, target, mixed, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
}
