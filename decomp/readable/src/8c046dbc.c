#include "game.h"

/* Casts a ray from one body point of an entity along its forward axis. Returns 1 and the hit point when the grid
 * walk hits something (out_end = hit point); otherwise returns 0 and out_end is the point at max range. */
s32 Entity_CastAimRay(Entity *ent, s32 point, Vec3 *out_origin, Vec3 *out_end, f32 range)
{
    Transform point_xform = {0};
    GridQuery query = {0};
    SpatialGrid *grid;
    Vec3 end;

    grid = g_world->mem.grid;
    grid->stamp += 1;

    RigidBody_GetPointTransform(&point_xform, ent->body, point);
    if (out_origin != NULL) {
        *out_origin = point_xform.pos;
    }

    grid = g_world->mem.grid;
    grid->stamp += 1;

    query.ignore = ent;
    query.origin = point_xform.pos;
    query.dir.x = point_xform.rot.row[0].z;
    query.dir.y = point_xform.rot.row[1].z;
    query.dir.z = point_xform.rot.row[2].z;
    query.max_dist = range;
    query.hit_dist = range;

    Grid_WalkRayCells(&grid->min, &grid->cell_size, grid->dim_x, grid->dim_y,
                      query.origin.x, query.origin.y, query.origin.z,
                      query.dir.x, query.dir.y, query.dir.z,
                      grid->dim_z, GridCell_RayHitBodies, &query, range);

    if (query.hit != 0) {
        *out_end = query.hit_pos;
        return 1;
    }

    end.x = sh4_fmac(query.max_dist, query.dir.x, point_xform.pos.x);
    end.y = sh4_fmac(query.max_dist, query.dir.y, point_xform.pos.y);
    end.z = sh4_fmac(query.max_dist, query.dir.z, point_xform.pos.z);
    *out_end = end;
    return 0;
}
