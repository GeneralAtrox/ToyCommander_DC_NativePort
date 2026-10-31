#include "game.h"

/* Walks the records of param_1's stream while their handler is param_2, sums their counts, emits that many
 * word pairs, then tail-calls the handler of the first record that does not match. */
void Lib_WalkRecordRun(u32 state, s32 handler)
{
    /* words of the state at param_1: [0] sub-table of 8-byte op entries, [1] record stream, [2] handler table
     * (byte offsets), [4] handler to tail-call */
    u32 *state_local = (u32 *)(uintptr_t)state;
    u32 *deltas = (u32 *)(uintptr_t)sh4_r(8);
    u8 *selectors = (u8 *)(uintptr_t)sh4_r(9);
    u8 *ops = (u8 *)(uintptr_t)sh4_r(10);
    u32 acc = sh4_r(11);
    u32 *src = (u32 *)(uintptr_t)sh4_r(13);
    u32 *dst = (u32 *)(uintptr_t)sh4_r(14);
    u8 *record = (u8 *)(uintptr_t)state_local[1];
    u8 *handlers = (u8 *)(uintptr_t)state_local[2];
    u32 count;
    u32 handler_local;
    u32 target;

    count = record[2];
    if ((*(s16 *)record & 1) != 0) {
        src = (u32 *)((u8 *)dst + *(u32 *)(record + 4));
    }

    for (;;) {
        s32 code;

        record += 8;
        code = *(s16 *)record;
        handler_local = *(u32 *)(handlers + (code >> 1));
        if ((code & 1) != 0 || handler_local != (u32)handler) {
            break;
        }
        count += record[2];
    }
    state_local[1] = (u32)(uintptr_t)record;
    state_local[4] = handler_local;

    do {
        s32 op;
        u32 dst_addr;
        u32 entry;
        u32 value;

        op = *(s8 *)ops;
        ops += 1;
        dst_addr = (u32)(uintptr_t)dst;
        /* store-queue window: the 32 bytes of the queue slot before the store are the old contents */
        if ((dst_addr & 0xfc000000u) == 0xe0000000u) {
            u32 slot = dst_addr & 0xffffffe0u;
            u32 p;

            for (p = dst_addr & 0x1fu; p < 0x20u; p += 4u) {
                *(u32 *)(uintptr_t)(slot + p) = *(u32 *)(uintptr_t)(slot - 0x40u + p);
            }
        }
        entry = src[0];
        /* low bit: a selector byte follows and picks the next op sub-table */
        if ((op & 1) != 0) {
            s32 selector = *(s8 *)selectors;

            selectors += 1;
            ops = (u8 *)(uintptr_t)(state_local[0] + (u32)selector * 8u);
        }
        acc += deltas[op >> 1];
        value = entry + acc;
        dst[0] = value;
        dst[1] = value;
        src += 2;
        dst += 2;
        count -= 1;
    } while (count != 0);

    target = state_local[4];
    sh4_set_r(8, (u32)(uintptr_t)deltas);
    sh4_set_r(9, (u32)(uintptr_t)selectors);
    sh4_set_r(10, (u32)(uintptr_t)ops);
    sh4_set_r(11, acc);
    sh4_set_r(12, 0u);
    sh4_set_r(13, (u32)(uintptr_t)src);
    sh4_set_r(14, (u32)(uintptr_t)dst);

    ((void (*)(u32, u32, u32, u32))(uintptr_t)target)(state, count, target, (u32)(uintptr_t)record);
}
