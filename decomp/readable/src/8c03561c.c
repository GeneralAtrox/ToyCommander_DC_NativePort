#include "game.h"

/* Caps one diagonal term of the inverse inertia at 500. The whole matrix is scaled by 500 / term. */
static void CapInertiaTerm(Mat3 *inv_inertia, f32 *term)
{
    f32 limit = 500.0f;

    if (*term > limit) {
        Mat3_Scale(inv_inertia, inv_inertia, limit / *term);
    }
}

/* Sets the diagonal of the inverse inertia from the collision shape's extents and the body's mass, then caps it. */
void RigidBody_InitInertia(RigidBody *body)
{
    BodyModel *model = body->model;
    BodyShape *shape = (BodyShape *)((u8 *)model + model->shape_offset);
    Mat3 *inv_inertia = &body->dyn.inv_inertia;
    f32 mass_scale = body->dyn.mass * 1e-6f;
    f32 size_sq_x = 0.0f;
    f32 size_sq_y = 0.0f;
    f32 size_sq_z = 0.0f;

    if (shape->type == BODY_SHAPE_BOX) {
        size_sq_x = shape->size.x * shape->size.x;
        size_sq_y = shape->size.y * shape->size.y;
        size_sq_z = shape->size.z * shape->size.z;
    } else if (shape->type == BODY_SHAPE_SPHERE) {
        f32 radius_sq = shape->radius * shape->radius;

        size_sq_x = radius_sq;
        size_sq_y = radius_sq;
        size_sq_z = radius_sq;
    }

    Mat3_SetScale(inv_inertia, 0.0f);

    inv_inertia->row[0].x = 12.0f / ((size_sq_y + size_sq_z) * mass_scale);
    inv_inertia->row[1].y = 12.0f / ((size_sq_x + size_sq_z) * mass_scale);
    inv_inertia->row[2].z = 12.0f / ((size_sq_x + size_sq_y) * mass_scale);

    CapInertiaTerm(inv_inertia, &inv_inertia->row[0].x);
    CapInertiaTerm(inv_inertia, &inv_inertia->row[1].y);
    CapInertiaTerm(inv_inertia, &inv_inertia->row[2].z);

    body->still_frames = 0;
}
