#include "game.h"

/* Points ref at the entity with the 1-based id entity_id and marks the reference as set. ENTITY_NONE clears
 * the joint's target instead. */
void EntityRef_Set(EntityRef *ref, s32 entity_id)
{
    GameWorld *world;
    Entity **entities;

    if (entity_id == ENTITY_NONE) {
        AimJoint_ClearTarget((AimJoint *)ref);
        return;
    }

    world = g_world;
    entities = world->entities;
    ref->flags = ref->flags | ENTITY_REF_SET;
    ref->entity = entities[entity_id - 1];
}
