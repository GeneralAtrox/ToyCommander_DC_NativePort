#include "game.h"

/* Gets the size of the current strip's sprite state into the two caller-supplied float outputs. */
void StripHead_GetTextureSize(f32 *width, f32 *height)
{
    u32 param_1 = (u32)(uintptr_t)width;
    u32 param_2 = (u32)(uintptr_t)height;
    (void)Lib_SpriteGetSize((LibSprite *)&g_curStripHead,
                            (f32 *)(uintptr_t)param_1,
                            (f32 *)(uintptr_t)param_2);
}
