#include "game.h"

/* A pref of the store-queue block holding addr sends that 32-byte block to memory. Words this call has not
 * stored yet (outside [first, addr)) take the block sent 0x40 bytes earlier. */
static void sq_pref_flush(u32 addr, u32 first)
{
    u32 block;
    u32 offset;
    u32 word;

    if ((addr & 0xfc000000u) != 0xe0000000u) {
        return;
    }
    block = addr & 0xffffffe0u;
    for (offset = 0u; offset < 32u; offset += 4u) {
        word = block + offset;
        if ((word < first) || (word >= addr)) {
            *(u32 *)(uintptr_t)word = *(u32 *)(uintptr_t)(word - 0x40u);
        }
    }
}

/* Scans a list of 8-byte records from params[1]: records whose table entry equals param_2 are skipped and
 * their +2 counts added up; the first other record gives the handler (params[4]). Then count pairs of output
 * words are written, each a running sum of table deltas and input words. Each op byte has bit 0 set to take
 * its next record from the record-select stream; its upper bits index the delta table. The handler is
 * tail-called with the block, the remaining count and the last record pointer. */
void fn_8c09d080(u32 param_1, s32 param_2)
{
    typedef void (*RecordHandler)(u32 block, u32 count, u32 handler, u32 cursor);
    u32 *params;
    u32 key;
    u32 *deltas;
    u32 *scan_table;
    u8 *record;
    s16 header;
    u32 previous;
    u32 count;
    u32 entry;
    u32 *in_words;
    u8 *select;
    u8 *op_ptr;
    u32 *out;
    u32 out_start;
    u32 running;
    u32 tail_ptr;
    u32 handler;
    s32 op_a;
    s32 op_b;
    u32 in_a;
    u32 in_b;
    u32 delta_a;
    u32 delta_b;

    params = (u32 *)(uintptr_t)param_1;
    key = (u32)param_2;
    deltas = (u32 *)(uintptr_t)sh4_r(8);
    select = (u8 *)(uintptr_t)sh4_r(9);
    op_ptr = (u8 *)(uintptr_t)sh4_r(10);
    running = sh4_r(11);
    in_words = (u32 *)(uintptr_t)sh4_r(13);
    out = (u32 *)(uintptr_t)sh4_r(14);
    out_start = (u32)(uintptr_t)out;

    record = (u8 *)(uintptr_t)params[1];
    count = record[2];
    header = *(s16 *)record;
    scan_table = (u32 *)(uintptr_t)params[2];
    if ((header & 1) != 0) {
        in_words = (u32 *)((u8 *)out + *(u32 *)(record + 4));
    }

    previous = 0u;
    for (;;) {
        count += previous;
        record += 8;
        header = *(s16 *)record;
        entry = *(u32 *)((u8 *)scan_table + (header >> 1));
        if (((header & 1) != 0) || (entry != key)) {
            break;
        }
        previous = record[2];
    }
    params[1] = (u32)(uintptr_t)record;
    params[4] = entry;
    tail_ptr = (u32)(uintptr_t)record;

    do {
        op_a = (s8)*op_ptr;
        op_ptr++;
        sq_pref_flush((u32)(uintptr_t)out, out_start);
        in_a = *in_words;
        in_words++;
        if ((op_a & 1) != 0) {
            op_ptr = (u8 *)(uintptr_t)params[0] + 8 * (s8)*select;
            select++;
        }
        delta_a = deltas[op_a >> 1];
        in_a += running;
        op_b = (s8)*op_ptr;
        op_ptr++;
        in_a += delta_a;
        running += delta_a;
        out[0] = in_a;
        if ((op_b & 1) != 0) {
            tail_ptr = params[0];
            op_ptr = (u8 *)(uintptr_t)tail_ptr + 8 * (s8)*select;
            select++;
        }
        in_b = *in_words;
        in_words++;
        count--;
        delta_b = deltas[op_b >> 1];
        running += delta_b;
        in_b += running;
        out[1] = in_b;
        out += 2;
    } while (count != 0u);

    sh4_set_r(12, 0u);
    handler = params[4];
    sh4_set_r(8, (u32)(uintptr_t)deltas);
    sh4_set_r(9, (u32)(uintptr_t)select);
    sh4_set_r(10, (u32)(uintptr_t)op_ptr);
    sh4_set_r(11, running);
    sh4_set_r(13, (u32)(uintptr_t)in_words);
    sh4_set_r(14, (u32)(uintptr_t)out);
    ((RecordHandler)(uintptr_t)handler)(param_1, count, handler, tail_ptr);
}
