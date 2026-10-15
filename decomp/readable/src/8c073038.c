#include "game.h"

/* Pushes the current clip rectangle (min x, min y, max x, max y) onto g_clipRectStack.
 * The stack is allocated on first use; if that allocation fails, nothing is pushed. */
void Lib_ClipRectPush(void)
{
    f32 rect[4];

    if (g_clipRectStack.data == NULL) {
        if (Lib_DynArrayInit(&g_clipRectStack, (s32)sizeof(rect), 5) == 0u) {
            return;
        }
    }

    rect[0] = g_clipMinX;
    rect[1] = g_clipMinY;
    rect[2] = g_clipMaxX;
    rect[3] = g_clipMaxY;

    (void)Lib_DynArrayPush(&g_clipRectStack, rect);
}
