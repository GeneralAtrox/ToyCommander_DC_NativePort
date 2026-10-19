#include "game.h"

/* Store-queue window bookkeeping: slots this function sent with pref, and which of
 * their bytes it has stored to since. A load from an unstored byte of such a slot
 * (through the window or through its main-RAM alias) returns what the queue still
 * holds: the block sent 0x40 bytes earlier. Slots are keyed by their RAM offset. */
typedef struct SqState {
    u32 slot[4];
    u32 mask[4];
    u32 n;
} SqState;

/* A command record of the stream: an 8-byte entry. */
typedef struct StreamRecord {
    s16 code;        /* bit 0: last record; code >> 1: byte offset into the handler table */
    u8 count;        /* words this record adds (sign-extended when merged into a previous run) */
    u8 unknown_03;
    u32 data_offset; /* first record with bit 0 set: source offset from the store-queue pointer */
} StreamRecord;

/* The stream state passed in r4. */
typedef struct StreamCtx {
    u32 unknown_00;
    StreamRecord *cursor;  /* 0x04 */
    u8 *handlers;          /* 0x08: handler table, indexed by byte offset */
    u32 unknown_0c;
    u32 handler;           /* 0x10: the handler of the current run */
} StreamCtx;

typedef void (*StreamHandler)(StreamCtx *ctx, s32 count, u32 handler, StreamRecord *cursor);

static int in_sq(u32 a)
{
    return (a >= 0xe0000000u && a <= 0xe3ffffffu) ? 1 : 0;
}

static int in_alias(u32 a)
{
    if (in_sq(a)) {
        return 1;
    }
    return ((a & 0x1f000000u) == 0x0c000000u && a < 0xe0000000u) ? 1 : 0;
}

static u32 key_of(u32 a)
{
    return a & 0x00ffffffu;
}

static int sq_find(const SqState *st, u32 slot)
{
    u32 i;
    for (i = 0; i < st->n; i++) {
        if (st->slot[i] == slot) {
            return (int)i;
        }
    }
    return -1;
}

static void sq_pref(SqState *st, u32 a)
{
    u32 s;
    if (!in_sq(a)) {
        return;
    }
    s = key_of(a) & ~0x1fu;
    if (sq_find(st, s) >= 0) {
        return;
    }
    if (st->n < 4u) {
        st->slot[st->n] = s;
        st->mask[st->n] = 0;
        st->n++;
    }
}

static void sq_store(SqState *st, u32 a, u32 v)
{
    u32 i;
    *(u32 *)(uintptr_t)a = v;
    if (!in_alias(a)) {
        return;
    }
    for (i = 0; i < 4u; i++) {
        u32 b = key_of(a + i);
        int k = sq_find(st, b & ~0x1fu);
        if (k >= 0) {
            st->mask[k] |= 1u << (b & 0x1fu);
        }
    }
}

static int sq_stale(const SqState *st, u32 b)
{
    int k;
    u32 kb;
    if (!in_alias(b)) {
        return 0;
    }
    kb = key_of(b);
    k = sq_find(st, kb & ~0x1fu);
    if (k < 0) {
        return 0;
    }
    return ((st->mask[k] >> (kb & 0x1fu)) & 1u) ? 0 : 1;
}

static u32 sq_load(const SqState *st, u32 a)
{
    u32 i;
    u32 nstale = 0;
    u32 x;
    for (i = 0; i < 4u; i++) {
        nstale += (u32)sq_stale(st, a + i);
    }
    if (nstale == 0u) {
        return *(const u32 *)(uintptr_t)a;
    }
    if (nstale == 4u) {
        return *(const u32 *)(uintptr_t)(a - 0x40u);
    }
    x = 0;
    for (i = 0; i < 4u; i++) {
        u32 b = a + i;
        u32 src = sq_stale(st, b) ? b - 0x40u : b;
        x |= (u32)*(const u8 *)(uintptr_t)src << (8u * i);
    }
    return x;
}

/* Merges the following records that use the same handler into one run, copies the run's words
 * from r13 to the store queue at r14 (one word per 8 bytes) and tail-calls the run's handler. */
void fn_8c09cebc(s32 param_1, s32 param_2)
{
    StreamCtx *ctx = (StreamCtx *)(uintptr_t)(u32)param_1;
    u32 current = (u32)param_2;
    StreamRecord *rec = ctx->cursor;
    u32 src = sh4_r(13);
    u32 dst = sh4_r(14);
    u32 count = rec->count;
    u32 add = 0;
    u32 handler;
    s32 pairs;
    StreamHandler fn;
    SqState sq;

    sq.n = 0;

    if (rec->code & 1) {
        src = dst + rec->data_offset;
    }

    for (;;) {
        s32 code;
        count += add & 0xffu;
        rec++;
        code = rec->code;
        handler = *(u32 *)(ctx->handlers + (code >> 1));
        if (code & 1) {
            break;
        }
        if (handler != current) {
            break;
        }
        add = (u32)(s32)(s8)rec->count;
    }

    ctx->cursor = rec;
    ctx->handler = handler;
    pairs = (s32)count >> 1;
    sq_pref(&sq, dst);
    if (count & 1u) {
        sq_store(&sq, dst, sq_load(&sq, src));
        src += 4u;
        dst += 8u;
    }
    if (!(count & 1u) || pairs > 0) {
        sq_pref(&sq, dst);
        do {
            u32 first = sq_load(&sq, src);
            u32 second = sq_load(&sq, src + 4u);
            src += 8u;
            pairs--;
            sq_store(&sq, dst, first);
            sq_store(&sq, dst + 8u, second);
            dst += 16u;
        } while (pairs != 0);
    }

    fn = (StreamHandler)(uintptr_t)ctx->handler;
    sh4_set_r(11, 0);
    sh4_set_r(12, 0);
    sh4_set_r(13, src);
    sh4_set_r(14, dst);
    fn(ctx, pairs, ctx->handler, rec);
}
