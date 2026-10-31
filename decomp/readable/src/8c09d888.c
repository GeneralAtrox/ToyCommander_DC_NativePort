#include "game.h"

/* Tail-call target: the four integer argument registers. */
typedef void (*StreamTailFn)(u32 stream, u32 count, u32 target, u32 last_word);

/* Reads the next code byte. Its top 7 bits, signed, are the symbol; bit 0 set means the code
 * position jumps to the record (8 bytes) that the index stream selects. */
static s32 read_symbol(u8 **code, u8 **index, u8 *stream)
{
    s8 code_byte = (s8)**code;
    s8 record_index = 0;

    *code += 1;
    if ((code_byte & 1) != 0) {
        record_index = (s8)**index;
        *index += 1;
        *code = *(u8 **)stream + record_index * 8;
    }
    return code_byte >> 1;
}

/* RGB bits of a word, with the top byte of the rgb part copied from the blue byte's shifted lane. */
static u32 expand_rgb(u32 value)
{
    u32 rgb = value & 0x00ffffffu;

    return rgb + ((rgb << 16) & 0xff000000u);
}

/* Green lane of a word, duplicated into the red and blue positions. */
static u32 spread_green_lane(u32 value)
{
    u32 lane = value & 0x0000ff00u;

    return lane + (lane << 16);
}

/* Decodes runs of packed 4-word blocks from the stream into the output words. Walks the records to find the
 * table entry that ends the run, then tail-calls that entry with the stream state. */
void Gfx_DecodeBlockRun(u32 stream, s32 entry_key)
{
    u8 *stream_local = (u8 *)(uintptr_t)stream;
    u8 *record = *(u8 **)(stream_local + 0x04);
    s16 flags = *(s16 *)record;
    s32 count = record[2];
    u32 *out = (u32 *)(uintptr_t)sh4_r(14);
    u32 *src = (u32 *)(uintptr_t)sh4_r(13);
    u8 *table = *(u8 **)(stream_local + 0x08);
    u32 found = 0;
    u8 *index = (u8 *)(uintptr_t)sh4_r(9);
    u8 *code = (u8 *)(uintptr_t)sh4_r(10);
    u32 *lut = (u32 *)(uintptr_t)sh4_r(8);
    u32 sum_a = sh4_r(12);
    u32 sum_b = sh4_r(11);
    u32 last_word = 0;
    u32 mask = 0;
    u32 target = 0;

    if ((flags & 1) != 0) {
        src = (u32 *)((u8 *)out + *(u32 *)(record + 4));
    }

    /* Follow records while they carry no flag 1 and their table entry equals param_2. */
    for (;;) {
        record += 8;
        flags = *(s16 *)record;
        found = *(u32 *)(table + (flags >> 1));
        if ((flags & 1) != 0 || found != (u32)entry_key) {
            break;
        }
        count += record[2];
    }

    *(u8 **)(stream_local + 0x04) = record;
    *(u32 *)(stream_local + 0x10) = found;
    count >>= 1;

    do {
        s32 sym_a = read_symbol(&code, &index, stream_local);
        sum_a += lut[sym_a - 128];

        s32 sym_b = read_symbol(&code, &index, stream_local);
        sum_a += lut[sym_b - 128] << 16;

        s32 sym_c = read_symbol(&code, &index, stream_local);
        sum_b += lut[sym_c];
        out[0] = expand_rgb(src[0]) + sum_a + sum_b;
        mask = out[0] & 0x00ff00ffu;

        s32 sym_d = read_symbol(&code, &index, stream_local);
        sum_b += lut[sym_d];
        out[1] = spread_green_lane(src[1]) + mask + sum_b;

        s32 sym_e = read_symbol(&code, &index, stream_local);
        sum_b += lut[sym_e];
        out[2] = spread_green_lane(src[2]) + mask + sum_b;

        s32 sym_f = read_symbol(&code, &index, stream_local);
        sum_b += lut[sym_f];
        last_word = spread_green_lane(src[3]) + mask + sum_b;
        out[3] = last_word;

        src += 4;
        out += 4;
        count -= 1;
    } while (count != 0);

    sh4_set_r(8, (u32)(uintptr_t)lut);
    sh4_set_r(9, (u32)(uintptr_t)index);
    sh4_set_r(10, (u32)(uintptr_t)code);
    sh4_set_r(11, sum_b);
    sh4_set_r(12, sum_a);
    sh4_set_r(13, (u32)(uintptr_t)src);
    sh4_set_r(14, (u32)(uintptr_t)out);

    target = *(u32 *)(stream_local + 0x10);
    ((StreamTailFn)(uintptr_t)target)(stream, (u32)count, target, last_word);
}
