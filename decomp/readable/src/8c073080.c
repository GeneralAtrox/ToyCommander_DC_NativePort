#include "game.h"

/* Pops the top clip rect (minX, minY, maxX, maxY) off the clip stack, makes it the current clip rect,
 * and passes its corners to the clip callback as integers (and as floats). Does nothing if the stack is empty. */
void Lib_ClipRectPop(void)
{
    f32 rect[4] = {0};
    f32 minX;
    f32 minY;
    f32 maxX;
    f32 maxY;
    void (*clipRect)(s32, s32, s32, s32, f32, f32, f32, f32);

    if (Lib_DynArrayPop(&g_clipRectStack, rect) == 0) {
        return;
    }

    minX = rect[0];
    minY = rect[1];
    maxX = rect[2];
    maxY = rect[3];

    g_clipMinX = minX;
    g_clipMinY = minY;
    g_clipMaxX = maxX;
    g_clipMaxY = maxY;

    clipRect = (void (*)(s32, s32, s32, s32, f32, f32, f32, f32))g_clipRectFn;
    clipRect((s32)sh4_ftrc(minX),
             (s32)sh4_ftrc(minY),
             (s32)sh4_ftrc(maxX),
             (s32)sh4_ftrc(maxY),
             minX,
             minY,
             maxX,
             maxY);
}
