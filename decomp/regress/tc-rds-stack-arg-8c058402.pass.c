#include "game.h"

/* Builds the clip record at the TA write pointer (r14: a PVR list header, four corners, a user-clip word) and pushes
 * the clip rectangle after it. y1 is the fifth argument: SHC passes it on the stack, and raw.c reads it as
 * rd32(0x8cffe000) (stack argument 0), which Haiku took for an unnamed global (TC 8c058402, batch 22: raw.c's
 * stack addresses annotated, context.md's stack section, RR6). */

/* A store-queue block keeps the words it sent 0x40 bytes earlier; a RAM block is left alone. */
static void copy_queue_word(int in_queue, u32 *block, s32 word)
{
    if (in_queue) {
        block[word] = block[word - 16];
    }
}

/* Writes one clip record (a 32-byte block at r14) for a clip rectangle. Only the words the
 * original stores are written; the other words keep the store queue's old contents. */
void Pvr_EmitListClip(u32 pcw, s32 x0, s32 y0, s32 x1, s32 y1)
{
    u32 block_addr;
    u32 *block;
    f32 *block_f;
    int in_queue;
    u32 y1_word;

    block_addr = sh4_r(14);
    in_queue = (block_addr & 0xfc000000u) == 0xe0000000u;
    block = (u32 *)(uintptr_t)block_addr;
    block_f = (f32 *)(uintptr_t)block_addr;

    block[3] = 0;
    block[2] = 0;
    block[1] = 0;
    block[0] = pcw;

    copy_queue_word(in_queue, block, 4);
    copy_queue_word(in_queue, block, 5);
    copy_queue_word(in_queue, block, 6);
    copy_queue_word(in_queue, block, 7);

    block_f[9] = -1.5f;
    block_f[10] = -1.0f;
    block_f[11] = 0.099999994f;
    block_f[12] = -0.5f;
    block_f[13] = -1.0f;
    block_f[14] = 0.099999994f;
    block_f[15] = -0.5f;
    block_f[16] = -0.5f;
    block_f[17] = 0.099999994f;
    block_f[18] = -1.5f;
    block_f[19] = -0.5f;
    block[8] = 0xf0000000u;

    copy_queue_word(in_queue, block + 16, 4);
    copy_queue_word(in_queue, block + 16, 5);
    copy_queue_word(in_queue, block + 16, 6);
    copy_queue_word(in_queue, block + 16, 7);

    copy_queue_word(in_queue, block + 24, 0);
    copy_queue_word(in_queue, block + 24, 1);
    copy_queue_word(in_queue, block + 24, 2);
    copy_queue_word(in_queue, block + 24, 3);
    copy_queue_word(in_queue, block + 24, 4);
    copy_queue_word(in_queue, block + 24, 5);
    copy_queue_word(in_queue, block + 24, 6);
    copy_queue_word(in_queue, block + 24, 7);

    copy_queue_word(in_queue, block + 32, 0);
    copy_queue_word(in_queue, block + 32, 1);
    copy_queue_word(in_queue, block + 32, 2);
    copy_queue_word(in_queue, block + 32, 3);
    copy_queue_word(in_queue, block + 32, 4);
    copy_queue_word(in_queue, block + 32, 5);
    copy_queue_word(in_queue, block + 32, 6);
    copy_queue_word(in_queue, block + 32, 7);

    block[40] = 0x20000000u;

    y1_word = (u32)y1;
    sh4_set_r(14, block_addr + 0xc0u);
    block[47] = y1_word;
    block[46] = (u32)x1;
    block[45] = (u32)y0;
    block[44] = (u32)x0;

    copy_queue_word(in_queue, block + 40, 1);
    copy_queue_word(in_queue, block + 40, 2);
    copy_queue_word(in_queue, block + 40, 3);
}
