#include "game.h"

/* Starts the motion script of an entity, in the mode its kind uses: kind 10 runs mode 0, kinds 11 and 12 mode 2.
 * Other kinds (and the id ENTITY_NONE or a zero script) do nothing. */
void Entity_StartMotionByKind(s32 entity_id, s32 script_id)
{
    GameWorld *world;
    Entity *entity;
    s32 kind;
    s32 mode;

    if (entity_id == ENTITY_NONE) {
        return;
    }
    if (script_id == 0) {
        return;
    }
    if (entity_id == ENTITY_SELF) {
        entity_id = g_currentEntityId;
    }

    world = g_world;
    entity = world->entities[entity_id - 1];
    kind = entity->desc->kind;

    if (kind == ENTITY_KIND_UNIT_K10) {
        mode = 0;
    } else if (kind == ENTITY_KIND_UNIT_K11 || kind == ENTITY_KIND_UNIT_K12) {
        mode = 2;
    } else {
        return;
    }

    Entity_StartMotion(entity_id, script_id, mode);
}
