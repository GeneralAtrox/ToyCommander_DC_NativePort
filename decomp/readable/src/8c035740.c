#include "game.h"

/* Walks list A: re-initialises each body's inertia and resets the entity. */
void Physics_ResetListA(void)
{
    Entity *entity;
    EntityExtA *ext;

    entity = g_world->list_a;
    while (entity != NULL) {
        ext = entity->ext.a;
        RigidBody_InitInertia(entity->body);
        Entity_ResetBody(entity);
        entity = ext->next;
    }
}
