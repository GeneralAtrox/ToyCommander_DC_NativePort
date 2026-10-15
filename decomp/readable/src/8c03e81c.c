#include "game.h"

/* Updates every viewport that is in use (any VIEWPORT_IN_USE flag set). */
void Viewports_UpdateAll(void)
{
    s32 index;

    for (index = 0; index < VIEWPORT_COUNT; index++) {
        if ((g_viewports[index].flags & VIEWPORT_IN_USE) != 0u) {
            Viewport_Update(index);
        }
    }
}
