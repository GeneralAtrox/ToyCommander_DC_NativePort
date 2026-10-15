#include "game.h"

/* Casts a ray from `from` along the negated up axis of the entity's body (the y column of its rotation) and
 * returns the distance to the nearest hit, or GRID_PROBE_NEAR when nothing is hit. */
f32 Entity_ProbeDownFrom(Entity *entity, const Vec3 *from)
{
    GridQuery query;
    RigidBody *body;
    f32 up_y;

    Grid_NewQuery();

    body = entity->body;
    up_y = body->xform.rot.row[1].y;

    query.ignore = entity;
    query.origin = *from;
    query.max_dist = GRID_PROBE_NEAR;
    query.hit_dist = GRID_PROBE_NEAR;
    query.hit = 0u;

    Vec3_Set(&query.dir, body->xform.rot.row[0].y, up_y, body->xform.rot.row[2].y);
    Vec3_Negate(&query.dir, &query.dir);

    Grid_WalkRay(&query, GridCell_RayHitBodies, 0.0f, up_y);
    return query.hit_dist;
}
