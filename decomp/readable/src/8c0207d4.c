#include "game.h"

/* Whether the viewer entity can see the target entity: both need a body (kind 2 or more), and the target's
 * position must be inside the viewer's view cone of the given angle. */
s32 Entity_CanSeeEntity(s32 viewer_id, s32 target_id, s32 angle)
{
    GameWorld *world;
    Entity *viewer;
    Entity *target;
    s32 viewer_index;

    if (viewer_id == ENTITY_NONE || target_id == ENTITY_NONE || angle == 0) {
        return 0;
    }

    viewer_index = viewer_id;
    if (viewer_id == ENTITY_SELF) {
        viewer_index = g_currentEntityId;
    }

    world = g_world;
    viewer = world->entities[viewer_index - 1];
    if (viewer->desc->kind < ENTITY_KIND_XFORM) {
        return 0;
    }

    target = world->entities[target_id - 1];
    if (target->desc->kind < ENTITY_KIND_XFORM) {
        return 0;
    }

    return Transform_InViewCone(&viewer->body->xform, &target->body->xform.pos, angle);
}
