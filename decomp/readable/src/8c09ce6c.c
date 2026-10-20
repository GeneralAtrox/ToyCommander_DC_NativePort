#include "game.h"

/* Reads the 4 bytes at addr for a store-queue copy: a byte inside the pref'd block (key) comes from eb while the
 * queue still holds it, every other byte from memory. Returns the word's bits. */
static u32 sq_load_bits(u32 addr, u32 key, u32 queue_on, const u8 *eb)
{
    u32 bits = 0u;
    u32 i = 0u;
    for (i = 0u; i < 4u; i++) {
        u32 y = addr + i;
        u32 b = 0u;
        if (queue_on != 0u && (y & 0x00ffffe0u) == key) {
            b = eb[y & 31u];
        } else {
            b = *(const u8 *)(uintptr_t)y;
        }
        bits = bits | (b << (8u * i));
    }
    return bits;
}

/* Stores the word's bits at addr; bytes inside the pref'd block also update the queue copy eb. */
static void sq_store_bits(u32 addr, u32 bits, u32 key, u32 queue_on, u8 *eb)
{
    u32 i = 0u;
    *(u32 *)(uintptr_t)addr = bits;
    for (i = 0u; i < 4u; i++) {
        u32 y = addr + i;
        if (queue_on != 0u && (y & 0x00ffffe0u) == key) {
            eb[y & 31u] = (u8)(bits >> (8u * i));
        }
    }
}

/* Walks the 8-byte records from request->cursor until one is flagged or its word differs from the key, then
 * copies a run of word pairs from the saved source to the output and tail-calls the word the walk ended on. */
void fn_8c09ce6c(s32 param_1, s32 param_2)
{
    /* request: +0x04 cursor, +0x08 table, +0x10 the word the walk ended on */
    u32 *request = (u32 *)(uintptr_t)param_1;
    u32 *table = (u32 *)(uintptr_t)request[2];
    u8 *record = (u8 *)(uintptr_t)request[1];
    u32 match_key = (u32)param_2;
    u32 count = (u32)record[2];
    u32 pending = 0u;
    s32 flags = 0;
    u32 word = 0u;
    u32 r13 = sh4_r(13);
    u32 r14 = sh4_r(14);
    u32 queue_key = 0u;
    u32 queue_on = 0u;
    u8 queue_copy[32] = {0};
    u32 target = 0u;
    u32 k = 0u;

    flags = *(const s16 *)record;
    if ((flags & 1) != 0) {
        r13 = r14 + *(const u32 *)(uintptr_t)(record + 4);
    }

    for (;;) {
        count += pending;
        record += 8;
        flags = *(const s16 *)record;
        word = *(const u32 *)(uintptr_t)((u32)(uintptr_t)table + (u32)(flags >> 1));
        if ((flags & 1) != 0) {
            break;
        }
        if (word != match_key) {
            break;
        }
        pending = (u32)record[2];
    }

    request[1] = (u32)(uintptr_t)record;
    request[4] = word;
    count = count >> 1;

    /* A pref into the store queue sends the block it addresses; the queue then holds the block sent 0x40 bytes
     * earlier, so that block is copied into the slot and tracked in queue_copy. */
    if (r14 >= 0xe0000000u && r14 < 0xe4000000u) {
        u32 block = r14 & 0xffffffe0u;
        queue_key = block & 0x00ffffe0u;
        queue_on = 1u;
        for (k = 0u; k < 8u; k++) {
            u32 w = *(const u32 *)(uintptr_t)(block - 0x40u + 4u * k);
            *(u32 *)(uintptr_t)(block + 4u * k) = w;
            queue_copy[4u * k + 0u] = (u8)(w & 0xffu);
            queue_copy[4u * k + 1u] = (u8)((w >> 8) & 0xffu);
            queue_copy[4u * k + 2u] = (u8)((w >> 16) & 0xffu);
            queue_copy[4u * k + 3u] = (u8)((w >> 24) & 0xffu);
        }
    }
    r14 = r14 - 8u;

    do {
        u32 first = sq_load_bits(r13, queue_key, queue_on, queue_copy);
        u32 second = 0u;
        r13 = r13 + 4u;
        r14 = r14 + 8u;
        second = sq_load_bits(r13, queue_key, queue_on, queue_copy);
        r13 = r13 + 4u;
        sq_store_bits(r14, first, queue_key, queue_on, queue_copy);
        r14 = r14 + 8u;
        sq_store_bits(r14, second, queue_key, queue_on, queue_copy);
        count = count - 1u;
    } while (count != 0u);

    r14 = r14 + 8u;
    target = request[4];

    sh4_set_r(11, 0u);
    sh4_set_r(12, 0u);
    sh4_set_r(13, r13);
    sh4_set_r(14, r14);

    ((void (*)(s32, s32, s32, s32))(uintptr_t)target)(
        param_1, (s32)count, (s32)target, (s32)(uintptr_t)record);
}
