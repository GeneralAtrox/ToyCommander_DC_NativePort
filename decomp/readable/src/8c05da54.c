#include "game.h"

static Vec3 BoxContains_Negate(Vec3 v)
{
    Vec3 out;

    out.x = -v.x;
    out.y = -v.y;
    out.z = -v.z;
    return out;
}

/* Tests whether p lies inside the box placed at origin. The box corners are built in world space, and the six face
 * normals (in the order Lib_BoxContainsPoint expects) are taken from the box axes. */
u32 Shape_BoxContainsPoint(const Vec3 *p, const Vec3 *origin, const BoxBody *box)
{
    Vec3 center;
    Vec3 corners[BOUND_CORNER_COUNT];
    Vec3 normals[6];

    center.x = box->center.x + origin->x;
    center.y = box->center.y + origin->y;
    center.z = box->center.z + origin->z;

    Box_GetCorners(corners, &box->axes, &box->half_size, &center);

    normals[0] = box->axes.row[2];
    normals[1] = BoxContains_Negate(box->axes.row[0]);
    normals[2] = BoxContains_Negate(box->axes.row[1]);
    normals[3] = box->axes.row[0];
    normals[4] = box->axes.row[1];
    normals[5] = BoxContains_Negate(box->axes.row[2]);

    return Lib_BoxContainsPoint(&p->x, &corners[0].x, &normals[0].x);
}
