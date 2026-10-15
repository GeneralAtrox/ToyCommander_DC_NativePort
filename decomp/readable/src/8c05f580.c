#include "game.h"

/* Tests a sphere shape (a) against a cylinder shape (b). The bounding spheres are tested first; if they overlap,
 * the tapered capsule contact gives the answer: a negative depth means the shapes overlap. */
u32 Shape_OverlapSphereCylinder(const ShapeRef *a, const ShapeRef *b)
{
    const BodyShape *sphere = a->shape;
    const BodyShape *cylinder_shape = b->shape;
    const CylinderBody *cylinder = &SHAPE_BODY(cylinder_shape)->cylinder;
    Vec3 center_a;
    Vec3 center_b;
    Vec3 cap_a;
    Vec3 cap_b;
    LibContact contact;

    CollVec_Add(&center_a, &sphere->center, &a->offset);
    CollVec_Add(&center_b, &cylinder_shape->center, &b->offset);
    if (Lib_SphereOverlap(&center_a.x, &center_b.x, sphere->radius, cylinder_shape->radius) == 0) {
        return 0;
    }

    CollVec_Add(&cap_a, &cylinder->end_a, &b->offset);
    CollVec_Add(&cap_b, &cylinder->end_b, &b->offset);
    Lib_SphereTaperedCapsuleContact(&contact, &center_a.x, &cap_a.x, &cap_b.x, sphere->radius,
                                    cylinder->radius_a, cylinder->radius_b);
    return (0.0f > contact.depth) ? 1u : 0u;
}
