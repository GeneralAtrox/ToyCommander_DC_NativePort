#include "game.h"

/* A grid entity in the projectile's cells. Each entity is tested once per grid query (its grid stamp). */
static s32 Projectile_CollideEntity(Projectile *p, SpatialGrid *grid, Entity *other, Contact *contact)
{
    RigidBody *body;

    if (other->grid_stamp == grid->stamp) {
        return 0;
    }
    other->grid_stamp = grid->stamp;

    /* The owner is not hit during the first 2000 ticks of the flight. */
    if (other == p->owner && g_gameTime < p->launch_time + 2000u) {
        return 0;
    }
    /* Without dynamics, only bodies (kind 7 and up) are hit. */
    if ((p->flags & PROJECTILE_DYNAMICS) == 0u && other->desc->kind < ENTITY_KIND_FIRST_BODY) {
        return 0;
    }
    if ((other->state_flags & ENTITY_STATE_HALTED) != 0u) {
        return 0;
    }
    if ((other->state_flags & ENTITY_STATE_ACTIVE) == 0u) {
        return 0;
    }
    body = other->body;
    if (body->model == NULL) {
        return 0;
    }
    other->ext.base->last_projectile = p;
    if (RigidBody_FindContact(contact, PROJECTILE_BODY(p), body) == 0u) {
        return 0;
    }
    Projectile_Hit(p, other, &contact->point);
    return 1;
}

/* Another projectile in the projectile's cells. A mine goes off when p is within its weapon range; any other
 * projectile with a mesh is hit when the two touch. */
static s32 Projectile_CollideProjectile(Projectile *p, Projectile *other, Contact *contact)
{
    f32 dist;
    f32 range;

    if (other == p) {
        return 0;
    }
    if ((other->flags & PROJECTILE_PENDING) != 0u) {
        return 0;
    }
    if ((other->flags & PROJECTILE_MINE) != 0u) {
        dist = sh4_fsqrt_rm(Vec3_DistanceSq(&p->xform.pos, &other->xform.pos));
        range = WeaponDef_GetRange(other->def, other->level);
        if (dist > range) {
            return 0;
        }
        contact->point = other->xform.pos;
        Projectile_PlayImpactFx(p, NULL, &contact->point);
        Projectile_PlayImpactFx(other, NULL, &contact->point);
        Projectile_Free(p);
        Projectile_Free(other);
        return 1;
    }
    if (other->mesh == NULL) {
        return 0;
    }
    if (RigidBody_FindContact(contact, PROJECTILE_BODY(p), PROJECTILE_BODY(other)) == 0u) {
        return 0;
    }
    Projectile_PlayImpactFx(p, NULL, &contact->point);
    Projectile_PlayImpactFx(other, NULL, &contact->point);
    Projectile_Free(p);
    Projectile_Free(other);
    return 1;
}

/* Tests a projectile against the entities and projectiles in the spatial grid cells its node covers. Returns 1
 * after the first hit (the impact is already reported), 0 when it hit nothing. */
s32 Projectile_Collide(Projectile *p)
{
    Contact contact;
    SpatialGrid *grid;
    GridRange *range;
    GridCell *cell;
    GridLink *link;
    s32 x;
    s32 y;
    s32 z;
    u32 plane_cells;
    u32 index;

    if (p->mesh == NULL) {
        return 0;
    }
    if (p->grid.cells[0] == GRID_CELL_NONE) {
        return 0;
    }

    grid = g_world->mem.grid;
    range = GRID_NODE_RANGE(&p->grid);
    grid->stamp += 1u;
    plane_cells = (u32)grid->dim_x * (u32)grid->dim_y;

    for (z = range->min_z; z < range->max_z; z++) {
        for (y = range->min_y; y < range->max_y; y++) {
            for (x = range->min_x; x < range->max_x; x++) {
                index = (u32)x + (u32)y * (u32)grid->dim_x + (u32)z * plane_cells;
                cell = &grid->cells[index];
                for (link = cell->head; link != NULL; link = link->next) {
                    if (link->type == GRID_LINK_ENTITY) {
                        if (Projectile_CollideEntity(p, grid, link->entity, &contact)) {
                            return 1;
                        }
                    } else if (link->type == GRID_LINK_PROJECTILE) {
                        if (Projectile_CollideProjectile(p, (Projectile *)link->entity, &contact)) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}
