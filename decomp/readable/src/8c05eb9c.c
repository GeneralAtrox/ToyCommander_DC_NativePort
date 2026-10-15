#include "game.h"

/* Contact test of a cylinder shape (a) against a hull shape (b). Each shape's bounding spheres must overlap first.
 * Then the cylinder's capsule is tested against the hull's corners and normals; on contact the normal is negated. */
u32 Shape_ContactCylinderHull(LibContact *out, const ShapeRef *a, const ShapeRef *b)
{
    const BodyShape *cylinder_shape = a->shape;
    const BodyShape *hull_shape = b->shape;
    const CylinderBody *cylinder = &SHAPE_BODY(cylinder_shape)->cylinder;
    const HullBody *hull = &SHAPE_BODY(hull_shape)->hull;
    /* First the two bounding sphere centres, then the capsule ends: the same two slots are reused. */
    Vec3 point_a;
    Vec3 point_b;
    Vec3 hull_corners[HULL_CORNERS];

    CollVec_Add(&point_a, &cylinder_shape->center, &a->offset);
    CollVec_Add(&point_b, &hull_shape->center, &b->offset);
    if (Lib_SphereOverlap((const f32 *)&point_a, (const f32 *)&point_b,
                          cylinder_shape->radius, hull_shape->radius) == 0u) {
        return 0u;
    }

    CollVec_Add(&point_a, &cylinder->end_a, &a->offset);
    CollVec_Add(&point_b, &cylinder->end_b, &a->offset);
    Hull_OffsetCorners(hull_corners, hull->corners, &b->offset);

    if (Lib_CapsuleBoxContact(out, (const f32 *)hull_corners, (const f32 *)hull->normals,
                              (const f32 *)&point_a, (const f32 *)&point_b,
                              cylinder->radius_a, cylinder->radius_b) == 0u) {
        return 0u;
    }

    CollVec_Negate((Vec3 *)out->normal, (const Vec3 *)out->normal);
    return 1u;
}
