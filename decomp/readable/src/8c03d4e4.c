#include "game.h"

/* An entity can be followed when it is not halted and its kind data word at 0x150 is set. */
static s32 Viewport_IsFollowable(const Entity *entity)
{
    if ((entity->state_flags & ENTITY_STATE_HALTED) != 0u) {
        return 0;
    }
    return ENTITY_EXT_VALUE_150(entity->ext.base) != 0u;
}

/* Returns the first followable entity among slots[from..to), or NULL. */
static Entity *Viewport_FindFollowable(Entity **slots, s32 from, s32 to)
{
    s32 i;

    for (i = from; i < to; i++) {
        if (Viewport_IsFollowable(slots[i])) {
            return slots[i];
        }
    }
    return NULL;
}

/* Moves viewport index on to the next followable unit of its list, after the one it follows (wrapping round).
 * Returns the unit it follows now, or NULL when none can be followed. */
Entity *Viewport_Update(s32 index)
{
    Viewport *vp = &g_viewports[index];
    Entity *current;
    Entity *next;
    s32 after;
    s32 i;

    if (vp->unit_count == 0) {
        return NULL;
    }

    current = vp->followed;
    after = vp->unit_count;
    if (current != NULL) {
        current->state_flags &= ~ENTITY_STATE_PLAYER;
        ENTITY_UNIT(current)->player = NULL;
        for (i = 0; i < vp->unit_count; i++) {
            if (vp->units[i] == current) {
                after = i + 1;
                break;
            }
        }
    }

    next = Viewport_FindFollowable(vp->units, after, vp->unit_count);
    if (next == NULL) {
        next = Viewport_FindFollowable(vp->units, 0, after);
    }
    if (next == NULL) {
        return NULL;
    }

    next->state_flags |= ENTITY_STATE_PLAYER;
    ENTITY_UNIT(next)->player = vp;
    if (next == current) {
        return current;
    }

    Viewport_ResetCamera(vp);
    Viewport_SetFollowMode(vp, next);
    vp->followed = next;
    vp->watched = NULL;
    Viewport_SnapCameraToMount(vp);
    return next;
}
