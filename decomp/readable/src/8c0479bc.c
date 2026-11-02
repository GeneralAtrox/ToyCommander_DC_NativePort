#include "game.h"

/* Applies an explosion of the given description at center: every active entity in the grid cells the blast
 * box touches and in contact with the blast sphere gets the source's owner as attacker, damage scaled by its
 * distance (a fixed graze damage when the ray to it is blocked beyond the radius) and an impulse. The entity
 * `ignore` (the one hit directly) is always affected and pushed along center[1]. */
void Explosion_ApplyDesc(Entity *source, Entity *ignore, const Vec3 *center, const ExplosionDesc *desc, f32 unused_fr4, f32 pass_fr5)
{
    CollSphere sphere;
    Vec3 extent;
    Vec3 hit;
    Contact contact;
    Aabb box;
    GridRange cells;
    SpatialGrid *grid;
    Entity *owner;
    s32 x;
    s32 y;
    s32 z;

    (void)unused_fr4;
    if (!(desc->radius > 0.0f)) {
        return;
    }

    sh4_set_fr(5, pass_fr5);
    Sphere_Set(&sphere, center, desc->radius);
    Vec3_Splat(&extent, desc->radius);
    Vec3_Sub(&box.min, center, &extent);
    Vec3_Add(&box.max, center, &extent);

    grid = g_world->mem.grid;
    if (!(grid->max.x > box.min.x) || !(grid->max.y > box.min.y) || !(grid->max.z > box.min.z)) {
        return;
    }
    if (!(box.max.x > grid->min.x) || !(box.max.y > grid->min.y) || !(box.max.z > grid->min.z)) {
        return;
    }

    Grid_CellsFromBox(&cells, &box);
    if (cells.min_x == cells.max_x || cells.min_y == cells.max_y || cells.min_z == cells.max_z) {
        return;
    }

    Grid_NewQuery();

    for (z = cells.min_z; z < cells.max_z; z++) {
        for (y = cells.min_y; y < cells.max_y; y++) {
            for (x = cells.min_x; x < cells.max_x; x++) {
                s32 index = x + y * grid->dim_x + z * grid->dim_x * grid->dim_y;
                GridLink *link;

                for (link = grid->cells[index].head; link != NULL; link = link->next) {
                    Entity *entity;
                    RigidBody *body;
                    UnitExt *unit;
                    f32 dist;
                    f32 strength;
                    f32 impulse;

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

                    body = entity->body;
                    Vec3_Splat(&extent, 0.0f);
                    if (entity != ignore) {
                        if (Shape_ContactBody(&contact, (const BodyShape *)&sphere, &extent, body) == 0) {
                            continue;
                        }
                    }

                    /* the source is a projectile: credit its owner */
                    owner = ((Projectile *)source)->owner;
                    entity->ext.base->attacker = owner;

                    if (!(entity->state_flags & ENTITY_STATE_DAMAGEABLE)) {
                        continue;
                    }

                    body = entity->body;
                    unit = entity->ext.unit;

                    if (entity != ignore) {
                        Vec3_Sub(&extent, &contact.point, center);
                        Vec3_NormalizeSafe(&extent, &extent);
                        dist = RigidBody_CastRay(body, &hit, center, &extent);
                    } else {
                        dist = 0.0f;
                    }

                    if (dist > desc->radius) {
                        /* blocked: a fixed graze damage */
                        if (!(entity->state_flags & ENTITY_STATE_INVULNERABLE)) {
                            Unit_RumbleOnDamage(ignore, 10);
                            Unit_NotifyAttacker(entity, ((Projectile *)source)->owner);
                            unit->health -= 10;
                            entity->state_flags |= ENTITY_STATE_HIT;
                            entity->hit_time = g_gameTime;
                        }
                        strength = 0.099999994f;
                    } else {
                        if (0.0001f > desc->radius) {
                            strength = 1.0f;
                        } else {
                            f32 radius = desc->radius;
                            strength = (radius - dist) / radius;
                        }

                        if (!(entity->state_flags & ENTITY_STATE_INVULNERABLE)) {
                            s32 damage = sh4_ftrc((f32)desc->damage * strength);

                            if (damage > 0) {
                                Unit_RumbleOnDamage(entity, damage);
                                Unit_NotifyAttacker(entity, ((Projectile *)source)->owner);
                                unit->health -= damage;
                                entity->state_flags |= ENTITY_STATE_HIT;
                                entity->hit_time = g_gameTime;
                            }
                        }
                    }

                    if (body->flags & (RIGID_HELD | RIGID_DISABLED)) {
                        continue;
                    }
                    entity->event_flags |= ENTITY_EVENT_MOVED;
                    body->flags &= ~RIGID_ASLEEP;

                    impulse = strength * 2.5e-05f;
                    if (!(impulse > 0.0f)) {
                        continue;
                    }
                    if ((entity->state_flags & ENTITY_STATE_STEERED) && unit->meter_shown > 0) {
                        impulse = impulse * 0.25f;
                    }

                    if (entity == ignore) {
                        Vec3_MulScalar(&extent, center + 1, impulse);
                        RigidBody_ApplyImpulse(body, center, &extent);
                    } else {
                        Vec3_MulScalar(&extent, &contact.normal, impulse);
                        RigidBody_ApplyImpulse(body, &contact.point, &extent);
                    }
                }
            }
        }
    }
}
