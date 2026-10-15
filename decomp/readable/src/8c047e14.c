#include "game.h"

/* Distance from the entity's body straight down to the scenery below it, along the frame's up axis
 * (the second column of its rotation). Returns GRID_PROBE_FAR when nothing is hit. */
f32 Entity_ProbeDown(Entity *entity, const Transform *frame)
{
    GridQuery query;
    RigidBody *body;
    f32 up_x;
    f32 up_y;
    f32 up_z;

    query.ignore = entity;
    Grid_NewQuery();

    body = entity->body;
    query.origin = body->xform.pos;
    query.max_dist = GRID_PROBE_FAR;
    query.hit_dist = GRID_PROBE_FAR;
    query.hit = 0u;

    up_x = frame->rot.row[0].y;
    up_y = frame->rot.row[1].y;
    up_z = frame->rot.row[2].y;
    Vec3_Set(&query.dir, up_x, up_y, up_z);
    Vec3_Negate(&query.dir, &query.dir);

    /* The float arguments are not used by the walk; they are the last values left in the float argument
     * registers, so they are passed as they are. */
    Grid_WalkRay(&query, GridCell_RayHitScenery, up_x, up_y);
    return query.hit_dist;
}
