#include "game.h"

/* Hits one entity caught by an explosion: damage, then an impulse away from the centre. */
static void Explosion_HitEntity(Entity *source, Entity *ignore, const Vec3 *center, const ExplosionDesc *desc, const CollSphere *sphere, Entity *entity)
{
    const f32 point_radius = 0.0001f;
    const f32 graze_scale = 0.099999994f;
    const f32 impulse_per_scale = 2.5e-05f;
    const f32 steered_scale = 0.25f;
    Vec3 no_offset;
    Contact contact;
    Vec3 hit;
    Vec3 dir;
    Vec3 impulse;
    RigidBody *body;
    UnitExt *unit;
    Entity *attacker;
    f32 fraction;
    f32 scale;
    f32 impulse_scale;
    s32 dealt;

    Vec3_Splat(&no_offset, 0.0f);
    body = entity->body;
    if (entity != ignore) {
        if (Shape_ContactBody(&contact, (const BodyShape *)sphere, &no_offset, body) == 0) {
            return;
        }
    }

    unit = entity->ext.unit;
    /* Entity word 0x1bc is not declared in Entity yet. */
    attacker = *(Entity **)((u8 *)source + 0x1bc);
    unit->attacker = attacker;

    if (!(entity->state_flags & ENTITY_STATE_DAMAGEABLE)) {
        return;
    }

    if (entity != ignore) {
        Vec3_Sub(&dir, &contact.point, center);
        Vec3_NormalizeSafe(&dir, &dir);
        fraction = RigidBody_CastRay(body, &hit, center, &dir);
    } else {
        fraction = 0.0f;
    }

    if (fraction > desc->radius) {
        if (!(entity->state_flags & ENTITY_STATE_INVULNERABLE)) {
            Unit_RumbleOnDamage(ignore, 10);
            Unit_NotifyAttacker(entity, attacker);
            unit->health -= 10;
            entity->state_flags |= ENTITY_STATE_HIT;
            entity->hit_time = g_gameTime;
        }
        scale = graze_scale;
    } else {
        if (point_radius > desc->radius) {
            scale = 1.0f;
        } else {
            scale = (desc->radius - fraction) / desc->radius;
        }
        if (!(entity->state_flags & ENTITY_STATE_INVULNERABLE)) {
            dealt = (s32)sh4_ftrc((f32)desc->damage * scale);
            if (dealt > 0) {
                Unit_RumbleOnDamage(entity, dealt);
                Unit_NotifyAttacker(entity, attacker);
                unit->health -= dealt;
                entity->state_flags |= ENTITY_STATE_HIT;
                entity->hit_time = g_gameTime;
            }
        }
    }

    if (body->flags & (RIGID_HELD | RIGID_DISABLED)) {
        return;
    }
    entity->event_flags |= ENTITY_EVENT_MOVED;
    body->flags &= ~RIGID_ASLEEP;

    impulse_scale = scale * impulse_per_scale;
    if (!(impulse_scale > 0.0f)) {
        return;
    }
    if ((entity->state_flags & ENTITY_STATE_STEERED) && unit->meter_shown > 0) {
        impulse_scale = impulse_scale * steered_scale;
    }

    if (entity == ignore) {
        /* The ignored entity is pushed along the vector stored just after the centre. */
        Vec3_MulScalar(&impulse, center + 1, impulse_scale);
        RigidBody_ApplyImpulse(body, center, &impulse);
    } else {
        Vec3_MulScalar(&impulse, &contact.normal, impulse_scale);
        RigidBody_ApplyImpulse(body, &contact.point, &impulse);
    }
}

/* True when the box overlaps the grid's bounds (strict on every face). */
static int Explosion_BoxInGrid(const SpatialGrid *grid, const Aabb *box)
{
    return grid->max.x > box->min.x
        && grid->max.y > box->min.y
        && grid->max.z > box->min.z
        && box->max.x > grid->min.x
        && box->max.y > grid->min.y
        && box->max.z > grid->min.z;
}

/* Explosion at center: every entity in the grid cells under the blast box is hit once per query. */
void Explosion_ApplyDesc(Entity *source, Entity *ignore, const Vec3 *center, const ExplosionDesc *desc, f32 unused_fr4, f32 pass_fr5)
{
    GameWorld *world;
    SpatialGrid *grid;
    CollSphere sphere;
    Vec3 extent;
    Aabb box;
    GridRange range;
    GridLink *link;
    s32 dim_x;
    s32 dim_y;
    s32 x;
    s32 y;
    s32 z;
    s32 cell_index;

    (void)unused_fr4;
    (void)pass_fr5;

    if (!(desc->radius > 0.0f)) {
        return;
    }

    Sphere_Set(&sphere, center, desc->radius);
    Vec3_Splat(&extent, desc->radius);
    Vec3_Sub(&box.min, center, &extent);
    Vec3_Add(&box.max, center, &extent);

    world = g_world;
    grid = world->mem.grid;
    if (!Explosion_BoxInGrid(grid, &box)) {
        return;
    }

    Grid_CellsFromBox(&range, &box);
    if (range.min_x == range.max_x) {
        return;
    }
    if (range.min_y == range.max_y) {
        return;
    }
    if (range.min_z == range.max_z) {
        return;
    }

    Grid_NewQuery();

    dim_x = grid->dim_x;
    dim_y = grid->dim_y;
    for (z = range.min_z; z < range.max_z; z++) {
        for (y = range.min_y; y < range.max_y; y++) {
            for (x = range.min_x; x < range.max_x; x++) {
                cell_index = x + y * dim_x + z * dim_x * dim_y;
                for (link = grid->cells[cell_index].head; link != NULL; link = link->next) {
                    Entity *entity;

                    if (link->type != GRID_LINK_ENTITY) {
                        continue;
                    }
                    entity = link->entity;
                    if (entity->grid_stamp == grid->stamp) {
                        continue;
                    }
                    entity->grid_stamp = grid->stamp;
                    if (entity->state_flags & ENTITY_STATE_HALTED) {
                        continue;
                    }
                    if (!(entity->state_flags & ENTITY_STATE_ACTIVE)) {
                        continue;
                    }
                    Explosion_HitEntity(source, ignore, center, desc, &sphere, entity);
                }
            }
        }
    }
}
