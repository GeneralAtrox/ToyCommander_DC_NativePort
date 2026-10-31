#include "game.h"

/* Store-queue prefetch (pref): prefetching an address in the store-queue window (0xe0000000..0xe3ffffff) copies
 * the 32-byte block 0x40 below it over its own block, so the slots the stores do not write keep their old
 * contents. Other addresses are left alone. */
static void prefetch_queue_block(u32 addr)
{
    u32 block = addr & ~0x1fu;
    u32 *dst = (u32 *)(uintptr_t)block;
    u32 *src = (u32 *)(uintptr_t)(block - 0x40u);
    u32 i;

    if ((addr >> 26) != 0x38u || ((block - 0x40u) >> 26) != 0x38u) {
        return;
    }
    for (i = 0; i < 8u; i++) {
        dst[i] = src[i];
    }
}

/* FPSCR.SZ: fmov moves 64-bit pairs while it is set. */
static u32 fpscr_sz(void)
{
    return (sh4_sts_fpscr() >> 20) & 1u;
}

/* Tail jump into the entry: it gets the context, the count, its own address and the record as its first four
 * arguments, and the registers the original leaves set for it. */
static void jump_to_entry(s32 param_1, u32 count, u32 entry, u32 record, u32 src, u32 dst)
{
    sh4_set_r(11, 0u);
    sh4_set_r(12, 0u);
    sh4_set_r(13, src);
    sh4_set_r(14, dst);
    ((void (*)(s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32))(uintptr_t)entry)(
        param_1, (s32)count, (s32)entry, (s32)record,
        sh4_fr(4), sh4_fr(5), sh4_fr(6), sh4_fr(7), sh4_fr(8), sh4_fr(9), sh4_fr(10), sh4_fr(11));
}

/* Walks the 8-byte records from *(param_1 + 4) while a record is not the chain's end and its table entry equals
 * param_2, summing their count bytes. The record it stops at is kept in *(param_1 + 4), its entry in
 * *(param_1 + 0x10). The summed count is a number of words copied from r13 to the store queue at r14; then it
 * tail-jumps to the entry. */
void Lib_MovieDrainStreamQueue(u8 *ctx, s32 key)
{
    s32 param_1 = (s32)(uintptr_t)ctx;
    u32 key_local = (u32)key;
    u32 table = *(u32 *)(ctx + 0x08);
    u8 *record = (u8 *)(uintptr_t)*(u32 *)(ctx + 0x04);
    u32 src = sh4_r(13);
    u32 dst = sh4_r(14);
    u32 count = record[2];
    u32 entry;
    u32 odd;
    s16 header;
    s32 index;

    if ((*(s16 *)record & 1) != 0) {
        src = dst + *(u32 *)(record + 4);
    }
    for (;;) {
        record += 8;
        header = *(s16 *)record;
        index = (s32)header >> 1;
        entry = *(u32 *)(uintptr_t)(table + (u32)index);
        if ((header & 1) != 0 || entry != key_local) {
            break;
        }
        count += record[2];
    }

    *(u32 *)(ctx + 0x04) = (u32)(uintptr_t)record;
    *(u32 *)(ctx + 0x10) = entry;

    odd = count & 1u;
    count = (u32)((s32)count >> 1);
    prefetch_queue_block(dst);
    if (odd != 0u) {
        if ((s32)count > 0 && (dst & ~0x1fu) != ((dst + 8u) & ~0x1fu)) {
            prefetch_queue_block(dst + 8u);
        }
        if (fpscr_sz() != 0u) {
            f32 lo = *(f32 *)(uintptr_t)src;
            f32 hi = *(f32 *)(uintptr_t)(src + 4u);
            sh4_set_xf(0, lo);
            sh4_set_xf(1, hi);
            src += 8u;
            *(f32 *)(uintptr_t)dst = lo;
            *(f32 *)(uintptr_t)(dst + 4u) = hi;
        } else {
            f32 word = *(f32 *)(uintptr_t)src;
            sh4_set_fr(1, word);
            src += 4u;
            *(f32 *)(uintptr_t)dst = word;
        }
        dst += 8u;
        if ((s32)count <= 0) {
            jump_to_entry(param_1, count, entry, (u32)(uintptr_t)record, src, dst);
            return;
        }
    }

    if (fpscr_sz() != 0u) {
        do {
            sh4_set_xf(0, *(f32 *)(uintptr_t)src);
            sh4_set_xf(1, *(f32 *)(uintptr_t)(src + 4u));
            sh4_set_xf(2, *(f32 *)(uintptr_t)(src + 8u));
            sh4_set_xf(3, *(f32 *)(uintptr_t)(src + 12u));
            *(f32 *)(uintptr_t)dst = sh4_xf(0);
            *(f32 *)(uintptr_t)(dst + 4u) = sh4_xf(1);
            *(f32 *)(uintptr_t)(dst + 8u) = sh4_xf(2);
            *(f32 *)(uintptr_t)(dst + 12u) = sh4_xf(3);
            src += 16u;
            dst += 16u;
            count -= 1u;
        } while (count != 0u);
    } else {
        do {
            sh4_set_fr(1, *(f32 *)(uintptr_t)src);
            sh4_set_fr(3, *(f32 *)(uintptr_t)(src + 4u));
            *(f32 *)(uintptr_t)dst = sh4_fr(1);
            *(f32 *)(uintptr_t)(dst + 8u) = sh4_fr(3);
            src += 8u;
            dst += 16u;
            count -= 1u;
        } while (count != 0u);
    }

    jump_to_entry(param_1, count, entry, (u32)(uintptr_t)record, src, dst);
}
