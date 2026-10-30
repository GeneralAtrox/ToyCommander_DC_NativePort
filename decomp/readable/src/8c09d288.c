#include "game.h"

/* Callee taking the four integer argument registers and the eight float argument registers. */
typedef void (*ChainFn)(u32 a0, u32 a1, u32 a2, u32 a3,
                        f32 f4, f32 f5, f32 f6, f32 f7,
                        f32 f8, f32 f9, f32 f10, f32 f11);

static u32 load_u32(u32 addr)
{
    return *(const u32 *)(uintptr_t)addr;
}

static u32 load_u8(u32 addr)
{
    return (u32)*(const u8 *)(uintptr_t)addr;
}

static s32 load_s8(u32 addr)
{
    return (s32)*(const s8 *)(uintptr_t)addr;
}

static s32 load_s16(u32 addr)
{
    return (s32)*(const s16 *)(uintptr_t)addr;
}

static void store_u32(u32 addr, u32 value)
{
    *(u32 *)(uintptr_t)addr = value;
}

/* Table entry at index (in words) of the table at lut. */
static u32 lut_word(u32 lut, s32 index)
{
    return load_u32(lut + (u32)index * 4u);
}

/* Next byte of the code stream, sign-extended. */
static s32 next_code(u32 *code)
{
    s32 value = load_s8(*code);

    *code = *code + 1u;
    return value;
}

/* A code byte with bit 0 set jumps the code stream to the entry (8 bytes each, from the
 * base word at ctx + 0) named by the next byte of the jump stream. */
static void follow_flag(s32 code_byte, u32 *code, u32 *jump, u32 ctx)
{
    s32 entry;

    if ((code_byte & 1) == 0) {
        return;
    }
    entry = load_s8(*jump);
    *jump = *jump + 1u;
    *code = load_u32(ctx) + ((u32)entry << 3);
}

/* pref: sends the store-queue block containing addr; the words not yet written
 * by the caller keep the block sent 0x40 bytes earlier. */
static void sq_pref(u32 addr)
{
    u32 block = addr & 0xffffffe0u;
    u32 k = (addr - block) >> 2;

    if ((addr & 0xfc000000u) != 0xe0000000u) {
        return;
    }
    for (; k < 8u; k = k + 1u) {
        store_u32(block + 4u * k, load_u32(block - 0x40u + 4u * k));
    }
}

/* Walks the chain of records from ctx + 4 to the first one that does not match
 * wanted, stores the record and its table value back into ctx, then decodes
 * count blocks of eight packed table lookups into the output words and tail-calls
 * the function whose address the table value gives. */
void fn_8c09d288(u32 param_1, s32 param_2)
{
    u32 ctx = param_1;
    u32 wanted = (u32)param_2;
    u32 lut = sh4_r(8);
    u32 jump = sh4_r(9);
    u32 code = sh4_r(10);
    u32 odd_sum = sh4_r(11);
    u32 even_sum = sh4_r(12);
    u32 words = sh4_r(13);
    u32 out = sh4_r(14);
    u32 table = load_u32(ctx + 8u);
    u32 record = load_u32(ctx + 4u);
    u32 count = load_u8(record + 2u);
    s32 header = load_s16(record);
    u32 table_value = 0u;
    u32 partial = 0u;
    u32 last_sum = 0u;
    u32 target;
    ChainFn callee;

    if ((header & 1) != 0) {
        words = out + load_u32(record + 4u);
    }

    for (;;) {
        s32 next_header;

        record = record + 8u;
        next_header = load_s16(record);
        table_value = load_u32(table + (u32)(next_header >> 1));
        if ((next_header & 1) != 0 || table_value != wanted) {
            break;
        }
        count = count + load_u8(record + 2u);
    }
    store_u32(ctx + 4u, record);
    store_u32(ctx + 0x10u, table_value);

    do {
        s32 code_byte;
        s32 index_b;
        s32 index_c;
        s32 index_d;
        s32 index_e;
        s32 index_f;
        s32 index_g;
        s32 index_h;
        u32 word_in;
        u32 lut_value;

        /* first pair of lookups; a sends the store-queue block first */
        code_byte = next_code(&code);
        sq_pref(out);
        follow_flag(code_byte, &code, &jump, ctx);
        even_sum = even_sum + lut_word(lut, (code_byte >> 1) - 0x80);

        code_byte = next_code(&code);
        follow_flag(code_byte, &code, &jump, ctx);
        index_b = (code_byte >> 1) - 0x80;

        code_byte = next_code(&code);
        even_sum = even_sum + (lut_word(lut, index_b) << 16);
        follow_flag(code_byte, &code, &jump, ctx);
        index_c = code_byte >> 1;

        word_in = load_u32(words);
        words = words + 4u;
        odd_sum = odd_sum + lut_word(lut, index_c);
        partial = word_in + odd_sum;

        code_byte = next_code(&code);
        follow_flag(code_byte, &code, &jump, ctx);
        index_d = code_byte >> 1;

        lut_value = lut_word(lut, index_d);
        odd_sum = odd_sum + lut_value;
        code_byte = next_code(&code);
        store_u32(out, (lut_value << 16) + even_sum + partial);
        follow_flag(code_byte, &code, &jump, ctx);
        index_e = (code_byte >> 1) - 0x80;

        even_sum = even_sum + lut_word(lut, index_e);
        code_byte = next_code(&code);
        follow_flag(code_byte, &code, &jump, ctx);
        index_f = (code_byte >> 1) - 0x80;

        even_sum = even_sum + (lut_word(lut, index_f) << 16);
        code_byte = next_code(&code);
        follow_flag(code_byte, &code, &jump, ctx);
        index_g = code_byte >> 1;

        word_in = load_u32(words);
        words = words + 4u;
        odd_sum = odd_sum + lut_word(lut, index_g);
        code_byte = next_code(&code);
        last_sum = word_in + odd_sum;
        follow_flag(code_byte, &code, &jump, ctx);
        index_h = code_byte >> 1;

        lut_value = lut_word(lut, index_h);
        odd_sum = odd_sum + lut_value;
        store_u32(out + 4u, (lut_value << 16) + even_sum + last_sum);
        out = out + 8u;
        count = count - 1u;
    } while (count != 0u);

    target = load_u32(ctx + 0x10u);
    sh4_set_r(8, lut);
    sh4_set_r(9, jump);
    sh4_set_r(10, code);
    sh4_set_r(11, odd_sum);
    sh4_set_r(12, even_sum);
    sh4_set_r(13, words);
    sh4_set_r(14, out);

    callee = (ChainFn)(uintptr_t)target;
    callee(ctx, count, target, last_sum, 0.0f, 0.0f, 0.0f, 0.0f,
           0.0f, 0.0f, 0.0f, 0.0f);
}
