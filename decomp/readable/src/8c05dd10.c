#include "game.h"

/* Intersects a ray with a body shape. The shape's bounding sphere is tested first; a miss returns g_floatMax.
 * Otherwise the test is dispatched on the shape type. */
f32 Shape_RayHit(Vec3 *hit, const Vec3 *origin, const Vec3 *dir, const BodyShape *shape)
{
    const ShapeBound *bound = &SHAPE_BODY(shape)->bound;
    f32 t_closest = 0.0f;
    f32 disc = 0.0f;

    if (Shape_RayNearBound(origin, dir, bound, &t_closest, &disc) == 0) {
        return g_floatMax;
    }

    switch (shape->type) {
    case BODY_SHAPE_BOX:
        return Shape_RayHitBox(hit, origin, dir, &SHAPE_BODY(shape)->box);
    case BODY_SHAPE_SPHERE:
        return Shape_RaySphereHit(hit, origin, dir, t_closest, disc);
    case BODY_SHAPE_CYLINDER:
        return Shape_RayHitCylinder(hit, origin, dir, &SHAPE_BODY(shape)->cylinder);
    default:
        return Shape_RayHitHull(hit, origin, dir, &SHAPE_BODY(shape)->hull);
    }
}
