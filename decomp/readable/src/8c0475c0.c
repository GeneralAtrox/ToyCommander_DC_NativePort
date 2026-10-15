#include "game.h"

/* True when the box overlaps the grid bounds. Written with > so that a NaN coordinate means no overlap. */
static s32 box_overlaps_grid(const SpatialGrid *grid, const Aabb *box)
{
    return grid->max.x > box->min.x && grid->max.y > box->min.y && grid->max.z > box->min.z
        && box->max.x > grid->min.x && box->max.y > grid->min.y && box->max.z > grid->min.z;
}

/* Damages one entity the explosion sphere touches, then pushes its body away from the contact point. */
static void explosion_hit_entity(Entity *source, Entity *entity, const Vec3 *center, CollSphere *sphere,
                                 s32 damage, f32 radius, f32 force)
{
    RigidBody *body = entity->body;
    UnitExt *unit = ENTITY_UNIT(entity);
    CollContact contact;
    Vec3 no_offset;
    Vec3 dir;
    Vec3 hit_point;
    Vec3 impulse;
    f32 hit_dist;
    f32 falloff;
    f32 strength;
    s32 damage_dealt;

    Vec3_Splat(&no_offset, 0.0f);
    if (Shape_ContactBody((Contact *)&contact, (const BodyShape *)sphere, (const Vec3 *)&no_offset, (const RigidBody *)(uintptr_t)((s32)(uintptr_t)body)) == 0u) {
        return;
    }
    unit->attacker = source;
    if (!(entity->state_flags & ENTITY_STATE_DAMAGEABLE)) {
        return;
    }

    Vec3_Sub(&dir, &contact.point, center);
    Vec3_NormalizeSafe((Vec3 *)&dir, (const Vec3 *)&dir);
    hit_dist = RigidBody_CastRay(body, &hit_point, center, &dir);

    if (radius > hit_dist) {
        /* A tiny radius counts as full strength (avoids dividing by almost zero). */
        if (EXPLOSION_MIN_RADIUS > radius) {
            falloff = 1.0f;
        } else {
            falloff = (radius - hit_dist) / radius;
        }
        if (!(entity->state_flags & ENTITY_STATE_INVULNERABLE)) {
            /* sh4_ftrc: SH-4 float-to-int conversion, which saturates where a C cast would not. */
            damage_dealt = sh4_ftrc((f32)damage * falloff);
            if (damage_dealt > 0) {
                Unit_NotifyAttacker(entity, source);
                Unit_RumbleOnDamage(entity, damage_dealt);
                unit->health -= damage_dealt;
                entity->state_flags |= ENTITY_STATE_HIT;
                ENTITY_HIT_TIME(entity) = g_gameTime;
            }
        }
    } else {
        /* Outside the radius the sphere only grazes the entity: a small fixed hit. */
        if (!(entity->state_flags & ENTITY_STATE_INVULNERABLE)) {
            Unit_RumbleOnDamage(entity, EXPLOSION_GRAZE_DAMAGE);
            Unit_NotifyAttacker(entity, source);
            unit->health -= EXPLOSION_GRAZE_DAMAGE;
            entity->state_flags |= ENTITY_STATE_HIT;
            ENTITY_HIT_TIME(entity) = g_gameTime;
        }
        falloff = EXPLOSION_GRAZE_FALLOFF;
    }

    if (body->flags & (RIGID_HELD | RIGID_DISABLED)) {
        return;
    }
    entity->event_flags |= ENTITY_EVENT_MOVED;
    body->flags &= ~RIGID_ASLEEP;

    strength = force * falloff * EXPLOSION_IMPULSE_SCALE;
    if (!(strength > 0.0f)) {
        return;
    }
    Vec3_MulScalar(&impulse, &contact.normal, strength);
    RigidBody_ApplyImpulse(body, &contact.point, &impulse);
}

/* Explosion at center with the given radius: every active entity (other than source) whose body touches the
 * sphere is damaged and pushed. Only the grid cells the sphere's box covers are searched. */
void Explosion_Apply(Entity *source, const Vec3 *center, s32 damage, f32 radius, f32 force)
{
    CollSphere sphere;
    Vec3 half_size;
    Aabb box;
    GridRange range;
    SpatialGrid *grid;
    GridCell *cells;
    GridLink *node;
    s32 dim_x;
    s32 layer_cells;
    s32 x;
    s32 y;
    s32 z;

    if (!(radius > 0.0f)) {
        return;
    }

    Sphere_Set(&sphere, center, radius);
    Vec3_Splat(&half_size, radius);
    Vec3_Sub(&box.min, center, &half_size);
    Vec3_Add(&box.max, center, &half_size);

    grid = WORLD_GRID(g_world);
    if (!box_overlaps_grid(grid, &box)) {
        return;
    }

    Grid_CellsFromBox(&range, &box);
    if (range.min_x == range.max_x || range.min_y == range.max_y || range.min_z == range.max_z) {
        return;
    }

    Grid_NewQuery();
    cells = grid->cells;
    dim_x = grid->dim_x;
    layer_cells = grid->dim_x * grid->dim_y;

    for (z = range.min_z; z < range.max_z; z++) {
        for (y = range.min_y; y < range.max_y; y++) {
            for (x = range.min_x; x < range.max_x; x++) {
                for (node = cells[x + y * dim_x + z * layer_cells].head; node != 0; node = node->next) {
                    Entity *entity;

                    if (node->type != GRID_LINK_ENTITY) {
                        continue;
                    }
                    entity = node->entity;
                    /* An entity is visited once per query: the stamp marks the query that saw it. */
                    if (ENTITY_GRID_STAMP(entity) == grid->stamp) {
                        continue;
                    }
                    ENTITY_GRID_STAMP(entity) = grid->stamp;
                    if (entity == source) {
                        continue;
                    }
                    if (entity->state_flags & ENTITY_STATE_HALTED) {
                        continue;
                    }
                    if (!(entity->state_flags & ENTITY_STATE_ACTIVE)) {
                        continue;
                    }
                    explosion_hit_entity(source, entity, center, &sphere, damage, radius, force);
                }
            }
        }
    }
}
