#include "game.h"

/* The run decoder's tail: the next decoder, called with the block, a zero count, itself and the colour mask. */
typedef void (*RunDecodeFn)(u32 block, u32 count, u32 self, u32 mask,
                            f32 f4, f32 f5, f32 f6, f32 f7, f32 f8, f32 f9, f32 f10, f32 f11);

/* The code stream: each byte is (value << 1) | jump; a jump continues the stream at a record
 * of the block's code table chosen by the next index byte. */
typedef struct CodeStream {
    const s8 *codes;
    const s8 *indices;
    const u32 *block;   /* word 0: the code table (read at each jump) */
} CodeStream;

/* The SH-4 store queues, for an output pointer in the store-queue window: a pref sends a queue to its
 * 32-byte block, the bytes not stored since coming from the block the queue held before. */
typedef struct StoreQueues {
    u8 *held[2];
    u32 written[2];
    u8 bytes[2][32];
} StoreQueues;

static int sq_in_window(const void *p)
{
    return (u32)(uintptr_t)p - 0xe0000000u < 0x04000000u;
}

static u32 sq_index(const u8 *p)
{
    return ((u32)(uintptr_t)p >> 5) & 1u;
}

static u8 *sq_block(u8 *p)
{
    return p - ((u32)(uintptr_t)p & 31u);
}

static void sq_start(StoreQueues *q, u8 *out)
{
    u8 *block = sq_block(out);
    q->held[0] = NULL;
    q->held[1] = NULL;
    q->written[0] = 0;
    q->written[1] = 0;
    if (!sq_in_window(block))
        return;
    if (sq_in_window(block - 0x40)) {
        q->held[sq_index(block - 0x40)] = block - 0x40;
    }
    if (sq_in_window(block - 0x20)) {
        q->held[sq_index(block - 0x20)] = block - 0x20;
    }
}

static void sq_store(StoreQueues *q, u32 *dst, u32 value)
{
    u32 i;
    u8 *p = (u8 *)dst;
    *dst = value;
    for (i = 0; i < 4; i++) {
        if (sq_in_window(p + i)) {
            u32 k = sq_index(p + i);
            u32 slot = (u32)(uintptr_t)(p + i) & 31u;
            q->written[k] |= 1u << slot;
            q->bytes[k][slot] = (u8)(value >> (8 * i));
        }
    }
}

static void sq_pref(StoreQueues *q, u8 *p)
{
    u32 k;
    u32 j;
    u8 *block;
    u8 *from;
    if (!sq_in_window(p))
        return;
    k = sq_index(p);
    block = sq_block(p);
    from = q->held[k] ? q->held[k] : block;
    if (from != block) {
        u8 data[32];
        for (j = 0; j < 32; j++)
            data[j] = ((q->written[k] >> j) & 1u) ? q->bytes[k][j] : from[j];
        for (j = 0; j < 32; j++)
            block[j] = data[j];
    }
    q->held[k] = block;
    q->written[k] = 0;
}

static s32 read_code(CodeStream *s)
{
    s8 code = *s->codes++;
    if (code & 1) {
        const u8 *table = (const u8 *)(uintptr_t)*s->block;
        s->codes = (const s8 *)(table + *s->indices++ * 8);
    }
    return code >> 1;
}

/* Decodes a run of packed vertices: positions as delta codes (r10/r9 streams, r8 delta table), colours from
 * r13, written four words at a time to r14; then tail-calls the next decoder. */
void Lib_DecodeRun3(u32 block, s32 entry_key)
{
    u8 *blk = (u8 *)(uintptr_t)block;
    const s32 *deltas = (const s32 *)(uintptr_t)sh4_r(8);
    CodeStream stream;
    u32 accum_y = sh4_r(11);
    u32 accum_xz = sh4_r(12);
    const u32 *colors = (const u32 *)(uintptr_t)sh4_r(13);
    u32 *out = (u32 *)(uintptr_t)sh4_r(14);
    const u8 *cursor = (const u8 *)(uintptr_t)*(u32 *)(blk + 4);
    const u8 *keys = (const u8 *)(uintptr_t)*(u32 *)(blk + 8);
    u32 count = cursor[2];
    u32 next;
    StoreQueues sq;
    RunDecodeFn next_fn;

    sq_start(&sq, (u8 *)out);
    stream.indices = (const s8 *)(uintptr_t)sh4_r(9);
    stream.codes = (const s8 *)(uintptr_t)sh4_r(10);

    if (*(const s16 *)cursor & 1) {
        colors = (const u32 *)((u8 *)out + *(const u32 *)(cursor + 4));
    }
    /* Merge the following records while they have the same key. */
    for (;;) {
        s16 word = *(const s16 *)(cursor + 8);
        cursor += 8;
        next = *(const u32 *)(keys + (word >> 1));
        if (word & 1)
            break;
        if ((u32)entry_key != next)
            break;
        count += cursor[2];
    }
    *(u32 *)(blk + 4) = (u32)(uintptr_t)cursor;
    *(u32 *)(blk + 16) = next;
    count >>= 1;
    stream.block = (const u32 *)blk;

    do {
        s32 code;
        u32 delta;
        u32 color;

        /* The first code's value is read before the pref, its jump bit after it. */
        code = *stream.codes >> 1;
        sq_pref(&sq, (u8 *)out);
        read_code(&stream);
        accum_xz += (u32)deltas[code - 128];
        code = read_code(&stream);
        accum_xz += (u32)deltas[code - 128] << 16;

        code = read_code(&stream);
        color = *colors++;
        accum_y += (u32)deltas[code];
        code = read_code(&stream);
        color += accum_y;
        delta = (u32)deltas[code];
        accum_y += delta;
        color += (delta << 16) + accum_xz;
        sq_store(&sq, &out[0], color);
        color = (color & 0x00ff00ffu) + (*colors++ & 0xff00ff00u);

        code = read_code(&stream);
        accum_y += (u32)deltas[code];
        code = read_code(&stream);
        color += accum_y;
        delta = (u32)deltas[code];
        accum_y += delta;
        sq_store(&sq, &out[1], (delta << 16) + color);
        color = (color & 0x00ff00ffu) + (*colors++ & 0xff00ff00u);

        code = read_code(&stream);
        accum_y += (u32)deltas[code];
        code = read_code(&stream);
        color += accum_y;
        delta = (u32)deltas[code];
        accum_y += delta;
        sq_store(&sq, &out[2], (delta << 16) + color);
        color = (color & 0x00ff00ffu) + (*colors++ & 0xff00ff00u);

        code = read_code(&stream);
        accum_y += (u32)deltas[code];
        code = read_code(&stream);
        color += accum_y;
        delta = (u32)deltas[code];
        accum_y += delta;
        sq_store(&sq, &out[3], (delta << 16) + color);
        out += 4;
    } while (--count != 0);

    next = *(u32 *)(blk + 16);
    next_fn = (RunDecodeFn)(uintptr_t)next;
    sh4_set_r(9, (u32)(uintptr_t)stream.indices);
    sh4_set_r(10, (u32)(uintptr_t)stream.codes);
    sh4_set_r(11, accum_y);
    sh4_set_r(12, accum_xz);
    sh4_set_r(13, (u32)(uintptr_t)colors);
    sh4_set_r(14, (u32)(uintptr_t)out);
    next_fn(block, count, next, 0x00ff00ffu,
            0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
}
