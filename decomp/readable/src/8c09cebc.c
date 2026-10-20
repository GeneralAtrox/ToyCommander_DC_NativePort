#include "game.h"

/* Store-queue prefetch: an address in the store-queue window (0xe0000000..0xe3ffffff) gets the 32 bytes of the
 * block 0x40 below it, copied over its own block. Other addresses are left alone. */
static void sq_pref(u32 addr)
{
    u32 block = addr & ~0x1fu;
    u32 *dst = (u32 *)(uintptr_t)block;
    u32 *src = (u32 *)(uintptr_t)(block - 0x40u);
    u32 i;

    if ((addr >> 26) != 0x38u) {
        return;
    }
    for (i = 0; i < 8u; i++) {
        dst[i] = src[i];
    }
}

/* Tail jump into target: the callee gets the struct pointer, the count, the target and the record as its
 * first four arguments, and the registers the original leaves set for it. */
static void tail_call(s32 param_1, u32 count, u32 target, u32 record, u32 src, u32 dst)
{
    u32 i;

    sh4_set_r(11, 0u);
    sh4_set_r(12, 0u);
    sh4_set_r(13, src);
    sh4_set_r(14, dst);
    for (i = 0; i < 8u; i++) {
        sh4_set_fr((int)i, 0.0f);
    }
    ((void (*)(s32, s32, s32, s32))(uintptr_t)target)(param_1, (s32)count, (s32)target, (s32)record);
}

/* Walks the 8-byte records from *(param_1 + 4) while a record is not the chain's end and its table entry equals
 * param_2. The record it stops at is kept in *(param_1 + 4), its entry in *(param_1 + 0x10). The count bytes
 * passed give the number of 4-byte words copied from r13 to the store queue at r14; then it tail-jumps to the
 * entry. */
void fn_8c09cebc(s32 param_1, s32 param_2)
{
    u8 *ctx = (u8 *)(uintptr_t)(u32)param_1;
    u32 key = (u32)param_2;
    u32 table = *(u32 *)(ctx + 0x08);
    u8 *record = (u8 *)(uintptr_t)*(u32 *)(ctx + 0x04);
    u32 src = sh4_r(13);
    u32 dst = sh4_r(14);
    u32 count = record[2];
    u32 odd;
    u32 found;
    u32 last_stored = 0;
    s16 header;
    s32 index;

    if ((*(s16 *)record & 1) != 0) {
        src = dst + *(u32 *)(record + 4);
    }

    for (;;) {
        record += 8;
        header = *(s16 *)record;
        index = (s32)header >> 1;
        found = *(u32 *)(uintptr_t)(table + (u32)index);
        if ((header & 1) != 0 || found != key) {
            break;
        }
        count += record[2];
    }

    *(u32 *)(ctx + 0x04) = (u32)(uintptr_t)record;
    *(u32 *)(ctx + 0x10) = found;

    odd = count & 1u;
    count >>= 1;
    sq_pref(dst);
    if (odd != 0u) {
        *(u32 *)(uintptr_t)dst = *(u32 *)(uintptr_t)src;
        src += 4u;
        last_stored = dst;
        dst += 8u;
        if (count == 0u) {
            tail_call(param_1, count, *(u32 *)(ctx + 0x10), (u32)(uintptr_t)record, src, dst);
            return;
        }
    }

    if (last_stored == 0u || (dst & ~0x1fu) != (last_stored & ~0x1fu)) {
        sq_pref(dst);
    }
    do {
        u32 first = *(u32 *)(uintptr_t)src;
        u32 second = *(u32 *)(uintptr_t)(src + 4u);

        src += 8u;
        *(u32 *)(uintptr_t)dst = first;
        dst += 8u;
        *(u32 *)(uintptr_t)dst = second;
        dst += 8u;
        count -= 1u;
    } while (count != 0u);

    tail_call(param_1, count, *(u32 *)(ctx + 0x10), (u32)(uintptr_t)record, src, dst);
}
