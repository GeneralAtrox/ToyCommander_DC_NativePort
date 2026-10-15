#include "game.h"

/* Returns the field at Viewport + 0x8 of the viewport that follows entity id, or 0 when the entity is not a
 * list B kind, is halted, or no viewport follows it. */
u32 Entity_GetViewField8(s32 id)
{
    GameWorld *world;
    Entity *ent;
    EntityExtBase *ext;
    Viewport *viewport;

    if (id == ENTITY_NONE) {
        return 0;
    }
    if (id == ENTITY_SELF) {
        id = g_currentEntityId;
    }

    world = g_world;
    ent = world->entities[id - 1];

    /* Only kinds 10 to 12 (list B) are viewed. */
    if (ent->desc->kind <= 9) {
        return 0;
    }

    /* Word 0x144 of the kind data is not declared in EntityExtBase; it is a count that must be positive. */
    ext = ent->ext.base;
    if (*(s32 *)((u8 *)ext + 0x144) <= 0) {
        return 0;
    }

    if ((ent->state_flags & ENTITY_STATE_HALTED) != 0) {
        return 0;
    }

    viewport = Viewport_FindFollowing(ent);
    if (!viewport) {
        return 0;
    }
    return *(u32 *)((u8 *)viewport + 0x8);
}
