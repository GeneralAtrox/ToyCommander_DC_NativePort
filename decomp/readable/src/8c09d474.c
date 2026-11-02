#include "game.h"

/* Reads the next control byte of the code stream. A byte with its low bit set is a jump: the stream then
 * continues at the record's base plus 8 times the next byte of the escape stream. */
static s32 read_code(u32 *record, s8 **code_src, s8 **escape_src)
{
    s32 code = (s32)**code_src;

    *code_src += 1;
    if ((code & 1) != 0) {
        s32 jump = (s32)**escape_src;

        *escape_src += 1;
        *code_src = (s8 *)(uintptr_t)(record[0] + ((u32)jump << 3));
    }
    return code;
}

/* Decodes a run of packed 16-bit pixel pairs from the code stream into the output words, then tail-calls the
 * routine whose address is stored in the record at +0x10. */
void Gfx_DecodePixelRun(void *record, s32 key)
{
    u32 param_1 = (u32)(uintptr_t)record;
    u32 *record_local = (u32 *)(uintptr_t)param_1;
    u32 key_local = (u32)key;
    const u32 blend_mask = 0xff00ff00u;
    u8 *entry = (u8 *)(uintptr_t)record_local[1];
    const u8 *table = (const u8 *)(uintptr_t)record_local[2];
    u32 count = entry[2];
    u32 found = 0u;
    s32 pending = 0;
    u32 target = 0u;
    s32 i = 0;
    s32 first = 1;

    u32 *codebook = (u32 *)(uintptr_t)sh4_r(8);
    s8 *escape_src = (s8 *)(uintptr_t)sh4_r(9);
    s8 *code_src = (s8 *)(uintptr_t)sh4_r(10);
    u32 running_sum = sh4_r(11);
    u32 packed_sum = sh4_r(12);
    u32 *word_src = (u32 *)(uintptr_t)sh4_r(13);
    u32 *out = (u32 *)(uintptr_t)sh4_r(14);

    s16 header_flags = *(s16 *)entry;

    if ((header_flags & 1) != 0) {
        word_src = (u32 *)(uintptr_t)((u32)(uintptr_t)out + *(u32 *)(entry + 4));
    }

    /* Skip entries while their key matches; the bytes of each skipped entry are counted. */
    for (;;) {
        s16 word;

        count += (u32)pending & 0xffu;
        entry += 8;
        word = *(s16 *)entry;
        /* The table word is read even for a jump entry: it is the target left in the record. */
        found = *(const u32 *)(table + (word >> 1));
        if ((word & 1) != 0) {
            break;
        }
        if (found != key_local) {
            break;
        }
        pending = (s32)*(s8 *)(entry + 2);
    }

    record_local[1] = (u32)(uintptr_t)entry;
    record_local[4] = found;

    do {
        u32 word_a;
        u32 word_b;
        u32 part;
        s32 code;

        /* pref: a store-queue line not stored to yet still holds the queue's old contents, the line 0x40 bytes
         * earlier; the words from out to the line's end are sent as they are. */
        if (((u32)(uintptr_t)out & 0xfc000000u) == 0xe0000000u && (first || ((u32)(uintptr_t)out & 0x1fu) < 8u)) {
            s32 words = (s32)((0x20u - ((u32)(uintptr_t)out & 0x1fu)) >> 2);

            for (i = 0; i < words; i++) {
                out[i] = out[i - 16];
            }
        }
        first = 0;

        code = read_code(record_local, &code_src, &escape_src);
        part = codebook[(code >> 1) - 0x80];
        code = read_code(record_local, &code_src, &escape_src);
        packed_sum += part;
        part = codebook[(code >> 1) - 0x80];
        part <<= 16;
        code = read_code(record_local, &code_src, &escape_src);
        packed_sum += part;

        word_a = *word_src;
        word_src++;
        part = codebook[code >> 1];
        running_sum += part;
        code = read_code(record_local, &code_src, &escape_src);
        word_a += running_sum;

        part = codebook[code >> 1];
        running_sum += part;
        part = (part << 16) + packed_sum;
        word_a += part;
        out[0] = word_a;

        /* The second word of each pair takes its masked bits from the stream. */
        word_b = *word_src;
        word_src++;
        word_a = (word_a & ~blend_mask) + (word_b & blend_mask);

        code = read_code(record_local, &code_src, &escape_src);
        part = codebook[code >> 1];
        running_sum += part;
        code = read_code(record_local, &code_src, &escape_src);
        word_a += running_sum;

        part = codebook[code >> 1];
        count -= 1u;
        running_sum += part;
        part = (part << 16) + word_a;
        out[1] = part;
        out += 2;
    } while (count != 0u);

    target = record_local[4];

    sh4_set_r(8, (u32)(uintptr_t)codebook);
    sh4_set_r(9, (u32)(uintptr_t)escape_src);
    sh4_set_r(10, (u32)(uintptr_t)code_src);
    sh4_set_r(11, running_sum);
    sh4_set_r(12, packed_sum);
    sh4_set_r(13, (u32)(uintptr_t)word_src);
    sh4_set_r(14, (u32)(uintptr_t)out);

    {
        typedef void (*TailFn)(u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
        TailFn tail = (TailFn)(uintptr_t)target;

        tail(param_1, count, target, blend_mask, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    }
}
