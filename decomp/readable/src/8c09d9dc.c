#include "game.h"

/* Store queues: a store into the 0xe0000000 window also fills its bytes of queue (address bit 5); a pref
 * sends that queue to its RAM block. */
typedef struct { u32 from[2]; u32 marked[2]; u8 bytes[2][32]; } SqQueues;

typedef void (*TailFn)(u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);

static u32 load8s(u32 a) { return (u32)(s32)*(const s8 *)(uintptr_t)a; }
static u32 load16s(u32 a) { return (u32)(s32)*(const s16 *)(uintptr_t)a; }
static u32 load32(u32 a) { return *(const u32 *)(uintptr_t)a; }

/* The RAM address a store-queue address lands on. */
static u32 ram_addr(u32 a) { return (0x8cu << 24) | (a & 0x00ffffe0u); }

static u32 sq_in(u32 a) { return a - 0xe0000000u < 0x04000000u; }

static void sq_held(SqQueues *q, u32 b)
{
    if (sq_in(b)) {
        q->from[(b >> 5) & 1u] = ram_addr(b);
        q->marked[(b >> 5) & 1u] = 0;
    }
}

static void sq_put(SqQueues *q, u32 a, u32 n, u32 v)
{
    u32 i;
    for (i = 0; i < n; i++) {
        if (sq_in(a + i)) {
            q->marked[((a + i) >> 5) & 1u] |= 1u << ((a + i) & 31u);
            q->bytes[((a + i) >> 5) & 1u][(a + i) & 31u] = (u8)(v >> (8u * i));
        }
    }
}

static void sq_start(SqQueues *q, u32 p)
{
    u32 line, a;
    q->from[0] = 0;
    q->from[1] = 0;
    q->marked[0] = 0;
    q->marked[1] = 0;
    line = p & 0xffffffe0u;
    if (sq_in(line)) {
        sq_held(q, line - 0x40u);
        sq_held(q, line - 0x20u);
        /* Mid-line, the bytes below p are the stream's earlier stores into the queue. */
        for (a = line; a < p; a++)
            sq_put(q, a, 1u, *(const u8 *)(uintptr_t)(ram_addr(a) + (a & 31u)));
    }
}

static void sq_store32(SqQueues *q, u32 a, u32 v)
{
    *(u32 *)(uintptr_t)a = v;
    sq_put(q, a, 4u, v);
}

static void sq_pref(SqQueues *q, u32 a)
{
    u8 b[32];
    u32 k, to, from, j;
    if (!sq_in(a))
        return;
    k = (a >> 5) & 1u;
    to = ram_addr(a);
    from = q->from[k] ? q->from[k] : to;
    for (j = 0; j < 32u; j++) {
        if ((q->marked[k] >> j) & 1u)
            b[j] = q->bytes[k][j];
        else if (from != to)
            b[j] = *(const u8 *)(uintptr_t)(from + j);
        else
            b[j] = 0;
    }
    for (j = 0; j < 32u; j++) {
        if (((q->marked[k] >> j) & 1u) || from != to)
            *(u8 *)(uintptr_t)(to + j) = b[j];
    }
    q->from[k] = to;
    q->marked[k] = 0;
}

/* The next code: the byte at *refs (signed) selects a 8-byte record from the table at param_1's first word. */
static u32 next_code(u32 param_1, u32 *refs)
{
    u32 index = load8s(*refs);
    *refs += 1u;
    return load32(param_1) + index * 8u;
}

/* Reads the code byte at *codes and steps past it; when its low bit is set, the code moves to next_code. */
static void take_code(u32 param_1, u32 *codes, u32 *refs)
{
    u32 code = load8s(*codes);
    *codes += 1u;
    if (code & 1u)
        *codes = next_code(param_1, refs);
}

/* Decodes the packed code run of the record at param_1 + 4 into 16-byte output rows (through the store queue),
 * then tail-calls the handler stored at param_1 + 16. */
