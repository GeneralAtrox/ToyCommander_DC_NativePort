#include "game.h"

/* Spawns a material zone's effect at the hit point and plays the zone's sound. */
static void Tracer_PlayZoneFx(const WeaponZoneLevel *fx, const Vec3 *hit)
{
    Transform xf;

    if (fx->effect != 0) {
        xf.pos = *hit;
        Mat3_SetScale(&xf.rot, 1.0f);
        Effect_Spawn(World_GetEffectDef(fx->effect), 0, &xf, NULL, 0, 0, NULL);
    }
    if (fx->sound != 0 && g_worldSoundsMuted == 0) {
        Sound_Play(World_GetSoundDef(fx->sound), hit, NULL, NULL, 0.0f, 1);
    }
}

/* Ray-walk cell test for a tracer shot. The query's first word is the tracer being fired. Records the nearest
 * entity, projectile or material zone hit in this cell that is nearer than the query's hit so far. Returns 0 when
 * the query's nearest hit lies in cell (x, y, z), 1 otherwise. */
s32 Tracer_TestCell(s32 x, s32 y, s32 z, GridQuery *query)
{
    WorldItemC *tracer = (WorldItemC *)query->ignore;
    SpatialGrid *grid = g_world->mem.grid;
    GridCell *cell = &grid->cells[x + y * grid->dim_x + z * grid->dim_x * grid->dim_y];
    GridLink *link;
    Entity *hit_entity = NULL;
    Projectile *hit_projectile = NULL;
    Vec3 best_pos = {0.0f, 0.0f, 0.0f};
    Vec3 cast_pos = {0.0f, 0.0f, 0.0f};
    Vec3 origin_local;
    s32 *hit_cell;
    const WeaponZoneLevel *zone_fx;
    f32 best_dist = query->hit_dist;
    f32 dist;

    /* Entities and projectiles in the cell. */
    for (link = cell->head; link != NULL; link = link->next) {
        if (link->type == GRID_LINK_ENTITY) {
            Entity *ent = link->entity;

            if (ent->grid_stamp != grid->stamp) {
                ent->grid_stamp = grid->stamp;
                /* The tracer's shooter (word 0x04 of the tracer) is never hit. */
                if (ent != *(Entity **)((u8 *)tracer + 0x04)
                    && (ent->state_flags & ENTITY_STATE_HALTED) == 0
                    && (ent->state_flags & ENTITY_STATE_ACTIVE) != 0) {
                    dist = RigidBody_CastRay(ent->body, &cast_pos, &query->origin, &query->dir);
                    if (best_dist > dist) {
                        hit_entity = ent;
                        hit_projectile = NULL;
                        best_dist = dist;
                        best_pos = cast_pos;
                    }
                }
            }
        } else if (link->type == GRID_LINK_PROJECTILE) {
            Projectile *proj = (Projectile *)link->entity;

            if ((proj->flags & PROJECTILE_PENDING) == 0) {
                dist = RigidBody_CastRay(PROJECTILE_BODY(proj), &cast_pos, &query->origin, &query->dir);
                if (best_dist > dist) {
                    hit_entity = NULL;
                    hit_projectile = proj;
                    best_dist = dist;
                    best_pos = cast_pos;
                }
            }
        }
    }

    /* Material zones in the cell. The first zone hit nearer than the best so far ends the search. */
    for (link = cell->occluders; link != NULL; link = link->next) {
        if (link->type == GRID_LINK_ZONE) {
            GridObject *obj = (GridObject *)link->entity;

            if (obj->unknown_00 != grid->stamp) {
                obj->unknown_00 = grid->stamp;
                if (obj->zone->kind == ZONE_KIND_MATERIAL) {
                    Zone *zone = obj->zone;

                    origin_local.x = query->origin.x - zone->origin.x;
                    origin_local.y = query->origin.y - zone->origin.y;
                    origin_local.z = query->origin.z - zone->origin.z;
                    dist = Shape_RayHit(&cast_pos, &origin_local, &query->dir, ZONE_SHAPES(zone));
                    if (best_dist > dist) {
                        cast_pos.x = cast_pos.x + zone->origin.x;
                        cast_pos.y = cast_pos.y + zone->origin.y;
                        cast_pos.z = cast_pos.z + zone->origin.z;
                        zone_fx = WeaponDef_GetZoneFx((const WeaponDef *)(uintptr_t)tracer->arg_0c,
                                                      zone->data.material, tracer->arg_10);
                        if (zone_fx != NULL) {
                            Tracer_PlayZoneFx(zone_fx, &cast_pos);
                        }
                        break;
                    }
                }
            }
        }
    }

    /* Keep the candidate only if it is nearer than the query's current hit. */
    if (hit_entity != NULL || hit_projectile != NULL) {
        if (query->hit_dist > best_dist) {
            query->hit = (u32)(uintptr_t)hit_entity;
            *(u32 *)((u8 *)query + 0x34) = (u32)(uintptr_t)hit_projectile;
            query->hit_dist = best_dist;
            query->hit_pos = best_pos;
        }
    }

    /* A hit (from this call or an earlier one) counts as "in this cell" when the cell of the hit point is (x, y, z). */
    if (query->hit == 0 && *(u32 *)((u8 *)query + 0x34) == 0) {
        return 1;
    }
    /* The cell is written over origin_local's storage, as the original does; the ray origin is no longer needed. */
    hit_cell = (s32 *)&origin_local;
    Grid_CellOfPoint(hit_cell, &query->hit_pos);
    if (hit_cell[0] != x || hit_cell[1] != y || hit_cell[2] != z) {
        return 1;
    }
    return 0;
}
