#include "game.h"

/* Casts a ray against the body's shape. Returns g_floatMax when the body has no shape or no model. */
f32 RigidBody_CastRay(RigidBody *body, Vec3 *hit, const Vec3 *origin, const Vec3 *dir)
{
    void *shape = RIGIDBODY_RAY_SHAPE(body);
    BodyModel *model = body->model;

    if (shape == 0 || model == 0) {
        return g_floatMax;
    }

    return RigidBody_CastRayShapes((const RigidBody *)(uintptr_t)((s32)(uintptr_t)body), (const BodyShape *)shape, (s32)(uintptr_t)BODYMODEL_RAY_DATA(model), (Vec3 *)hit, origin->x, origin->y, origin->z, (const Vec3 *)dir);
}
