#include "game.h"

/* Contact test of a sphere (a) against a hull (b). Both centres are moved to world space; if the bounding spheres
 * overlap, the sphere is tested against the hull's corners and faces. A contact with depth 0.0001 or more is
 * reported with its depth negated. */
u32 Shape_ContactSphereHull(LibContact *out, const ShapeRef *a, const ShapeRef *b)
{
    const BodyShape *shape_a = a->shape;
    const BodyShape *shape_b = b->shape;
    Vec3 center_a;
    Vec3 center_b;
    Vec3 corners_b[HULL_CORNERS];

    CollVec_Add(&center_a, &shape_a->center, &a->offset);
    CollVec_Add(&center_b, &shape_b->center, &b->offset);
    if (Lib_SphereOverlap((const f32 *)&center_a, (const f32 *)&center_b, shape_a->radius, shape_b->radius) == 0u) {
        return 0u;
    }

    Hull_OffsetCorners(corners_b, SHAPE_BODY(shape_b)->hull.corners, &b->offset);
    Lib_SphereBoxContact(out, (const f32 *)&center_a, (const f32 *)corners_b,
                         (const f32 *)SHAPE_BODY(shape_b)->hull.normals, shape_a->radius);

    if (0.0001f > out->depth) {
        return 0u;
    }
    out->depth = -out->depth;
    return 1u;
}
