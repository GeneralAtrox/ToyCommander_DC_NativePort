#include "game.h"

/* The in-use viewport that is following ent (NULL matches a viewport with no followed entity). */
Viewport *Viewport_FindFollowing(const Entity *ent)
{
    Viewport *vp;
    s32 index;

    for (index = 0; index < VIEWPORT_COUNT; index++) {
        vp = &g_viewports[index];
        if ((vp->flags & VIEWPORT_IN_USE) != 0 && vp->followed == ent) {
            return vp;
        }
    }
    return 0;
}
