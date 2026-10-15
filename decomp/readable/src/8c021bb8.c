#include "game.h"

/* Plays a sound at an entity's body; the position callback follows the body while the sound plays.
 * ENTITY_SELF means the current entity. Entities below ENTITY_KIND_MIN_ATTACH have no body and play nothing. */
s32 Entity_PlaySoundFollow(s32 entity_id, s32 sound)
{
    GameWorld *world;
    Entity *entity;
    RigidBody *body;
    const SoundDef *def;

    if (entity_id == ENTITY_NONE || sound == 0) {
        return 0;
    }
    if (entity_id == ENTITY_SELF) {
        entity_id = g_currentEntityId;
    }
    world = g_world;
    entity = world->entities[entity_id - 1];
    if (entity->desc->kind < ENTITY_KIND_MIN_ATTACH) {
        return 0;
    }
    body = entity->body;
    def = World_GetSoundDef(sound);
    return Sound_Play(def, &body->xform.pos, SOUND_POS_ENTITY, entity, 0.0f, 0);
}
