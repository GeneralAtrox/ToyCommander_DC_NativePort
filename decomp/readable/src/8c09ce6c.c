#include "game.h"

/* The handler a command dispatches to: (state, pair count, handler, next command). */
typedef void (*CmdHandler)(s32 state, u32 pairs, u32 handler, u32 cmd);

/* The store-queue block the pref sends: its 0x20 bytes and the address bits that select it. */
typedef struct SqBlock {
    u32 active;
    u32 key;
    u8 bytes[32];
} SqBlock;

/* Reads a word; bytes inside the queued block come from the queue's copy. */
static u32 sq_read(const u8 *p, const SqBlock *sq)
{
    u32 bits = 0u;
    u32 i;
    for (i = 0u; i < 4u; i++) {
        u32 addr = (u32)(uintptr_t)(p + i);
        u32 b;
        if (sq->active != 0u && (addr & 0x00ffffe0u) == sq->key) {
            b = sq->bytes[addr & 31u];
        } else {
            b = p[i];
        }
        bits |= b << (8u * i);
    }
    return bits;
}

/* Writes a word, updating the queue's copy of the bytes inside the queued block. */
static void sq_write(u8 *p, u32 bits, SqBlock *sq)
{
    u32 i;
    *(u32 *)p = bits;
    for (i = 0u; i < 4u; i++) {
        u32 addr = (u32)(uintptr_t)(p + i);
        if (sq->active != 0u && (addr & 0x00ffffe0u) == sq->key) {
            sq->bytes[addr & 31u] = (u8)(bits >> (8u * i));
        }
    }
}

/* Command-list step: skips the commands whose handler is param_2 (adding up their counts), then copies
 * count/2 pairs of words from the source (r13) to the output (r14, two words 8 bytes apart per pair)
 * and tail-calls the next command's handler. */
void fn_8c09ce6c(s32 param_1, s32 param_2)
{
    u8 *state = (u8 *)(uintptr_t)(u32)param_1;
    u8 *src = (u8 *)(uintptr_t)sh4_r(13);
    u8 *dst = (u8 *)(uintptr_t)sh4_r(14);
    u8 *cmd = *(u8 **)(state + 4);
    const u8 *table = *(const u8 **)(state + 8);
    u32 count = (u8)cmd[2];
    u32 add = 0u;
    u32 handler;
    u32 pairs;
    u32 dst_addr;
    SqBlock sq;
    u32 i;

    if ((*(s16 *)cmd & 1) != 0) {
        src = dst + *(u32 *)(cmd + 4);
    }

    for (;;) {
        s32 op;
        count += add;
        op = *(s16 *)(cmd + 8);
        cmd += 8;
        handler = *(const u32 *)(table + (op >> 1));
        if ((op & 1) != 0) {
            break;
        }
        if (handler != (u32)param_2) {
            break;
        }
        add = (u8)cmd[2];
    }

    *(u8 **)(state + 4) = cmd;
    *(u32 *)(state + 0x10) = handler;
    pairs = count >> 1;

    /* pref: the queue now holds the block written 0x40 bytes before the output */
    sq.active = 0u;
    sq.key = 0u;
    for (i = 0u; i < 32u; i++) {
        sq.bytes[i] = 0u;
    }
    dst_addr = (u32)(uintptr_t)dst;
    if (dst_addr >= 0xe0000000u && dst_addr < 0xe4000000u) {
        const u8 *block = (const u8 *)(uintptr_t)(dst_addr & 0xffffffe0u);
        sq.active = 1u;
        sq.key = dst_addr & 0x00ffffe0u;
        for (i = 0u; i < 32u; i++) {
            sq.bytes[i] = block[(s32)i - 0x40];
        }
    }

    do {
        u32 first = sq_read(src, &sq);
        u32 second = sq_read(src + 4, &sq);
        src += 8;
        pairs--;
        sq_write(dst, first, &sq);
        sq_write(dst + 8, second, &sq);
        dst += 16;
    } while (pairs != 0u);

    handler = *(u32 *)(state + 0x10);
    sh4_set_r(11, 0u);
    sh4_set_r(12, 0u);
    sh4_set_r(13, (u32)(uintptr_t)src);
    sh4_set_r(14, (u32)(uintptr_t)dst);
    ((CmdHandler)(uintptr_t)handler)(param_1, pairs, handler, (u32)(uintptr_t)cmd);
}
