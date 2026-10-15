#include "game.h"

/* Line of sight from the entity's point to the target's body: walks the grid cells along the ray and returns 1
 * when the first entity hit is the target. */
s32 Entity_HasLineOfSight(s32 entity_id, s32 point, s32 target_id)
{
    GameWorld *world;
    Entity **entities;
    Entity *entity;
    Entity *target;
    RigidBody *target_body;
    SpatialGrid *grid;
    Transform from;
    Vec3 delta;
    Vec3 dir;
    f32 dist_sq;
    f32 inv_dist;
    f32 dist;
    GridQuery query = { 0 };

    if (entity_id == ENTITY_NONE || target_id == ENTITY_NONE) {
        return 0;
    }
    if (entity_id == ENTITY_SELF) {
        entity_id = g_currentEntityId;
    }

    world = g_world;
    entities = world->entities;
    entity = entities[entity_id - 1];
    if (entity->desc->kind < ENTITY_KIND_MIN_TARGET) {
        return 0;
    }
    target = entities[target_id - 1];
    if (target->desc->kind < ENTITY_KIND_MIN_TARGET) {
        return 0;
    }

    grid = world->mem.grid;
    grid->stamp += 1u;

    RigidBody_GetPointTransform(&from, entity->body, point);
    target_body = target->body;
    delta.x = target_body->xform.pos.x - from.pos.x;
    delta.y = target_body->xform.pos.y - from.pos.y;
    delta.z = target_body->xform.pos.z - from.pos.z;

    dist_sq = Vec3_LengthSq(&delta);
    inv_dist = sh4_fsrra(dist_sq);
    dist = dist_sq * inv_dist;
    dir.x = delta.x * inv_dist;
    dir.y = delta.y * inv_dist;
    dir.z = delta.z * inv_dist;

    query.ignore = entity;
    query.origin = from.pos;
    query.dir = dir;
    query.max_dist = dist;
    query.hit_dist = dist;
    query.hit = 0u;

    grid->stamp += 1u;
    Grid_WalkRayCells(&grid->min, &grid->cell_size, grid->dim_x, grid->dim_y,
                      query.origin.x, query.origin.y, query.origin.z,
                      query.dir.x, query.dir.y, query.dir.z,
                      grid->dim_z, GRID_CELL_SIGHT, &query, dist);

    return query.hit == (u32)(uintptr_t)target;
}
