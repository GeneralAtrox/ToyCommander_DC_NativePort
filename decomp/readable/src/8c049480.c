#include "game.h"

/* Ends an entity's script motion: the motion state moves to ENTITY_MOTION_PREV and the live one is cleared.
 * Undoes what the motion did to the body and to the kind data. */
void Entity_EndMotion(s32 entity_id)
{
    Entity *entity = g_world->entities[entity_id - 1];
    RigidBody *body;
    EntityExtBase *ext;
    u32 flags;

    Mem_Copy(ENTITY_MOTION_PREV(entity), ENTITY_MOTION(entity), ENTITY_MOTION_SIZE);
    Mem_Zero(ENTITY_MOTION(entity), ENTITY_MOTION_SIZE);

    flags = entity->state_flags;
    if ((flags & ENTITY_STATE_MOTION_BODY) != 0u) {
        body = entity->body;
        body->flags &= ~RIGID_DISABLED;
    }

    if ((flags & ENTITY_STATE_HALTED_A) != 0u) {
        ext = entity->ext.base;
        ENTITY_EXT_F15C(ext) = 0.0f;
        ENTITY_EXT_F160(ext) = 0.0f;
    }
}
