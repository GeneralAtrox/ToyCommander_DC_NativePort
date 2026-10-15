#include "game.h"

/* Plays a sound at the body position of an entity. Nothing plays for no entity, no sound, an entity without
 * an attached body, or while sounds are muted. */
void Entity_PlaySound(s32 entity_id, s32 sound)
{
    GameWorld *world;
    Entity *entity;
    const Vec3 *pos;
    const SoundDef *def;
    s32 id;

    if (entity_id == ENTITY_NONE || sound == 0) {
        return;
    }

    id = entity_id;
    if (id == ENTITY_SELF) {
        id = g_currentEntityId;
    }

    world = g_world;
    entity = world->entities[id - 1];
    if (entity->desc->kind < ENTITY_KIND_MIN_ATTACH) {
        return;
    }

    pos = &entity->body->xform.pos;
    if (g_worldSoundsMuted != 0) {
        return;
    }

    def = World_GetSoundDef(sound);
    (void)Sound_Play(def, pos, NULL, NULL, 0.0f, 1);
}
