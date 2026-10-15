#include "game.h"

/* Starts the effect effect on a point of an entity's body. Entities of kind 5 and up have a body. */
void Entity_SpawnEffectAtPoint(s32 entity_id, s32 effect, s32 point)
{
    GameWorld *world;
    Entity *entity;
    RigidBody *body;
    const EffectDef *def;

    if (entity_id == ENTITY_SELF) {
        entity_id = g_currentEntityId;
    }
    if (entity_id == ENTITY_NONE || effect == 0) {
        return;
    }
    world = g_world;
    entity = world->entities[entity_id - 1];
    if (entity->desc->kind < 5) {
        return;
    }
    body = entity->body;
    def = World_GetEffectDef(effect);
    if (def == NULL) {
        return;
    }
    Effect_Spawn(def, (u32)(uintptr_t)body->model, &body->xform, body, (u32)point, 0u,
                 EFFECT_POS_BODY_POINT);
}
