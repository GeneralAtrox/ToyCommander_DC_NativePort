#include "game.h"

/* Depth of a flow zone at point p: 1 at the flow centre, falling towards 0 as the ray from p towards the
 * centre meets the zone's shape farther from the centre. */
f32 Zone_GetFlowDepth(const Vec3 *p, const Zone *zone)
{
    const BodyShape *shape;
    Vec3 dir;
    Vec3 origin;
    Vec3 hit;
    f32 dist_sq;
    f32 inv_len;
    f32 hit_t;
    f32 hit_dist_sq;
    f32 inv_hit_len;
    f32 start_back;
    f32 depth;

    /* dir is first the vector to the centre, then scaled in place to a unit vector. */
    dir.x = zone->data.flow.center.x - p->x;
    dir.y = zone->data.flow.center.y - p->y;
    dir.z = zone->data.flow.center.z - p->z;
    dist_sq = Vec3_LengthSq(&dir);
    if (dist_sq < 9.999999e-09f) {
        return 1.0f;
    }

    shape = ZONE_SHAPES(zone);
    if (shape->type != BODY_SHAPE_BOX && shape->type != BODY_SHAPE_SPHERE) {
        return 0.0f;
    }

    inv_len = sh4_fsrra(dist_sq);
    dir.x = dir.x * inv_len;
    dir.y = dir.y * inv_len;
    dir.z = dir.z * inv_len;

    /* The ray starts ten shape radii behind p, then is taken relative to the zone origin. */
    start_back = -(shape->radius * 10.0f);
    origin.x = sh4_fmac(start_back, dir.x, p->x);
    origin.y = sh4_fmac(start_back, dir.y, p->y);
    origin.z = sh4_fmac(start_back, dir.z, p->z);
    origin.x = origin.x - zone->origin.x;
    origin.y = origin.y - zone->origin.y;
    origin.z = origin.z - zone->origin.z;

    hit_t = Shape_RayHit(&hit, &origin, &dir, shape);
    if (hit_t == g_floatMax) {
        return 0.0f;
    }

    hit.x = hit.x + zone->origin.x;
    hit.y = hit.y + zone->origin.y;
    hit.z = hit.z + zone->origin.z;

    hit_dist_sq = Vec3_DistanceSq(&zone->data.flow.center, &hit);
    inv_hit_len = sh4_fsrra(hit_dist_sq);

    depth = dist_sq * inv_len;
    depth = depth * inv_hit_len;
    depth = 1.0f - depth;
    if (depth > 1.0f) {
        return 1.0f;
    }
    if (0.0f > depth) {
        return 0.0f;
    }
    return depth;
}
