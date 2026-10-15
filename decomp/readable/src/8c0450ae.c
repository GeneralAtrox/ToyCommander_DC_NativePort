#include "game.h"

/* Plays the impact sound of a contact between a and b, at most once per grid frame for each of them, then
 * rumbles the pads. */
static void Entity_PlayContactImpact(SpatialGrid *grid, Entity *a, Entity *b, const Contact *contact,
                                     const Vec3 *vel_a, const Vec3 *vel_b)
{
    u32 frame = grid->frame;

    if (a->impact_frame == frame) {
        return;
    }
    if (b->impact_frame == frame) {
        return;
    }
    if (Contact_PlayImpactSound(contact, a, b, vel_a, vel_b) == 0) {
        return;
    }
    a->impact_frame = grid->frame;
    b->impact_frame = grid->frame;
    Collision_RumbleOnImpact((const CollContact *)contact, a, b, vel_a, vel_b);
}

/* Each of the two entities records the other as its target. */
static void Entity_SetHitTargets(Entity *a, Entity *b)
{
    a->ext.base->target = b;
    b->ext.base->target = a;
}

/* Collides the body of e with the body of other, one entity found in a grid cell. Returns 1 when they touched. */
static u32 Entity_CollideOther(Entity *e, RigidBody *body, Entity *other, s32 test_all, SpatialGrid *grid)
{
    RigidBody *other_body;
    Contact contact;
    Vec3 vel_e;
    Vec3 vel_other = {0.0f, 0.0f, 0.0f};
    f32 mass_e;
    f32 mass_other;

    if (other->grid_stamp == grid->stamp) {
        return 0;
    }
    other->grid_stamp = grid->stamp;
    if (other == e) {
        return 0;
    }
    if ((other->state_flags & ENTITY_STATE_HALTED) != 0) {
        return 0;
    }
    if ((other->state_flags & ENTITY_STATE_ACTIVE) == 0) {
        return 0;
    }
    if ((e->state_flags & ENTITY_STATE_ANY_LINK) != 0) {
        if (e->carrier == other || e->link == other) {
            return 0;
        }
    } else if ((other->state_flags & ENTITY_STATE_ANY_LINK) != 0) {
        if (other->carrier == e || other->link == e) {
            return 0;
        }
    }

    other_body = other->body;
    if (other_body->model == NULL) {
        return 0;
    }
    vel_e = body->dyn.velocity;

    if (other->desc->kind == ENTITY_KIND_STATIC) {
        if (RigidBody_CollideStatic(&contact, body, other_body) == 0) {
            return 0;
        }
        Entity_PlayContactImpact(grid, e, other, &contact, &vel_e, &vel_other);
        Entity_SetHitTargets(e, other);
        if (e->desc->kind >= ENTITY_KIND_THROTTLE_MIN) {
            Unit_ApplyImpactThrottle(e, &vel_e, &contact);
        }
        GridNode_Update(&e->grid);
        return 1;
    }

    /* Two bodies that are both free are only resolved once: the one with the lower address does it. */
    if ((uintptr_t)e < (uintptr_t)other && other_body->flags == 0 && test_all == 0) {
        return 0;
    }
    vel_other = other_body->dyn.velocity;

    if ((other_body->flags & (RIGID_HELD | RIGID_DISABLED)) != 0) {
        if (RigidBody_CollideStatic(&contact, body, other_body) == 0) {
            return 0;
        }
        Entity_PlayContactImpact(grid, e, other, &contact, &vel_e, &vel_other);
        e->event_flags |= ENTITY_EVENT_MOVED;
        body->flags &= ~RIGID_ASLEEP;
        Entity_SetHitTargets(e, other);
        if (e->desc->kind >= ENTITY_KIND_THROTTLE_MIN) {
            Unit_ApplyImpactThrottle(e, &vel_e, &contact);
        }
        GridNode_Update(&e->grid);
        return 1;
    }

    if (RigidBody_CollidePair(&contact, body, other_body) == 0) {
        return 0;
    }
    Entity_PlayContactImpact(grid, e, other, &contact, &vel_e, &vel_other);
    e->event_flags |= ENTITY_EVENT_MOVED;
    other_body->flags &= ~RIGID_ASLEEP;
    Entity_SetHitTargets(e, other);
    if (e->desc->kind >= ENTITY_KIND_THROTTLE_MIN) {
        mass_e = body->dyn.mass;
        mass_other = other_body->dyn.mass;
        if (mass_other > mass_e) {
            Unit_ApplyImpactThrottle(e, &vel_e, &contact);
        }
    }
    if (other->desc->kind >= ENTITY_KIND_THROTTLE_MIN) {
        mass_e = body->dyn.mass;
        mass_other = other_body->dyn.mass;
        if (mass_e > mass_other) {
            Unit_ApplyImpactThrottle(other, &vel_other, &contact);
        }
    }
    GridNode_Update(&e->grid);
    GridNode_Update(&other->grid);
    return 1;
}

/* Collides entity e's body with the bodies of the entities in the grid cells its node covers. Returns 1 when
 * anything was hit. */
u32 Entity_CollideBodies(Entity *e, s32 test_all)
{
    RigidBody *body = e->body;
    SpatialGrid *grid;
    GridRange *range;
    GridCell *cell;
    GridLink *link;
    u32 found = 0;
    u32 slice_size;
    u32 slice_base;
    u32 row_first;
    u32 row_base;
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
    if (e->grid.cells[0] == GRID_CELL_NONE) {
        return 0;
    }

    range = GRID_NODE_RANGE(&e->grid);
    slice_size = (u32)grid->dim_y * (u32)grid->dim_x;
    slice_base = (u32)range->min_z * slice_size;
    row_first = (u32)range->min_y * (u32)grid->dim_x;

    for (z = range->min_z; z < range->max_z; z++) {
        row_base = row_first;
        for (y = range->min_y; y < range->max_y; y++) {
            for (x = range->min_x; x < range->max_x; x++) {
                cell = grid->cells + ((u32)x + slice_base + row_base);
                for (link = cell->head; link != NULL; link = link->next) {
                    if (link->type != GRID_LINK_ENTITY) {
                        continue;
                    }
                    if (Entity_CollideOther(e, body, link->entity, test_all, grid) != 0) {
                        found = 1;
                    }
                }
            }
            row_base += (u32)grid->dim_x;
        }
        slice_base += slice_size;
    }
    return found;
}
