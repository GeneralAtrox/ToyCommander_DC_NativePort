#include "game.h"

/* One step of the display-list chain. The context (param_1) holds the record stream (word 1), the handler table
 * (word 2), a small index (word 3) and the next handler (word 4). The records that share this handler give a run of
 * pairs of vertex data; the run is copied to the TA pointer (r14) and then the next handler is tail-called. */
void Gfx_RunChainStep(void *context, u32 handler)
{
    s32 context_addr = (s32)(uintptr_t)context;
    s32 param_1 = context_addr;
    u32 *ctx = (u32 *)(uintptr_t)(u32)param_1;
    u32 table = ctx[2];
    u8 *stream = (u8 *)(uintptr_t)ctx[1];
    u8 *stop;
    u32 count;
    u32 pair_count;
    u32 entry;
    u32 ta = sh4_r(14);
    u32 src = sh4_r(13);
    u32 block;
    u32 k;
    u32 index;
    u32 last_word;
    u32 prev_word;
    u32 r11;
    u32 r12;
    u32 next_handler;
    int fmov_pairs;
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
    void (*next_fn)(u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);

    /* FPSCR.SZ (bit 20): fmov moves 64-bit pairs while it is set. */
    fmov_pairs = (sh4_sts_fpscr() & 0x00100000u) != 0u;

    /* Record 0 starts the sum and may give the source; the records after it go on while their handler is the same. */
    count = stream[2];
    if ((*(s16 *)stream & 1) != 0) {
        src = ta + *(u32 *)(stream + 4);
    }
    stop = stream + 8;
    for (;;) {
        s16 h = *(s16 *)stop;

        entry = *(u32 *)(uintptr_t)(table + (u32)(h >> 1));
        if ((h & 1) != 0 || entry != handler) {
            break;
        }
        count += stop[2];
        stop += 8;
    }
    ctx[1] = (u32)(uintptr_t)stop;
    ctx[4] = entry;
    pair_count = count >> 1;

    /* pref @r14: the store-queue block at r14 is filled with the 32 bytes 0x40 before it (when both are in the window). */
    block = ta & 0xffffffe0u;
    if ((block & 0xfc000000u) == 0xe0000000u && ((block - 0x40u) & 0xfc000000u) == 0xe0000000u) {
        u32 *dst = (u32 *)(uintptr_t)block;
        u32 *old = (u32 *)(uintptr_t)(block - 0x40u);

        for (k = 0u; k < 8u; k++) {
            dst[k] = old[k];
        }
    }

    if ((src & 4u) != 0u) {
        /* Four words per pair. */
        u32 *from = (u32 *)(uintptr_t)src;
        u32 *to = (u32 *)(uintptr_t)ta;
        u32 first;
        u32 second;

        do {
            first = from[0];
            second = from[1];
            to[0] = first;
            to[1] = second;
            first = from[2];
            second = from[3];
            to[2] = first;
            to[3] = second;
            from += 4;
            to += 4;
            pair_count--;
        } while (pair_count != 0u);
        src = (u32)(uintptr_t)from;
        ta = (u32)(uintptr_t)to;
    } else if (fmov_pairs) {
        /* Four floats per pair, through the xf bank. */
        f32 *from = (f32 *)(uintptr_t)src;
        f32 *to = (f32 *)(uintptr_t)ta;

        do {
            sh4_set_xf(0, from[0]);
            sh4_set_xf(1, from[1]);
            sh4_set_xf(2, from[2]);
            sh4_set_xf(3, from[3]);
            from += 4;
            pair_count--;
            to[0] = sh4_xf(0);
            to[1] = sh4_xf(1);
            to[2] = sh4_xf(2);
            to[3] = sh4_xf(3);
            to += 4;
        } while (pair_count != 0u);
        src = (u32)(uintptr_t)from;
        ta = (u32)(uintptr_t)to;
    } else {
        /* Two floats per pair, 16 bytes apart in the TA stream. */
        f32 *from = (f32 *)(uintptr_t)src;
        f32 *to = (f32 *)(uintptr_t)ta;

        do {
            fr1 = from[0];
            fr3 = from[1];
            from += 2;
            pair_count--;
            to[0] = fr1;
            to[2] = fr3;
            to += 4;
        } while (pair_count != 0u);
        src = (u32)(uintptr_t)from;
        ta = (u32)(uintptr_t)to;
    }

    /* Packed per-channel differences between the last stored word and the one index words back. */
    index = ctx[3];
    last_word = *(u32 *)(uintptr_t)(ta - 4u);
    prev_word = *(u32 *)(uintptr_t)(ta - 4u - index * 4u);
    r12 = (last_word & 0x00ff00ffu) - (prev_word & 0x00ff00ffu);
    r11 = ((last_word >> 16) & 0xff00u) - ((prev_word >> 16) & 0xff00u);
    r11 += r11 << 16;
    next_handler = ctx[4];

    sh4_set_r(11, r11);
    sh4_set_r(12, r12);
    sh4_set_r(13, src);
    sh4_set_r(14, ta);
    if (!fmov_pairs) {
        sh4_set_fr(1, fr1);
        sh4_set_fr(3, fr3);
    }

    next_fn = (void (*)(u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32))(uintptr_t)next_handler;
    next_fn((u32)param_1, pair_count, next_handler, (u32)(uintptr_t)stop,
            fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
}
