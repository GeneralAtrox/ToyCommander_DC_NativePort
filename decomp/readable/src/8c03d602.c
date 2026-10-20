#include "game.h"

/* Makes the first viewport that lists ent among its units follow it, and drops the viewport's previous unit. */
void Viewports_DropEntity(Entity *ent)
{
    s32 view_index;
    s32 unit_index;
    Viewport *vp;
    Entity *previous;

    for (view_index = 0; view_index < VIEWPORT_COUNT; view_index++) {
        vp = &g_viewports[view_index];
        if ((vp->flags & VIEWPORT_IN_USE) == 0u) {
            continue;
        }
        if (vp->unit_count <= 0) {
            continue;
        }
        for (unit_index = 0; unit_index < vp->unit_count; unit_index++) {
            if (vp->units[unit_index] != ent) {
                continue;
            }

            previous = vp->followed;
            if (previous != NULL) {
                ENTITY_UNIT(previous)->player = NULL;
                previous->state_flags &= ~ENTITY_STATE_PLAYER;
            }
            ent->state_flags |= ENTITY_STATE_PLAYER;

            Viewport_ResetCamera(vp);
            Viewport_SetFollowMode(vp, ent);

            vp->followed = ent;
            vp->watched = NULL;
            ENTITY_UNIT(ent)->player = vp;
            Viewport_SnapCameraToMount(vp);
            return;
        }
    }
}
