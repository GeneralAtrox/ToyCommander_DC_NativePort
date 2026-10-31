#include "game.h"

/* Reads a float from guest memory (a bit copy). */
static f32 load_f32(u32 addr)
{
    return *(const f32 *)(uintptr_t)addr;
}

/* Writes a float to guest memory (a bit copy). */
static void store_f32(u32 addr, f32 value)
{
    *(f32 *)(uintptr_t)addr = value;
}

/* Walks the 8-byte records from request->cursor until one is flagged or its word differs from the key, then
 * copies a run of word pairs from the saved source to the output and tail-calls the word the walk ended on.
 * The copy is a run of 16-byte (SZ=1) or 8-byte (SZ=0) strides; the FPU registers it leaves behind are kept. */
void Lib_StreamCopyRun(void *request, u32 match_key)
{
    s32 param_1 = (s32)(uintptr_t)request;
    /* request: +0x04 cursor, +0x08 table, +0x10 the word the walk ended on */
    u32 *request_local = (u32 *)(uintptr_t)param_1;
    u32 *table = (u32 *)(uintptr_t)request_local[2];
    u8 *record = (u8 *)(uintptr_t)request_local[1];
    u32 count = (u32)record[2];
    u32 pending = 0u;
    s32 flags = 0;
    u32 word = 0u;
    u32 r14 = sh4_r(14);
    u32 src = sh4_r(13);
    u32 dst = 0u;
    u32 block = 0u;
    u32 k = 0u;
    f32 fr1 = 0.0f;
    f32 fr3 = 0.0f;
    f32 fr4 = sh4_fr(4);
    f32 fr5 = sh4_fr(5);
    f32 fr6 = sh4_fr(6);
    f32 fr7 = sh4_fr(7);
    f32 fr8 = sh4_fr(8);
    f32 fr9 = sh4_fr(9);
    f32 fr10 = sh4_fr(10);
    f32 fr11 = sh4_fr(11);

    flags = *(const s16 *)record;
    if ((flags & 1) != 0) {
        src = r14 + *(const u32 *)(uintptr_t)(record + 4);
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

    request_local[1] = (u32)(uintptr_t)record;
    request_local[4] = word;
    count = count >> 1;

    /* A pref at r14 copies the 32-byte block 0x40 bytes below it into its own block (both in the store-queue window). */
    block = r14 & 0xffffffe0u;
    if (block >= 0xe0000040u && block < 0xe4000000u) {
        for (k = 0u; k < 8u; k++) {
            *(u32 *)(uintptr_t)(block + 4u * k) = *(const u32 *)(uintptr_t)(block - 0x40u + 4u * k);
        }
    }

    dst = r14 - 8u;
    /* FPSCR.SZ (bit 20): fmov moves 64-bit pairs while it is set. */
    if ((sh4_sts_fpscr() & 0x00100000u) != 0u) {
        do {
            f32 x0 = load_f32(src);
            f32 x1 = load_f32(src + 4u);
            f32 x2 = 0.0f;
            f32 x3 = 0.0f;
            sh4_set_xf(0, x0);
            sh4_set_xf(1, x1);
            src += 8u;
            x2 = load_f32(src);
            x3 = load_f32(src + 4u);
            sh4_set_xf(2, x2);
            sh4_set_xf(3, x3);
            src += 8u;
            count -= 1u;
            dst += 8u;
            store_f32(dst, sh4_xf(0));
            store_f32(dst + 4u, sh4_xf(1));
            dst += 8u;
            store_f32(dst, sh4_xf(2));
            store_f32(dst + 4u, sh4_xf(3));
        } while (count != 0u);
    } else {
        do {
            fr1 = load_f32(src);
            src += 4u;
            fr3 = load_f32(src);
            src += 4u;
            count -= 1u;
            dst += 8u;
            store_f32(dst, fr1);
            dst += 8u;
            store_f32(dst, fr3);
        } while (count != 0u);
        sh4_set_fr(1, fr1);
        sh4_set_fr(3, fr3);
    }
    dst += 8u;

    sh4_set_r(11, 0u);
    sh4_set_r(12, 0u);
    sh4_set_r(13, src);
    sh4_set_r(14, dst);

    ((void (*)(s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32))(uintptr_t)word)(
        param_1, (s32)count, (s32)word, (s32)(uintptr_t)record,
        fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
}
