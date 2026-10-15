#include "game.h"

/* Box shape a against sphere shape b: the bounding spheres must overlap, then the sphere must touch the box
 * with a contact depth of at least 0.0001. */
u32 Shape_OverlapBoxSphere(const ShapeRef *a, const ShapeRef *b)
{
    const BodyShape *box = a->shape;
    const BodyShape *sphere = b->shape;
    Vec3 sphereCenter;
    Vec3 boxCenter;
    Vec3 corners[8];
    Vec3 normals[6];
    LibContact contact;

    CollVec_Add(&sphereCenter, &sphere->center, &b->offset);
    /* The box's bounding sphere centre, then its box centre in the same variable. */
    CollVec_Add(&boxCenter, &box->center, &a->offset);
    if (Lib_SphereOverlap(&sphereCenter.x, &boxCenter.x, sphere->radius, box->radius) == 0u) {
        return 0u;
    }

    CollVec_Add(&boxCenter, &box->box_center, &a->offset);
    /* Box_GetCorners takes the box's half sizes, which the shape stores in its size field. */
    Box_GetCorners(corners, &box->axes, &box->size, &boxCenter);

    /* Face normals in the order +z axis, -x axis, -y axis, +x axis, +y axis, -z axis. */
    normals[0] = box->axes.row[2];
    CollVec_Negate(&normals[1], &box->axes.row[0]);
    CollVec_Negate(&normals[2], &box->axes.row[1]);
    normals[3] = box->axes.row[0];
    normals[4] = box->axes.row[1];
    CollVec_Negate(&normals[5], &box->axes.row[2]);

    Lib_SphereBoxContact(&contact, &sphereCenter.x, &corners[0].x, &normals[0].x, sphere->radius);
    if (contact.depth < 0.0001f) {
        return 0u;
    }
    return 1u;
}