void Lib_DecodeRun3(u32 block, s32 entry_key)
{
    SqQueues sq;
    u32 record, count, table, key, found, prev_byte, link, mask;
    u32 lut, refs, codes, out, words, sum_a, sum_b;
    u32 value, index, entry, word_a, word_b, word_s, done;
    s8 spill_lo, spill_hi;
    TailFn tail;

    sq_start(&sq, sh4_r(14));
    key = (u32)entry_key;
    lut = sh4_r(8);
    refs = sh4_r(9);
    codes = sh4_r(10);
    sum_a = sh4_r(11);
    sum_b = sh4_r(12);
    words = sh4_r(13);
    out = sh4_r(14);

    record = load32(block + 4u);
    count = load8s(record + 2u) & 0xffu;
    link = load16s(record);
    table = load32(block + 8u);
    if (link & 1u)
        words = out + load32(record + 4u);

    prev_byte = 0;
    do {
        count += prev_byte & 0xffu;
        link = load16s(record + 8u);
        found = load32((u32)((s32)link >> 1) + table);
        record += 8u;
        if (link & 1u)
            break;
        prev_byte = load8s(record + 2u);
    } while (key == found);

    sq_store32(&sq, block + 4u, record);
    sq_store32(&sq, block + 16u, found);
    mask = 0x00ff00ffu;
    count = (u32)((s32)count >> 1);

    for (;;) {
        value = load8s(codes);
        sq_pref(&sq, out);
        take_code(block, &codes, &refs);
        value = (u32)((s32)value >> 1);
        index = (u32)(s32)(s8)value;

        value = load8s(codes);
        index = (index - 128u) << 2;
        value = (u32)((s32)value >> 1);
        sum_b += load32(lut + index);
        take_code(block, &codes, &refs);
        index = (u32)(s32)(s8)value;

        value = load8s(codes);
        index = (index - 128u) << 2;
        entry = load32(lut + index);
        value = (u32)((s32)value >> 1);
        take_code(block, &codes, &refs);
        sum_b += entry << 16;
        index = (u32)(s32)(s8)value;

        index <<= 2;
        word_a = load32(words);
        words += 4u;
        entry = load32(lut + index);
        sum_a += entry;
        value = load8s(codes);
        spill_lo = (s8)((s32)value >> 1);
        take_code(block, &codes, &refs);
        word_a += sum_a;

        entry = load32(lut + ((u32)(s32)spill_lo << 2));
        sum_a += entry;
        word_a += (entry << 16) + sum_b;
        sq_store32(&sq, out, word_a);
        word_a &= mask;
        word_b = load32(words) & 0xff00ff00u;
        value = load8s(codes);
        word_a += word_b;
        spill_lo = (s8)((s32)value >> 1);
        take_code(block, &codes, &refs);
        words += 4u;

        entry = load32(lut + ((u32)(s32)spill_lo << 2));
        sum_a += entry;
        value = load8s(codes);
        spill_lo = (s8)((s32)value >> 1);
        take_code(block, &codes, &refs);
        word_a += sum_a;

        entry = load32(lut + ((u32)(s32)spill_lo << 2));
        sum_a += entry;
        word_s = (entry << 16) + word_a;
        word_a &= mask;
        sq_store32(&sq, out + 4u, word_s);
        word_b = load32(words) & 0xff00ff00u;
        value = load8s(codes);
        word_a += word_b;
        spill_lo = (s8)((s32)value >> 1);
        take_code(block, &codes, &refs);
        words += 4u;

        entry = load32(lut + ((u32)(s32)spill_lo << 2));
        sum_a += entry;
        value = load8s(codes);
        spill_lo = (s8)((s32)value >> 1);
        take_code(block, &codes, &refs);
        word_a += sum_a;

        entry = load32(lut + ((u32)(s32)spill_lo << 2));
        sum_a += entry;
        word_s = (entry << 16) + word_a;
        word_a &= mask;
        sq_store32(&sq, out + 8u, word_s);
        word_b = load32(words) & 0xff00ff00u;
        value = load8s(codes);
        word_a += word_b;
        spill_lo = (s8)((s32)value >> 1);
        take_code(block, &codes, &refs);
        words += 4u;

        entry = load32(lut + ((u32)(s32)spill_lo << 2));
        sum_a += entry;
        value = load8s(codes);
        spill_hi = (s8)((s32)value >> 1);
        take_code(block, &codes, &refs);
        word_a += sum_a;

        entry = load32(lut + ((u32)(s32)spill_hi << 2));
        count -= 1u;
        done = count == 0u;
        sum_a += entry;
        word_s = (entry << 16) + word_a;
        sq_store32(&sq, out + 12u, word_s);
        out += 16u;
        if (done)
            break;
    }

    tail = (TailFn)(uintptr_t)load32(block + 16u);
    sh4_set_r(9, refs);
    sh4_set_r(10, codes);
    sh4_set_r(11, sum_a);
    sh4_set_r(12, sum_b);
    sh4_set_r(13, words);
    sh4_set_r(14, out);
    tail(block, count, (u32)(uintptr_t)tail, mask, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    return;
}
