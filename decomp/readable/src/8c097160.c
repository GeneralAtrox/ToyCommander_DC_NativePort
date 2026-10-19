#include "game.h"

/* Resets two state words, calls gdFsOpen(NULL, NULL) and stores a 32-byte
   aligned buffer address (inside the block after g_screenReadPixelFn). */
void fn_8c097160(void)
{
    u8 *screenBlock = (u8 *)&g_screenReadPixelFn;
    u8 *iconBlock = g_libGripIconPvr;
    u32 alignedBuffer;

    *(u32 *)(screenBlock + 0xd64) = 0;
    *(u32 *)(screenBlock + 0xd68) = 0;

    gdFsOpen(NULL, NULL);

    alignedBuffer = (u32)(uintptr_t)(screenBlock + 0x563) & ~0x1fu;
    *(u32 *)(iconBlock + 0x270) = alignedBuffer;
}
