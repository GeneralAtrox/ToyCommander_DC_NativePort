#include "game.h"

/* Sets the viewport's watched entity to the target in view of the unit it follows. A viewport that is not in use,
 * follows no unit, or follows an unarmed unit watches nothing. */
static void Viewport_UpdateWatchedTarget(Viewport *vp)
{
    if ((vp->flags & VIEWPORT_IN_USE) == 0u) {
        vp->watched = NULL;
        return;
    }
    if (vp->followed == NULL) {
        vp->watched = NULL;
        return;
    }
    if (Unit_IsUnarmed(vp->followed) == 0) {
        vp->watched = NULL;
        return;
    }
    vp->watched = Unit_FindTargetInView(vp->followed);
}

/* Refreshes the watched target of every viewport. */
void Viewports_UpdateTargets(void)
{
    s32 i;

    for (i = 0; i < VIEWPORT_COUNT; i++) {
        Viewport_UpdateWatchedTarget(&g_viewports[i]);
    }
}
