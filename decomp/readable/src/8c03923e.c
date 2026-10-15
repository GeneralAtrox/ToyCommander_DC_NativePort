#include "game.h"

/* Corners of the cube that bounds a sphere shape: four corners of one face around the sphere centre, then
 * that face is extruded along y by the full diameter. */
void Shape_GetSphereCubeCorners(Vec3 *corners, const Transform *xf, const BodyShape *shape)
{
    Vec3 center;
    Vec3 unit;
    Vec3 half_x;
    Vec3 half_y;
    Vec3 half_z;
    f32 radius;

    radius = Shape_GetWorldSphere(xf, &center, shape);

    unit.x = 1.0f;
    unit.y = 0.0f;
    unit.z = 0.0f;
    CornerVec3_Scale(&half_x, &unit, radius);

    unit.x = 0.0f;
    unit.y = 1.0f;
    CornerVec3_Scale(&half_y, &unit, radius);

    unit.y = 0.0f;
    unit.z = 1.0f;
    CornerVec3_Scale(&half_z, &unit, radius);

    CornerVec3_Add(&corners[0], &center, &half_x);
    CornerVec3_AddTo(&corners[0], &half_y);
    CornerVec3_AddTo(&corners[0], &half_z);

    /* From here the half-vectors become the full edges of the cube. */
    CornerVec3_Scale(&half_x, &half_x, 2.0f);
    CornerVec3_Scale(&half_y, &half_y, 2.0f);
    CornerVec3_Scale(&half_z, &half_z, 2.0f);

    CornerVec3_Sub(&corners[1], &corners[0], &half_z);
    CornerVec3_Sub(&corners[2], &corners[1], &half_x);
    CornerVec3_Add(&corners[3], &corners[2], &half_z);

    Corners_ExtrudeSub(corners, &half_y);
}
