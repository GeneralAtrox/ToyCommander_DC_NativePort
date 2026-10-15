#include "game.h"

/* The entity with this 1-based id, or NULL when its kind cannot be aimed at (below ENTITY_KIND_MIN_TARGET). */
static Entity *FindAimEntity(s32 entity_id)
{
    Entity *entity = g_world->entities[entity_id - 1];

    if (entity->desc->kind < ENTITY_KIND_MIN_TARGET) {
        return NULL;
    }
    return entity;
}

/* Tests whether the target entity lies inside the view cone of the aiming source's body point (the apex).
 * The source's point is taken from record B when flag B is set, else record A; with neither flag, nothing aims. */
s32 Self_IsTargetInCone(const AimSource *src, s32 target_id, s32 angle)
{
    Transform muzzle;
    Entity *self;
    Entity *target;
    s32 point;

    if (target_id == 0) {
        return 0;
    }

    if ((src->flags & AIM_SOURCE_B) != 0) {
        point = src->b.point;
    } else if ((src->flags & AIM_SOURCE_A) != 0) {
        point = src->a.point;
    } else {
        return 0;
    }

    self = FindAimEntity(g_currentEntityId);
    if (self == NULL) {
        return 0;
    }
    RigidBody_GetPointTransform(&muzzle, self->body, point);

    target = FindAimEntity(target_id);
    if (target == NULL) {
        return 0;
    }
    return Transform_InViewCone(&muzzle, &target->body->xform.pos, angle);
}
