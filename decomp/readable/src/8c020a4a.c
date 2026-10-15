#include "game.h"

/* Plays anim_id on the entity with the given id (ENTITY_SELF for the current one; ENTITY_NONE does nothing).
 * anim_id 0 stops the entity's animation instead: its current and queued animations are cleared and the body is
 * stopped. */
void Entity_PlayAnimById(s32 id, s32 anim_id)
{
    GameWorld *world;
    Entity *entity;
    EntityExtBase *ext;

    if (id == ENTITY_NONE) {
        return;
    }
    if (id == ENTITY_SELF) {
        id = g_currentEntityId;
    }

    world = g_world;
    entity = world->entities[id - 1];
    ext = entity->ext.base;

    if (anim_id == 0) {
        ext->anim_current = 0;
        ENTITY_EXT_ANIM_QUEUED(ext) = 0;
        Body_SetAnimStopped(entity->body, 1);
        return;
    }

    Entity_SetAnim(entity, anim_id);
}
