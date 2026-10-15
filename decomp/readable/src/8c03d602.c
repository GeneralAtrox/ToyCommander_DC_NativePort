#include "game.h"

/* The first in-use viewport whose entity list (count at +0x9c, entries from +0xa0) holds ent; NULL if none. */
static Viewport *Viewports_FindListing(Entity *ent)
{
    Viewport *vp;
    s32 vp_index;
    s32 list_index;
    s32 count;
    Entity **list;

    for (vp_index = 0; vp_index < VIEWPORT_COUNT; vp_index++) {
        vp = &g_viewports[vp_index];
        if ((vp->flags & VIEWPORT_IN_USE) == 0) {
            continue;
        }
        count = *(s32 *)((u8 *)vp + 0x9c);
        list = (Entity **)((u8 *)vp + 0xa0);
        for (list_index = 0; list_index < count; list_index++) {
            if (list[list_index] == ent) {
                return vp;
            }
        }
    }
    return NULL;
}

/* Moves the follow of the viewport that lists ent over to ent, and detaches the entity it followed before. */
void Viewports_DropEntity(Entity *ent)
{
    Viewport *vp;
    Entity *previous;

    vp = Viewports_FindListing(ent);
    if (vp == NULL) {
        return;
    }

    previous = VIEWPORT_ENTITY(vp);
    if (previous != NULL) {
        /* Kind data word 0x140: the viewport following the entity (not declared in the headers). */
        *(Viewport **)((u8 *)previous->ext.base + 0x140) = NULL;
        previous->state_flags &= ~ENTITY_STATE_PLAYER;
    }
    ent->state_flags |= ENTITY_STATE_PLAYER;

    Viewport_ResetCamera(vp);
    Viewport_SetFollowMode(vp, ent);

    VIEWPORT_ENTITY(vp) = ent;
    /* Viewport word 0x8c (not declared in the headers) is cleared. */
    *(s32 *)((u8 *)vp + 0x8c) = 0;
    *(Viewport **)((u8 *)ent->ext.base + 0x140) = vp;

    Viewport_SnapCameraToMount(vp);
}
