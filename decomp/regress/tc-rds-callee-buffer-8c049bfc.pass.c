#include "game.h"

/* Reads the disc's table of contents until the drive is ready, then counts the audio tracks (entries whose top byte
 * is 1) from the first one. Gd_GetToc fills a 102-word TOC on the stack, though its prototype says `u32 *toc`; its
 * raw signature is `u32 fn_8c0b3188(void)`, so the callee record compares no register. The oracle's callee writes
 * nothing: the original reads back its own guest stack bytes. The judge traces how far the original reads the
 * buffer after the call (rd_trace.c) and delivers that many bytes to the local array (TC 8c049bfc, batch 22; batch
 * 20 delivered sizeof(u32) only and compared nothing). */
s32 fn_8c049bfc(void)
{
    u32 toc[102];
    s32 index = 2;
    s32 count;

    while (Gd_GetToc(1, toc) == -13) {
    }
    while ((toc[index] >> 24) != 1u) {
        index++;
    }
    g_cddaTrackBase = 4;
    while ((toc[index] >> 24) == 1u) {
        index++;
    }
    count = index - g_cddaTrackBase;
    g_cddaTrackCount = count;
    return count;
}
