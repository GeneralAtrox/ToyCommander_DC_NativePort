#include "game.h"

/* (Re)allocates the owner's buffer for a width x height area (two pages when mode bits are 2, else one),
 * aligns it to 32 bytes and clears the first row of each page. Returns the raw allocation (0 on failure). */
u32 Gfx_ReallocBuffer(void *owner, s32 width, u32 height)
{
    s32 param_1 = (s32)(uintptr_t)owner;
    u8 *owner_local = (u8 *)(uintptr_t)(u32)param_1;
    s16 *rows = (s16 *)(owner_local + 0x50);
    s32 *half_width = (s32 *)(owner_local + 0x2b0);
    u32 *buffer_aligned = (u32 *)(owner_local + 0x10ac);
    u32 *buffer = (u32 *)(owner_local + 0x10b0);
    u16 *mode = (u16 *)(owner_local + 0x1104);
    s32 pages;
    s32 size;
    u32 row_words;

    *half_width = width / 2;

    if (*buffer != 0u) {
        Mem_Free((void *)(uintptr_t)*buffer);
    }

    pages = ((*mode & 3u) == 2u) ? 2 : 1;

    size = Lib_CalcBufferSize(width, (s32)height);
    *buffer = (u32)(uintptr_t)Mem_Calloc(size, pages, 3u);

    if (*buffer != 0u) {
        *buffer_aligned = (*buffer + 31u) & ~31u;

        row_words = (u32)*half_width;
        Lib_MemFill((void *)(uintptr_t)*buffer_aligned, 128u, row_words << 2);

        if (pages == 2) {
            /* the second page starts rows + 1 rows further */
            row_words = (u32)*half_width;
            Lib_MemFill((void *)(uintptr_t)(*buffer_aligned + ((((u32)(s32)*rows + 1u) * row_words) << 2)), 128u, row_words << 2);
        }
    }

    return *buffer;
}
