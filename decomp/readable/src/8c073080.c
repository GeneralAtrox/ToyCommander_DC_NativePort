#include "game.h"

/* Pops the top clip rect (minX, minY, maxX, maxY) off the clip stack, makes it the current clip rect,
 * and passes its corners to the clip callback as integers. Does nothing if the stack is empty. */
void Lib_ClipRectPop(void)
{
    f32 rect[4] = {0};
    ClipRectFn clipRect;

    if (Lib_DynArrayPop(&g_clipRectStack, rect) == 0) {
        return;
    }

    g_clipMinX = rect[0];
    g_clipMinY = rect[1];
    g_clipMaxX = rect[2];
    g_clipMaxY = rect[3];

    clipRect = g_clipRectFn;
    clipRect((s32)sh4_ftrc(g_clipMinX),
             (s32)sh4_ftrc(g_clipMinY),
             (s32)sh4_ftrc(g_clipMaxX),
             (s32)sh4_ftrc(g_clipMaxY));
}
