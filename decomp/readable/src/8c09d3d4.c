#include "game.h"

static s32 load_s8(u32 addr)
{
    return (s32)*(s8 *)(uintptr_t)addr;
}

static s32 load_s16(u32 addr)
{
    return (s32)*(s16 *)(uintptr_t)addr;
}

static u32 load_u32(u32 addr)
{
    return *(u32 *)(uintptr_t)addr;
}

static void store_u32(u32 addr, u32 value)
{
    *(u32 *)(uintptr_t)addr = value;
}

/* Prefetch of a store-queue slot: the words not yet written since the last send still hold the block
 * sent 0x40 bytes earlier, so the prefetch sends that copy. */
static void sq_pref(u32 addr)
{
    u32 x;
    u32 end;
    if ((addr & 0xfc000000u) != 0xe0000000u) {
        return;
    }
    end = (addr & 0xffffffe0u) + 0x20u;
    for (x = addr; x < end; x += 4u) {
        store_u32(x, load_u32(x - 0x40u));
    }
}

/* Table offset of a code byte: its bits 1.. scaled to a word index. */
static u32 table_offset(s32 code)
{
    return (u32)(code >> 1) << 2;
}

/* The code stream a set bit selects: the sign-extended byte at *index_ptr picks an 8-byte entry from the
 * table at param_1[0]. */
static u32 next_code_stream(u32 param_1, u32 *index_ptr)
{
    s32 index = load_s8(*index_ptr);
    *index_ptr += 1u;
    return load_u32(param_1) + ((u32)index << 3);
}

/* Calls the callee with four integer arguments and zero float arguments. */
static void call_callee(u32 callee, u32 arg0, u32 arg1, u32 arg2, u32 arg3)
{
    ((void (*)(u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32))(uintptr_t)callee)(
        arg0, arg1, arg2, arg3,
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
}

/* Decodes a run of output words: each step reads one code byte from the code stream, takes its bit to pick
 * the next code stream, and adds a table entry to the running sum. */
void Lib_UnpackDeltaRun(u32 decoder, s32 key)
{
    u32 table = sh4_r(8);
    u32 index_stream = sh4_r(9);
    u32 code_stream = sh4_r(10);
    u32 sum = sh4_r(11);
    u32 delta_ptr = sh4_r(13);
    u32 out = sh4_r(14);
    u32 key_local = (u32)key;
    u32 record;
    u32 count;
    u32 table2;
    u32 pending = 0u;
    u32 value = 0u;
    s32 entry;
    s32 code;
    u32 base_value;
    u32 hi;
    u32 packed;
    u32 next_delta;
    u32 low;
    u32 table_value;
    u32 callee;

    record = load_u32(decoder + 4u);
    count = (u32)load_s8(record + 2u) & 0xffu;
    table2 = load_u32(decoder + 8u);
    if ((load_s16(record) & 1) != 0) {
        delta_ptr = out + load_u32(record + 4u);
    }

    /* Find the first record that is flagged or whose table entry differs from the key. */
    for (;;) {
        count += pending;
        record += 8u;
        entry = load_s16(record);
        value = load_u32(table2 + (u32)(entry >> 1));
        if ((entry & 1) != 0 || value != key_local) {
            break;
        }
        pending = (u32)load_s8(record + 2u) & 0xffu;
    }
    store_u32(decoder + 4u, record);
    store_u32(decoder + 0x10u, value);

    do {
        /* Step 1. */
        code = load_s8(code_stream);
        code_stream += 1u;
        sq_pref(out);
        base_value = load_u32(delta_ptr);
        delta_ptr += 4u;
        if ((code & 1) != 0) {
            code_stream = next_code_stream(decoder, &index_stream);
        }
        sum += load_u32(table + table_offset(code));

        /* Step 2. */
        code = load_s8(code_stream);
        code_stream += 1u;
        base_value += sum;
        if ((code & 1) != 0) {
            code_stream = next_code_stream(decoder, &index_stream);
        }
        hi = load_u32(table + table_offset(code));
        sum += hi;

        /* Step 3. */
        code = load_s8(code_stream);
        code_stream += 1u;
        packed = (hi << 16) + base_value;
        store_u32(out, packed);
        if ((code & 1) != 0) {
            code_stream = next_code_stream(decoder, &index_stream);
        }
        sum += load_u32(table + table_offset(code));
        next_delta = load_u32(delta_ptr);
        delta_ptr += 4u;

        /* Step 4. */
        code = load_s8(code_stream);
        code_stream += 1u;
        low = next_delta + sum;
        if ((code & 1) != 0) {
            code_stream = next_code_stream(decoder, &index_stream);
        }
        table_value = load_u32(table + table_offset(code));
        count -= 1u;
        sum += table_value;
        store_u32(out + 4u, (table_value << 16) + low);
        out += 8u;
    } while (count != 0u);

    sh4_set_r(8, table);
    sh4_set_r(9, index_stream);
    sh4_set_r(10, code_stream);
    sh4_set_r(11, sum);
    sh4_set_r(12, 0u);
    sh4_set_r(13, delta_ptr);
    sh4_set_r(14, out);

    callee = load_u32(decoder + 0x10u);
    call_callee(callee, decoder, count, callee, low);
}
