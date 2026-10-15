#include "game.h"

/* Casts a ray against the body's shapes: the first shape, then count more in list order. Returns the nearest
 * distance (g_floatMax when nothing is hit) and writes the hit point to *hit in world space. The ray is
 * worked in body-relative space, so the body position is added to a hit at the end. */
f32 RigidBody_CastRayShapes(const RigidBody *body, const BodyShape *shapes, s32 count, Vec3 *hit, f32 origin_x, f32 origin_y, f32 origin_z, const Vec3 *dir)
{
    Vec3 local_origin;
    Vec3 local_hit = { 0.0f, 0.0f, 0.0f };
    const BodyShape *shape;
    f32 best;
    f32 dist;
    s32 remaining;

    local_origin.x = origin_x - body->xform.pos.x;
    local_origin.y = origin_y - body->xform.pos.y;
    local_origin.z = origin_z - body->xform.pos.z;

    best = g_floatMax;
    dist = Shape_RayHit(hit, &local_origin, dir, shapes);
    if (count == 0) {
        best = dist;
    }
    if (hit->x == g_floatMax) {
        return best;
    }

    shape = shapes;
    for (remaining = count; remaining != 0; remaining--) {
        shape = Shape_Next(shape);
        dist = Shape_RayHit(&local_hit, &local_origin, dir, shape);
        if (best > dist) {
            best = dist;
            *hit = local_hit;
        }
    }

    hit->x = hit->x + body->xform.pos.x;
    hit->y = hit->y + body->xform.pos.y;
    hit->z = hit->z + body->xform.pos.z;
    return best;
}
