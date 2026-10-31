#include "game.h"

/* Tests whether shape A's bounding sphere overlaps shape B; if so, returns whether A's sphere reaches B's box
 * (contact depth of at least 0.0001). Each argument points at a shape reference: its shape, then its position. */
u32 Shape_OverlapSphereBox(void *sphere_ref, void *box_ref)
{
    u32 param_1 = (u32)(uintptr_t)sphere_ref;
    u32 param_2 = (u32)(uintptr_t)box_ref;
    struct {
        u32 first_arg;       /* the first argument, stored at the start of the frame */
        Vec3 center_b;       /* B's bounding sphere centre, then its box centre */
        Vec3 center_a;       /* A's bounding sphere centre */
        Vec3 normals[6];     /* B's box face normals, in the order Lib_SphereBoxContact expects */
        Vec3 corners[8];     /* B's box corners */
        LibContact contact;  /* result of the sphere-box contact test */
    } frame;
    u8 *ref_a = (u8 *)(uintptr_t)param_1;
    u8 *ref_b = (u8 *)(uintptr_t)param_2;
    ShapeBody *body_a;
    ShapeBody *body_b;
    const Vec3 *pos_a;
    const Vec3 *pos_b;

    frame.first_arg = param_1;
    body_a = SHAPE_BODY(*(BodyShape **)ref_a);
    body_b = SHAPE_BODY(*(BodyShape **)ref_b);
    pos_a = (const Vec3 *)(ref_a + 4);
    pos_b = (const Vec3 *)(ref_b + 4);

    CollVec_Add(&frame.center_a, &body_a->bound.center, pos_a);
    CollVec_Add(&frame.center_b, &body_b->bound.center, pos_b);
    if (Lib_SphereOverlap((const f32 *)&frame.center_a, (const f32 *)&frame.center_b,
                          body_a->bound.radius, body_b->bound.radius) == 0u) {
        return 0u;
    }

    CollVec_Add(&frame.center_b, &body_b->box.center, pos_b);
    Box_GetCorners(frame.corners, &body_b->box.axes, &body_b->box.half_size, &frame.center_b);

    /* the six face normals: +axes[2], -axes[0], -axes[1], +axes[0], +axes[1], -axes[2] */
    frame.normals[0] = body_b->box.axes.row[2];
    CollVec_Negate(&frame.normals[1], &body_b->box.axes.row[0]);
    CollVec_Negate(&frame.normals[2], &body_b->box.axes.row[1]);
    frame.normals[3] = body_b->box.axes.row[0];
    frame.normals[4] = body_b->box.axes.row[1];
    CollVec_Negate(&frame.normals[5], &body_b->box.axes.row[2]);

    Lib_SphereBoxContact(&frame.contact, (const f32 *)&frame.center_a, (const f32 *)frame.corners,
                         (const f32 *)frame.normals, body_a->bound.radius);

    if (0.0001f > frame.contact.depth) {
        return 0u;
    }
    return 1u;
}
