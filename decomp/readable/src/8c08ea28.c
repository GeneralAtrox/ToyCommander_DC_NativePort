#include "game.h"

/* Walks a buffer of chunks (u32 id, u32 size, size bytes of data) and hands each
 * chunk to fn_8c08e6ea together with the caller's context value. The header words
 * may be unaligned, so they are copied out with fn_8c08ed94. */
void fn_8c08ea28(u32 param_1, s32 param_2, s32 param_3)
{
    u32 header[3]; /* [0] size, [1] id, [2] context */
    u32 chunk = (u32)param_2;
    s32 remaining = param_3;

    header[0] = 0;
    header[1] = 0;
    header[2] = param_1;

    while (remaining > 8) {
        u32 size;
        u32 id;

        fn_8c08ed94((u32)(uintptr_t)&header[0], chunk + 4u, 4u);
        fn_8c08ed94((u32)(uintptr_t)&header[1], chunk, 4u);

        size = header[0];
        id = header[1];
        (void)fn_8c08e6ea((s32)header[2], id, (s32)(chunk + 8u), (s32)size);

        remaining -= (s32)(size + 8u);
        chunk += size + 8u;
    }
}
