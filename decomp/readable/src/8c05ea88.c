#include "game.h"

/* Tests two cylinder shapes (tapered capsules) for contact. The bounding spheres must overlap first; then the
 * capsules are tested, and the contact counts only when it penetrates (depth below -1e-4). */
u32 Shape_ContactCylinderCylinder(LibContact *out, const ShapeRef *a, const ShapeRef *b)
{
    const BodyShape *shape_a = a->shape;
    const BodyShape *shape_b = b->shape;
    const CylinderBody *cyl_a = &SHAPE_BODY(shape_a)->cylinder;
    const CylinderBody *cyl_b = &SHAPE_BODY(shape_b)->cylinder;
    /* Scratch points, reused in place: pts[3] holds a's centre, then its first end; pts[2] holds b's centre,
     * then a's second end; pts[1] and pts[0] hold b's two ends. */
    Vec3 pts[4];

    CollVec_Add(&pts[3], &shape_a->center, &a->offset);
    CollVec_Add(&pts[2], &shape_b->center, &b->offset);
    if (Lib_SphereOverlap(&pts[3].x, &pts[2].x, shape_a->radius, shape_b->radius) == 0u) {
        return 0u;
    }

    CollVec_Add(&pts[3], &cyl_a->end_a, &a->offset);
    CollVec_Add(&pts[2], &cyl_a->end_b, &a->offset);
    CollVec_Add(&pts[1], &cyl_b->end_a, &b->offset);
    CollVec_Add(&pts[0], &cyl_b->end_b, &b->offset);

    Lib_TaperedCapsulesContact(out, &pts[3].x, &pts[2].x, &pts[1].x, &pts[0].x,
                               cyl_a->radius_a, cyl_a->radius_b, cyl_b->radius_a, cyl_b->radius_b);

    return (out->depth < -1e-4f) ? 1u : 0u;
}
