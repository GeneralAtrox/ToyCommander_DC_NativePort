#include "game.h"

/* Returns 1 when a viewport that is in use is watching ent, else 0. */
s32 Viewport_IsWatching(const Entity *ent)
{
    s32 i;

    for (i = 0; i < VIEWPORT_COUNT; i++) {
        Viewport *vp = &g_viewports[i];

        if ((vp->flags & VIEWPORT_IN_USE) != 0 && vp->watched == ent) {
            return 1;
        }
    }
    return 0;
}
