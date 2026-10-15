#include "game.h"

/* Ray test against a box: the box is tested as a hull, with its corners and the six face normals built from its axes. */
f32 Shape_RayHitBox(Vec3 *hit, const Vec3 *origin, const Vec3 *dir, const BoxBody *box)
{
    HullBody hull;

    Box_GetCorners(hull.corners, &box->axes, &box->half_size, &box->center);

    hull.normals[0] = box->axes.row[2];
    CollVec_Negate(&hull.normals[1], &box->axes.row[0]);
    CollVec_Negate(&hull.normals[2], &box->axes.row[1]);
    hull.normals[3] = box->axes.row[0];
    hull.normals[4] = box->axes.row[1];
    CollVec_Negate(&hull.normals[5], &box->axes.row[2]);

    return Shape_RayHitHull(hit, origin, dir, &hull);
}
