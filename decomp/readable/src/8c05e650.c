#include "game.h"

/* Contact test of box shape a, taken as a hull, against hull shape b. Returns 0 when the shapes do not touch. */
u32 Shape_ContactBoxHull(LibContact *out, const ShapeRef *a, const ShapeRef *b)
{
    const ShapeBody *box_body = SHAPE_BODY(a->shape);
    const ShapeBody *hull_body = SHAPE_BODY(b->shape);
    Vec3 sphere_center_a;
    Vec3 sphere_center_b;
    Vec3 corners_a[HULL_CORNERS];
    Vec3 corners_b[HULL_CORNERS];
    Vec3 normals_a[HULL_FACES];

    CollVec_Add(&sphere_center_a, &box_body->bound.center, &a->offset);
    CollVec_Add(&sphere_center_b, &hull_body->bound.center, &b->offset);
    if (!Lib_SphereOverlap(&sphere_center_a.x, &sphere_center_b.x,
                           box_body->bound.radius, hull_body->bound.radius)) {
        return 0u;
    }

    /* The box centre is held in the first corner slot of b, which the offset corners then overwrite. */
    CollVec_Add(&corners_b[0], &box_body->box.center, &a->offset);
    Box_GetCorners(corners_a, &box_body->box.axes, &box_body->box.half_size, &corners_b[0]);
    Hull_OffsetCorners(corners_b, hull_body->hull.corners, &b->offset);

    /* Face normals of the box: +z, -x, -y, +x, +y, -z of its axes (the order of HULL_FACES). */
    normals_a[0] = box_body->box.axes.row[2];
    CollVec_Negate(&normals_a[1], &box_body->box.axes.row[0]);
    CollVec_Negate(&normals_a[2], &box_body->box.axes.row[1]);
    normals_a[3] = box_body->box.axes.row[0];
    normals_a[4] = box_body->box.axes.row[1];
    CollVec_Negate(&normals_a[5], &box_body->box.axes.row[2]);

    if (!Lib_BoxOverlapBox(&corners_a[0].x, &corners_b[0].x,
                           &normals_a[0].x, &hull_body->hull.normals[0].x)) {
        return 0u;
    }
    Lib_BoxBoxContact(out, &corners_a[0].x, &corners_b[0].x,
                      &normals_a[0].x, &hull_body->hull.normals[0].x);

    return (out->depth > -0.0001f) ? 0u : 1u;
}
