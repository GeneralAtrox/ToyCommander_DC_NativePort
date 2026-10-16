#include "game.h"

/* Reports one contact between a and b unless either already had an impact sound this grid frame. */
static void Collide_Impact(SpatialGrid *grid, Contact *contact, Entity *a, Entity *b,
                           Vec3 *vel_a, Vec3 *vel_b)
{
    u32 frame = grid->frame;

    if (a->impact_frame == frame || b->impact_frame == frame) {
        return;
    }
    if (Contact_PlayImpactSound(contact, a, b, vel_a, vel_b) == 0) {
        return;
    }
    a->impact_frame = grid->frame;
    b->impact_frame = grid->frame;
    Collision_RumbleOnImpact((const CollContact *)contact, a, b, vel_a, vel_b);
}

/* Collides entity e's body with the other entities in the grid cells its node covers. */
u32 Entity_CollideBodies(Entity *e, s32 test_all)
{
    RigidBody *body = e->body;
    EntityExtBase *ext_e = e->ext.base;
    SpatialGrid *grid;
    GridRange *range;
    GridLink *link;
    Entity *other;
    RigidBody *other_body;
    EntityExtBase *ext_other;
    Contact contact;
    Vec3 vel_a;
    Vec3 vel_b;
    f32 mass_a;
    f32 mass_b;
    u32 plane;
    u32 y_base;
    u32 y_offset;
    u32 z_offset;
    u32 handled = 0;
    s32 x;
    s32 y;
    s32 z;

    if (body->model == NULL) {
        return 0;
    }
    if (body->flags != 0) {
        return 0;
    }
    grid = g_world->mem.grid;
    range = GRID_NODE_RANGE(&e->grid);
    if (e->grid.cells[0] == GRID_CELL_NONE) {
        return 0;
    }

    plane = (u32)grid->dim_y * (u32)grid->dim_x;
    y_base = (u32)grid->dim_x * (u32)range->min_y;

    for (z = range->min_z; z < range->max_z; z++) {
        z_offset = (u32)z * plane;
        y_offset = y_base;
        for (y = range->min_y; y < range->max_y; y++) {
            for (x = range->min_x; x < range->max_x; x++) {
                link = grid->cells[(u32)x + y_offset + z_offset].head;
                for (; link != NULL; link = link->next) {
                    if (link->type != GRID_LINK_ENTITY) {
                        continue;
                    }
                    other = link->entity;
                    if (other->grid_stamp == grid->stamp) {
                        continue;
                    }
                    other->grid_stamp = grid->stamp;
                    if (other == e) {
                        continue;
                    }
                    if ((other->state_flags & ENTITY_STATE_HALTED) != 0) {
                        continue;
                    }
                    if ((other->state_flags & ENTITY_STATE_ACTIVE) == 0) {
                        continue;
                    }
                    if ((e->state_flags & ENTITY_STATE_ANY_LINK) != 0) {
                        if (e->carrier == other || e->link == other) {
                            continue;
                        }
                    } else if ((other->state_flags & ENTITY_STATE_ANY_LINK) != 0) {
                        if (other->carrier == e || other->link == e) {
                            continue;
                        }
                    }

                    ext_other = other->ext.base;
                    other_body = other->body;
                    if (other_body->model == NULL) {
                        continue;
                    }

                    if (other->desc->kind == ENTITY_KIND_STATIC) {
                        vel_a = body->dyn.velocity;
                        vel_b.x = 0.0f;
                        vel_b.y = 0.0f;
                        vel_b.z = 0.0f;
                        if (RigidBody_CollideStatic(&contact, body, other_body) == 0) {
                            continue;
                        }
                        Collide_Impact(grid, &contact, e, other, &vel_a, &vel_b);
                        ext_e->target = other;
                        ext_other->target = e;
                        if (e->desc->kind >= ENTITY_KIND_THROTTLE_MIN) {
                            Unit_ApplyImpactThrottle(e, &vel_a, &contact);
                        }
                        GridNode_Update(&e->grid);
                        handled = 1;
                        continue;
                    }

                    if ((uintptr_t)e < (uintptr_t)other && other_body->flags == 0 && test_all == 0) {
                        continue;
                    }

                    if ((other_body->flags & RIGID_HELD_OR_DISABLED) != 0) {
                        vel_a = body->dyn.velocity;
                        vel_b = other_body->dyn.velocity;
                        if (RigidBody_CollideStatic(&contact, body, other_body) == 0) {
                            continue;
                        }
                        Collide_Impact(grid, &contact, e, other, &vel_a, &vel_b);
                        e->event_flags |= ENTITY_EVENT_MOVED;
                        body->flags &= ~RIGID_ASLEEP;
                        ext_e->target = other;
                        ext_other->target = e;
                        if (e->desc->kind >= ENTITY_KIND_THROTTLE_MIN) {
                            Unit_ApplyImpactThrottle(e, &vel_a, &contact);
                        }
                        GridNode_Update(&e->grid);
                        handled = 1;
                        continue;
                    }

                    vel_a = body->dyn.velocity;
                    vel_b = other_body->dyn.velocity;
                    if (RigidBody_CollidePair(&contact, body, other_body) == 0) {
                        continue;
                    }
                    Collide_Impact(grid, &contact, e, other, &vel_a, &vel_b);
                    e->event_flags |= ENTITY_EVENT_MOVED;
                    other_body->flags &= ~RIGID_ASLEEP;
                    ext_e->target = other;
                    ext_other->target = e;
                    if (e->desc->kind >= ENTITY_KIND_THROTTLE_MIN) {
                        mass_a = body->dyn.mass;
                        mass_b = other_body->dyn.mass;
                        if (mass_b > mass_a) {
                            Unit_ApplyImpactThrottle(e, &vel_a, &contact);
                        }
                    }
                    if (other->desc->kind >= ENTITY_KIND_THROTTLE_MIN) {
                        mass_a = body->dyn.mass;
                        mass_b = other_body->dyn.mass;
                        if (mass_a > mass_b) {
                            Unit_ApplyImpactThrottle(other, &vel_b, &contact);
                        }
                    }
                    GridNode_Update(&e->grid);
                    GridNode_Update(&other->grid);
                    handled = 1;
                }
            }
            y_offset += grid->dim_x;
        }
    }
    return handled;
}
