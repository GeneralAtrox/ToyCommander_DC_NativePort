#include "game.h"

/* Runs the collision test for each active, unhalted entity on list B whose body is not disabled. An entity that
 * hits nothing keeps a copy of its body transform as its last safe transform. */
void World_CollideListB(void)
{
    GameWorld *world = g_world;
    Entity *entity;
    EntityExtB *ext;

    if (world->list_b_count == 0) {
        return;
    }
    entity = world->list_b;
    while (entity != NULL) {
        ext = entity->ext.b;
        if ((entity->state_flags & ENTITY_STATE_HALTED) == 0) {
            if ((entity->state_flags & ENTITY_STATE_ACTIVE) != 0) {
                RigidBody *body = entity->body;

                if ((body->flags & RIGID_DISABLED) == 0) {
                    g_world->mem.grid->stamp++;
                    if (Entity_CollideBodies(entity, 1) == 0) {
                        Mem_Copy(&entity->safe_xf, body, sizeof(Transform));
                    }
                }
            }
        }
        entity = ext->next;
    }
}
