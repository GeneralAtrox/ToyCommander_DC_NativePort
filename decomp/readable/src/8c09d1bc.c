#include "game.h"

static u32 dec_read_u32(u32 addr)
{
    return *(const u32 *)(uintptr_t)addr;
}

static u32 dec_read_u8(u32 addr)
{
    return (u32)*(const u8 *)(uintptr_t)addr;
}

static s32 dec_read_s8(u32 addr)
{
    return (s32)*(const s8 *)(uintptr_t)addr;
}

static s32 dec_read_s16(u32 addr)
{
    return (s32)*(const s16 *)(uintptr_t)addr;
}

static void dec_write_u32(u32 addr, u32 value)
{
    *(u32 *)(uintptr_t)addr = value;
}

/* The first prefetch of a store-queue line sends the queue's stale buffer, which still holds the line sent 0x40
 * bytes earlier: copy that over the line, from the current output word to the line's end. */
static void copy_queue_block(u32 start, u32 end)
{
    u32 addr;

    for (addr = start; addr < end; addr += 4u) {
        dec_write_u32(addr, dec_read_u32(addr - 0x40u));
    }
}

/* One signed word of a 32-bit lookup table, indexed in words. */
static u32 table_word(u32 table, s32 slot)
{
    return dec_read_u32(table + (u32)(slot * 4));
}

/* Reads the next signed byte of the stream and advances it. */
static s32 next_byte(u32 *stream)
{
    s32 value = dec_read_s8(*stream);

    *stream += 1u;
    return value;
}

/* Moves the stream to the 8-byte entry that the next selector byte names. */
static void select_entry(u32 ctl, u32 *stream, u32 *selector)
{
    *stream = dec_read_u32(ctl) + 8u * (u32)dec_read_s8(*selector);
    *selector += 1u;
}

/* Walks the record chain for the first record that stops the search, then decodes the packed stream into 8-byte
 * output words, and finally calls the function whose address the search stopped on. */
void Gfx_DecodeVertices(u32 control_block, s32 search_key)
{
    u32 ctl = control_block;
    u32 lut = sh4_r(8);
    u32 selector = sh4_r(9);
    u32 stream = sh4_r(10);
    u32 sum_b = sh4_r(11);
    u32 sum_a = sh4_r(12);
    u32 values = sh4_r(13);
    u32 out = sh4_r(14);
    u32 record = dec_read_u32(ctl + 0x04u);
    u32 count = dec_read_u8(record + 2u);
    u32 search_table = dec_read_u32(ctl + 0x08u);
    u32 prev_count = 0u;
    u32 value = 0u;
    u32 sq_last = 0xffffffffu;
    u32 lane_pair = 0u;
    void (*call_target)(u32, u32, u32, u32);

    if ((dec_read_s16(record) & 1) != 0) {
        values = out + dec_read_u32(record + 4u);
    }

    for (;;) {
        s32 next_flags;

        count += prev_count;
        record += 8u;
        next_flags = dec_read_s16(record);
        value = dec_read_u32(search_table + (u32)(next_flags >> 1));
        if ((next_flags & 1) != 0 || value != (u32)search_key) {
            break;
        }
        prev_count = dec_read_u8(record + 2u);
    }
    dec_write_u32(ctl + 0x04u, record);
    dec_write_u32(ctl + 0x10u, value);

    do {
        s32 a;
        s32 b;
        s32 c;
        s32 e;
        u32 v1;
        u32 v2;
        u32 packed;
        u32 out0;
        u32 out1;

        a = next_byte(&stream);
        if ((out & 0xfc000000u) == 0xe0000000u) {
            u32 block = out & 0xffffffe0u;

            if (block != sq_last) {
                copy_queue_block(out, block + 32u);
                sq_last = block;
            }
        }
        if ((a & 1) != 0) {
            select_entry(ctl, &stream, &selector);
        }
        b = next_byte(&stream);
        sum_a += table_word(lut, (a >> 1) - 128);

        if ((b & 1) != 0) {
            select_entry(ctl, &stream, &selector);
        }
        c = next_byte(&stream);
        sum_a += table_word(lut, (b >> 1) - 128) << 16;

        v1 = dec_read_u32(values);
        values += 4u;
        sum_b += table_word(lut, c >> 1);

        if ((c & 1) != 0) {
            select_entry(ctl, &stream, &selector);
        }
        e = next_byte(&stream);

        packed = (v1 & 0x00ffffffu) + ((v1 & 0x0000ff00u) << 16);
        out0 = packed + sum_a + sum_b;
        v2 = dec_read_u32(values);
        values += 4u;
        dec_write_u32(out, out0);

        if ((e & 1) != 0) {
            select_entry(ctl, &stream, &selector);
        }
        sum_b += table_word(lut, e >> 1);

        lane_pair = v2 & 0x0000ff00u;
        lane_pair = lane_pair + (lane_pair << 16);
        out1 = (out0 & 0x00ff00ffu) + lane_pair + sum_b;
        dec_write_u32(out + 4u, out1);
        out += 8u;

        count -= 1u;
    } while (count != 0u);

    sh4_set_r(8, lut);
    sh4_set_r(9, selector);
    sh4_set_r(10, stream);
    sh4_set_r(11, sum_b);
    sh4_set_r(12, sum_a);
    sh4_set_r(13, values);
    sh4_set_r(14, out);
    call_target = (void (*)(u32, u32, u32, u32))(uintptr_t)dec_read_u32(ctl + 0x10u);
    call_target(control_block, count, dec_read_u32(ctl + 0x10u), lane_pair);
}
