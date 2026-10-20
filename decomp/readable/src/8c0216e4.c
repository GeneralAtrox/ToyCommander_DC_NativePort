#include "game.h"

/* The value_08 word of the viewport that follows entity id, or 0 when the entity is not a unit being viewed. */
u32 Entity_GetViewField8(s32 id)
{
    Entity *ent;
    Viewport *view;

    if (id == ENTITY_NONE) {
        return 0;
    }
    if (id == ENTITY_SELF) {
        id = g_currentEntityId;
    }

    ent = g_world->entities[id - 1];
    if (ent->desc->kind <= ENTITY_KIND_UNIT) {
        return 0;
    }
    if (ent->ext.b->value_144 <= 0) {
        return 0;
    }
    if ((ent->state_flags & ENTITY_STATE_HALTED) != 0) {
        return 0;
    }

    view = Viewport_FindFollowing(ent);
    if (view == NULL) {
        return 0;
    }
    return view->value_08;
}
