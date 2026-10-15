#include "game.h"

/* Sets the clip rectangle to the whole screen, records arg, and starts the scene.
 * arg == 0 does nothing and returns 0. */
s32 Pvr_BeginSceneFullClip(u32 arg)
{
    f32 maxX;
    f32 maxY;
    ClipRectFn clipRect;

    if (arg == 0) {
        return 0;
    }

    maxX = g_screenWidth - 1.0f;
    maxY = g_screenHeight - 1.0f;

    g_clipMinX = 0.0f;
    g_clipMinY = 0.0f;
    g_clipMaxX = maxX;
    g_clipMaxY = maxY;

    clipRect = g_clipRectFn;
    clipRect(sh4_ftrc(g_clipMinX), sh4_ftrc(g_clipMinY), sh4_ftrc(g_clipMaxX), sh4_ftrc(g_clipMaxY));

    g_beginSceneArg = arg;

    return Pvr_BeginScene();
}
