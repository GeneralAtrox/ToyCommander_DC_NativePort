#include "game.h"

/* Gives the body of entity entity_id (1-based) through *out, with its position zeroed. Entities of kind below 5
 * have no body: *out stays NULL and the result is 0. */
s32 MenuObj_Bind(s32 entity_id, RigidBody **out)
{
    GameWorld *world;
    Entity *entity;
    RigidBody *body;

    *out = NULL;
    if (entity_id <= 0) {
        return 0;
    }

    world = g_world;
    entity = world->entities[entity_id - 1];
    if (entity == NULL) {
        return 0;
    }
    if (entity->desc->kind < 5) {
        return 0;
    }

    body = entity->body;
    *out = body;
    body->xform.pos.x = 0.0f;
    body->xform.pos.y = 0.0f;
    body->xform.pos.z = 0.0f;
    return 1;
}
