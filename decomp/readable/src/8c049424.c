#include "game.h"

/* Starts motion script script_id on an entity. The motion keeps mode + 1 in its flags. Unless the motion already
 * has a transform, it moves the entity's body. */
void Entity_StartMotion(s32 entity_id, s32 script_id, s32 mode)
{
    Entity *entity = g_world->entities[entity_id - 1];
    EntityMotion *motion = ENTITY_MOTION(entity);

    motion->flags = (u32)mode + 1u;
    motion->script_id = script_id;
    motion->code = g_world->scripts[script_id - 1];
    motion->pc = 0;
    motion->value_10 = -1;
    if (motion->xf == 0) {
        motion->xf = (Transform *)entity->body;
    }
}
