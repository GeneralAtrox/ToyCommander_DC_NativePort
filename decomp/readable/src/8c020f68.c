#include "game.h"

/* Sets the attached entity id of a unit (kind 10..12). Attach 0 detaches it: the two f32 words are cleared and
 * ENTITY_STATE_ATTACHED is dropped. A positive id sets the flag; other values only store the id. */
void Entity_SetAttach(s32 entity_id, s32 attach_id)
{
    GameWorld *world;
    Entity *entity;
    const EntityDesc *desc;
    EntityExtBase *ext;
    s32 id;

    if (entity_id == ENTITY_NONE) {
        return;
    }
    if (entity_id == ENTITY_SELF) {
        id = g_currentEntityId;
    } else {
        id = entity_id;
    }

    world = g_world;
    entity = world->entities[id - 1];
    desc = entity->desc;
    if (desc->kind != UNIT_KIND_K10 && desc->kind != UNIT_KIND_K11 && desc->kind != UNIT_KIND_K12) {
        return;
    }

    ext = entity->ext.base;
    if ((entity->state_flags & ENTITY_STATE_ATTACHED) != 0 && attach_id == 0) {
        ENTITY_EXT_F15C(ext) = 0.0f;
        ENTITY_EXT_F160(ext) = 0.0f;
        ext->attach_id = 0;
        entity->state_flags &= ~ENTITY_STATE_ATTACHED;
        return;
    }

    ext->attach_id = attach_id;
    if (attach_id > 0) {
        entity->state_flags |= ENTITY_STATE_ATTACHED;
    }
}
