#include "game.h"

/* Calling convention of the record's handler: four integer words, then eight float registers (all zero). */
typedef void (*RecordHandlerFn)(u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);

/* sign-extend the low byte */
static u32 sx8(u32 v)
{
    v &= 0xffu;
    return (v & 0x80u) ? (v | 0xffffff00u) : v;
}

/* sign-extend the low halfword */
static u32 sx16(u32 v)
{
    v &= 0xffffu;
    return (v & 0x8000u) ? (v | 0xffff0000u) : v;
}

/* arithmetic shift right by 1 */
static u32 sar1(u32 v)
{
    return (v >> 1) | (v & 0x80000000u);
}

static u32 peek8(u32 addr)
{
    return *(u8 *)(uintptr_t)addr;
}

static u32 peek16(u32 addr)
{
    return *(u16 *)(uintptr_t)addr;
}

static u32 peek32(u32 addr)
{
    return *(u32 *)(uintptr_t)addr;
}

static void poke32(u32 addr, u32 value)
{
    *(u32 *)(uintptr_t)addr = value;
}

/* The entry selected by a signed byte of the selector stream: 8-byte entries from the record's base. */
static u32 selected_entry(u32 rec, u32 sel)
{
    return peek32(rec) + (sx8(peek8(sel)) << 3);
}

/* Walks the 8-byte entries of the record's list from its cursor until one has the flag bit or a
 * different key, then writes the cursor and the found word back to the record. Then it emits
 * 8-byte output words, one per count from the entry bytes, and tail-calls the handler stored
 * in the record. */
void Lib_DecodeRecord(u32 record, s32 key)
{
    u32 rec = record;
    u32 key_local = (u32)key;
    u32 table = sh4_r(8);
    u32 sel = sh4_r(9);
    u32 code = sh4_r(10);
    u32 acc_a = sh4_r(11);
    u32 acc_b = sh4_r(12);
    u32 words_in = sh4_r(13);
    u32 out = sh4_r(14);
    u32 mask = 0x00ffffffu;
    u32 cursor;
    u32 table3;
    u32 half;
    u32 count;
    u32 pending;
    u32 found;
    u32 sym;
    u32 idx1;
    u32 idx2;
    u32 idx3;
    u32 word;
    u32 value;
    u32 target;

    cursor = peek32(rec + 4u);
    count = peek8(cursor + 2u);
    half = sx16(peek16(cursor));
    table3 = peek32(rec + 8u);
    if ((half & 1u) != 0u) {
        words_in = out + peek32(cursor + 4u);
    }

    /* Walk entries while their flag bit is clear and they match the key. */
    pending = 0u;
    for (;;) {
        count += pending;
        cursor += 8u;
        half = sx16(peek16(cursor));
        found = peek32(table3 + sar1(half));
        if ((half & 1u) != 0u) {
            break;
        }
        if (found != key_local) {
            break;
        }
        pending = peek8(cursor + 2u);
    }
    poke32(rec + 4u, cursor);
    poke32(rec + 0x10u, found);

    /* Emit one output word (written twice) per count. */
    do {
        sym = sx8(peek8(code));
        code += 1u;
        idx1 = sar1(sym) - 0x80u;
        if ((sym & 1u) != 0u) {
            code = selected_entry(rec, sel);
            sel += 1u;
        }

        sym = sx8(peek8(code));
        code += 1u;
        idx2 = sar1(sym) - 0x80u;
        acc_b += peek32(table + (idx1 << 2));
        if ((sym & 1u) != 0u) {
            code = selected_entry(rec, sel);
            sel += 1u;
        }

        acc_b += peek32(table + (idx2 << 2)) << 16;
        sym = sx8(peek8(code));
        code += 1u;
        word = peek32(words_in) & mask;
        idx3 = sar1(sym);
        if ((sym & 1u) != 0u) {
            code = selected_entry(rec, sel);
            sel += 1u;
        }

        acc_a += peek32(table + (idx3 << 2));
        value = acc_b + acc_a + word + ((word << 16) & 0xff000000u);
        poke32(out, value);
        poke32(out + 4u, value);
        out += 8u;
        words_in += 8u;
    } while (--count != 0u);

    target = peek32(rec + 0x10u);

    sh4_set_r(8, table);
    sh4_set_r(9, sel);
    sh4_set_r(10, code);
    sh4_set_r(11, acc_a);
    sh4_set_r(12, acc_b);
    sh4_set_r(13, words_in);
    sh4_set_r(14, out);

    ((RecordHandlerFn)(uintptr_t)target)(rec, count, target, mask, 0.0f, 0.0f, 0.0f, 0.0f,
                                         0.0f, 0.0f, 0.0f, 0.0f);
}
