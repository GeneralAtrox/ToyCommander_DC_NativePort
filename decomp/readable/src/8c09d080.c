#include "game.h"

/* One 8-byte record of a pref-flush stream. */
typedef struct PrefFlushRecord {
    s16 code;                /* 0x00: bit 0 = start a new source block; code >> 1 = byte offset into handlers */
    u8 count;                /* 0x02: number of word pairs */
    u8 unknown_03;
    u32 src_offset;          /* 0x04: byte offset of the source words from the destination */
} PrefFlushRecord;

typedef struct PrefFlushStream {
    u8 *base;                /* 0x00: code blocks, 8 bytes each */
    PrefFlushRecord *rec;    /* 0x04: current record */
    const u8 *handlers;      /* 0x08: handler table, indexed by byte offset */
    u32 unknown_0c;
    u32 handler;             /* 0x10: handler of the next record */
} PrefFlushStream;

typedef void (*PrefFlushFn)(PrefFlushStream *stream, u32 count, u32 handler, u32 last);

/* pref on a store-queue address: the 32-byte block holding dst is sent to memory. Words of that block
 * not stored to yet (outside [start, dst)) still hold the block sent 0x40 bytes earlier. */
static void sq_pref(u32 *dst, const u32 *start)
{
    uintptr_t addr = (uintptr_t)dst;
    u32 *line;
    u32 i;

    if ((addr & 0xfc000000u) != 0xe0000000u) {
        return;
    }
    line = (u32 *)(addr & ~(uintptr_t)0x1f);
    for (i = 0; i < 8; i++) {
        u32 *word = line + i;
        if (word < start || word >= dst) {
            *word = word[-16];
        }
    }
}

/* Merges the following records that use the same handler as `first`, then writes count pairs of words
 * (source word + running sum of deltas) to the store queue at r14, and tail-calls the next handler. */
void Sq_PrefFlush(u32 addr, u32 first)
{
    PrefFlushStream *stream = (PrefFlushStream *)(uintptr_t)addr;
    const u32 *deltas = (const u32 *)(uintptr_t)sh4_r(8);
    const s8 *jumps = (const s8 *)(uintptr_t)sh4_r(9);
    const s8 *codes = (const s8 *)(uintptr_t)sh4_r(10);
    u32 acc = sh4_r(11);
    const u32 *src = (const u32 *)(uintptr_t)sh4_r(13);
    u32 *dst = (u32 *)(uintptr_t)sh4_r(14);
    const u32 *dst_start = dst;
    PrefFlushRecord *rec;
    u32 handler;
    u32 count;
    u32 last;
    s32 code;
    u32 value;

    rec = stream->rec;
    count = rec->count;
    if (rec->code & 1) {
        src = (const u32 *)((const u8 *)dst + rec->src_offset);
    }
    for (;;) {
        rec++;
        handler = *(const u32 *)(stream->handlers + (rec->code >> 1));
        if ((rec->code & 1) || handler != first) {
            break;
        }
        count += rec->count;
    }
    stream->rec = rec;
    stream->handler = handler;
    last = (u32)(uintptr_t)rec;

    do {
        code = *codes++;
        sq_pref(dst, dst_start);
        value = *src++;
        if (code & 1) {
            codes = (const s8 *)(stream->base + *jumps++ * 8);
        }
        acc += deltas[code >> 1];
        code = *codes++;
        dst[0] = value + acc;

        if (code & 1) {
            u8 *base = stream->base;
            codes = (const s8 *)(base + *jumps++ * 8);
            last = (u32)(uintptr_t)base;
        }
        value = *src++;
        count--;
        acc += deltas[code >> 1];
        dst[1] = value + acc;
        dst += 2;
    } while (count != 0);

    sh4_set_r(12, 0);
    sh4_set_r(8, (u32)(uintptr_t)deltas);
    sh4_set_r(9, (u32)(uintptr_t)jumps);
    sh4_set_r(10, (u32)(uintptr_t)codes);
    sh4_set_r(11, acc);
    sh4_set_r(13, (u32)(uintptr_t)src);
    sh4_set_r(14, (u32)(uintptr_t)dst);
    ((PrefFlushFn)(uintptr_t)stream->handler)(stream, count, stream->handler, last);
}
