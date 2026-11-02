#include "game.h"

/* A store-queue block sent with only some words written carries the words the queue held from the
 * block sent 0x40 bytes earlier. Copy them so the window matches; RAM keeps its own contents. */
static void sq_keep_old_words(u32 *block, u32 first, u32 count, u32 in_store_queue)
{
    u32 i;

    if (in_store_queue == 0u) {
        return;
    }
    for (i = first; i < first + count; i++) {
        block[i] = block[(s32)i - 16];
    }
}

/* Emits to the TA list at r14: a global header with pcw, a modifier-volume triangle covering the
 * off-screen corner, and a user-clip control word with the tile rectangle x0, y0, x1, y1.
 * Advances r14 by 0xc0 bytes. */
void Pvr_EmitListClip(u32 pcw, s32 x0, s32 y0, s32 x1, s32 y1)
{
    u32 base = sh4_r(14);
    u32 *out = (u32 *)(uintptr_t)base;
    f32 *outf = (f32 *)out;
    u32 in_store_queue = ((base & 0xfc000000u) == 0xe0000000u) ? 1u : 0u;
    u32 *volume = out + 8;
    u32 *clip = out + 40;

    /* Polygon header: words 0..3 */
    out[0] = pcw;
    out[1] = 0;
    out[2] = 0;
    out[3] = 0;
    sq_keep_old_words(out, 4, 4, in_store_queue);

    /* Modifier-volume vertex parameter (64 bytes at 0x20) */
    volume[0] = 0xf0000000u;
    outf[9] = -1.5f;
    outf[10] = -1.0f;
    outf[11] = 0.099999994f;
    outf[12] = -0.5f;
    outf[13] = -1.0f;
    outf[14] = 0.099999994f;
    outf[15] = -0.5f;
    outf[16] = -0.5f;
    outf[17] = 0.099999994f;
    outf[18] = -1.5f;
    outf[19] = -0.5f;
    sq_keep_old_words(out + 16, 4, 4, in_store_queue);

    /* Two blocks sent without new stores */
    sq_keep_old_words(out + 24, 0, 8, in_store_queue);
    sq_keep_old_words(out + 32, 0, 8, in_store_queue);

    /* User tile clip control parameter */
    clip[0] = 0x20000000u;
    clip[4] = (u32)x0;
    clip[5] = (u32)y0;
    clip[6] = (u32)x1;
    clip[7] = (u32)y1;
    sq_keep_old_words(clip, 1, 3, in_store_queue);

    sh4_set_r(14, base + 0xc0);
}
