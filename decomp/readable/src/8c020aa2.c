#include "game.h"

/* Queues anim_id on the entity with the given id (ENTITY_SELF is the current entity). Nothing happens for
 * ENTITY_NONE or for anim_id 0. */
void Entity_QueueAnimById(s32 id, s32 anim_id)
{
    GameWorld *world;
    Entity *entity;

    if (id == ENTITY_NONE) {
        return;
    }
    if (anim_id == 0) {
        return;
    }
    if (id == ENTITY_SELF) {
        id = g_currentEntityId;
    }
    world = g_world;
    entity = world->entities[id - 1];
    Entity_QueueAnim(entity, anim_id);
}
