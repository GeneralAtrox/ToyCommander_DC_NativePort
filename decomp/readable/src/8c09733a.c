#include "game.h"

enum { SECTOR_SHIFT = 11, SECTOR_SIZE = 0x800 };

/*
 * Seek a GD file stream by byte position (sectors of 2048 bytes).
 * origin 0: seek to an absolute byte position, resetting the buffered
 *           state and remembering the offset inside the sector.
 * origin 1: seek relative and return the resulting byte position.
 * Any other origin fails with -1.
 */
u32 fn_8c09733a(u32 param_1, u32 param_2, s32 param_3)
{
    GDFS file = (GDFS)(uintptr_t)param_1;
    s32 position = (s32)param_2;
    /* stream state words that follow g_screenReadPixelFn / g_libGripIconPvr */
    u32 *bufferedCount = (u32 *)((u8 *)&g_screenReadPixelFn + 0xd64);
    u32 *sectorOffset = (u32 *)((u8 *)&g_screenReadPixelFn + 0xd68);
    s32 *seekRemainder = (s32 *)((u8 *)g_libGripIconPvr + 0x274);

    if (param_3 == 0) {
        gdFsSeek(file, position >> SECTOR_SHIFT, 0);
        *bufferedCount = 0;
        *sectorOffset = 0;
        *seekRemainder = position % SECTOR_SIZE;
        return param_2;
    }

    if (param_3 == 1) {
        fn_8c097186(param_1, 0, position);
        return ((u32)gdFsTell(file) - 1u) * SECTOR_SIZE + *sectorOffset;
    }

    return 0xffffffffu;
}
