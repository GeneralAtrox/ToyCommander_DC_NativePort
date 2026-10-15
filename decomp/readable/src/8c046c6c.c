#include "game.h"

/* A denormal counts as a signed zero (FPSCR.DN), so a comparison sees it as 0. */
static f32 Float_FlushDenormal(f32 v)
{
    u32 bits = *(u32 *)&v;

    if ((bits & 0x7f800000u) == 0) {
        return 0.0f;
    }
    return v;
}

/* An entity a ray may hit: not the ignored one, and not halted but active. Bit 0x20 (ENTITY_STATE_DAMAGEABLE in
 * s06.h) also rules it out. */
static s32 Entity_CanRayHit(const Entity *entity, const Entity *ignore)
{
    u32 flags;

    if (entity == ignore) {
        return 0;
    }
    flags = entity->state_flags;
    if ((flags & ENTITY_STATE_HALTED) != 0) {
        return 0;
    }
    if ((flags & ENTITY_STATE_ACTIVE) == 0) {
        return 0;
    }
    if ((flags & 0x20u) != 0) {
        return 0;
    }
    return 1;
}

/* Tests the entities of grid cell (x, y, z) against the ray in q and keeps the nearest hit in q. Returns 0 when
 * that nearest hit lies in this cell, 1 otherwise. */
s32 GridCell_RayHitScenery(s32 x, s32 y, s32 z, GridQuery *q)
{
    SpatialGrid *grid = g_world->mem.grid;
    u32 dim_x = (u32)grid->dim_x;
    u32 dim_y = (u32)grid->dim_y;
    u32 cell_index = (u32)x + (u32)y * dim_x + (u32)z * dim_x * dim_y;
    GridCell *cell = &grid->cells[cell_index];
    Entity *ignore = q->ignore;
    GridLink *link;
    Entity *best_entity = NULL;
    f32 best_dist = q->hit_dist;
    Vec3 best_hit = q->hit_pos;
    Vec3 hit = {0};
    s32 hit_cell[3] = {0};

    for (link = cell->head; link != NULL; link = link->next) {
        Entity *entity;
        f32 dist;

        if (link->type != GRID_LINK_ENTITY) {
            continue;
        }
        entity = link->entity;
        if (entity->grid_stamp == grid->stamp) {
            continue;
        }
        entity->grid_stamp = grid->stamp;
        if (!Entity_CanRayHit(entity, ignore)) {
            continue;
        }

        dist = RigidBody_CastRay(entity->body, &hit, &q->origin, &q->dir);
        if (Float_FlushDenormal(best_dist) > Float_FlushDenormal(dist)) {
            best_dist = dist;
            best_hit = hit;
            best_entity = entity;
        }
    }

    if (best_entity != NULL && Float_FlushDenormal(q->hit_dist) > Float_FlushDenormal(best_dist)) {
        q->hit_pos = best_hit;
        q->hit_dist = best_dist;
        q->hit = (u32)(uintptr_t)best_entity;
    }

    if (q->hit == 0) {
        return 1;
    }

    Grid_CellOfPoint(hit_cell, &q->hit_pos);
    if (hit_cell[0] == x && hit_cell[1] == y && hit_cell[2] == z) {
        return 0;
    }
    return 1;
}
