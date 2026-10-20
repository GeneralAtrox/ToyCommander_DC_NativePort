#include "game.h"

/* Opens a movie file with gdFsOpen and returns its handle. Clears two words in the screen
 * read-pixel area, then stores the 32-byte aligned address of that area for the grip icon. */
GDFS Sdk_MovieGdFsOpen(const char *path)
{
    u8 *screen = (u8 *)&g_screenReadPixelFn;
    u32 saved_pr;
    GDFS handle;
    u32 aligned_addr;

    saved_pr = 0u;
    *(u32 *)(screen + 0xd64) = 0u;
    *(u32 *)(screen + 0xd68) = 0u;

    handle = gdFsOpen(path, NULL);

    aligned_addr = (u32)(uintptr_t)(screen + 0x563) & ~0x1fu;
    *(u32 *)(g_libGripIconPvr + 0x270) = aligned_addr;

    return handle;
}
