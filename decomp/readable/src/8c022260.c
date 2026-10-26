#include "game.h"

/* Moves entity `id` to `distance` from entity `other_id`, along the direction it already has from `other_id`.
 * Does nothing if either id is missing, the distance is not positive (this also rejects NaN), or either
 * entity has no body. */
void Entity_SetDistanceFrom(s32 id, s32 other_id, f32 distance)
{
    Entity **entities;
    Entity *entity;
    Entity *other;
    Vec3 *pos;
    Vec3 *other_pos;
    Vec3 dir;

    if (id == ENTITY_NONE) {
        return;
    }
    if (other_id == ENTITY_NONE) {
        return;
    }
    if (!(distance > 0.0f)) {
        return;
    }

    if (id == ENTITY_SELF) {
        id = g_currentEntityId;
    }

    entities = g_world->entities;
    entity = entities[id - 1];
    if (entity->desc->kind < 4) {
        return;
    }
    other = entities[other_id - 1];
    if (other->desc->kind < 4) {
        return;
    }

    pos = &entity->body->xform.pos;
    other_pos = &other->body->xform.pos;

    dir.x = pos->x - other_pos->x;
    dir.y = pos->y - other_pos->y;
    dir.z = pos->z - other_pos->z;
    Vec3_Normalize(&dir, &dir);

    pos->x = sh4_fmac(distance, dir.x, other_pos->x);
    pos->y = sh4_fmac(distance, dir.y, other_pos->y);
    pos->z = sh4_fmac(distance, dir.z, other_pos->z);
}
