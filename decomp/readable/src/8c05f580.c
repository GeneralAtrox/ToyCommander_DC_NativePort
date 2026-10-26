#include "game.h"

/* Tests a sphere shape (a) against a cylinder shape (b). The bounding spheres are tested first; if they overlap,
 * the tapered capsule contact gives the answer: a negative depth means the shapes overlap. */
u32 Shape_OverlapSphereCylinder(const ShapeRef *a, const ShapeRef *b)
{
    const BodyShape *sphere = a->shape;
    const BodyShape *cylinder_shape = b->shape;
    const CylinderBody *cylinder = &SHAPE_BODY(cylinder_shape)->cylinder;
    /* The working frame, laid out as the original's 0x44-byte stack frame. The second centre and the first capsule
     * end share a slot, as in the original. */
    struct {
        u32 arg_word;       /* stack word 0: a on entry (the calls pass it on), then &cylinder->radius_a for the capsule */
        LibContact contact;
        Vec3 cap_b;
        union {
            Vec3 center_b;
            Vec3 cap_a;
        } mid;
        Vec3 center_a;
    } frame;

    frame.arg_word = (u32)(uintptr_t)a;
    CollVec_Add(&frame.center_a, &sphere->center, &a->offset);
    CollVec_Add(&frame.mid.center_b, &cylinder_shape->center, &b->offset);
    if (Lib_SphereOverlap(&frame.center_a.x, &frame.mid.center_b.x, sphere->radius, cylinder_shape->radius) == 0) {
        return 0;
    }

    CollVec_Add(&frame.mid.cap_a, &cylinder->end_a, &b->offset);
    CollVec_Add(&frame.cap_b, &cylinder->end_b, &b->offset);
    frame.arg_word = (u32)(uintptr_t)&cylinder->radius_a;
    Lib_SphereTaperedCapsuleContact(&frame.contact, &frame.center_a.x, &frame.mid.cap_a.x, &frame.cap_b.x,
                                    sphere->radius, cylinder->radius_a, cylinder->radius_b);
    return (0.0f > frame.contact.depth) ? 1u : 0u;
}
