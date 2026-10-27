#include "game.h"

/* Sets up the dynamics of a kind-10 unit body. The shape extents come from the body's collision shape (in model
 * millimetres); the drive values come from the unit's track speeds, scaled by the body's mass. */
void Body_InitK10Dynamics(UnitBodyK10 *body, const UnitExt *unit, f32 extent_a, f32 extent_b)
{
    /* Millimetres to metres; this literal is the float the original constant holds (not 0.001f). */
    const f32 extent_scale = 0.0009999999f;
    BodyModel *model = body->rigid.model;
    const BodyShape *shape = (const BodyShape *)((const u8 *)model + model->shape_offset);
    f32 mass = body->rigid.dyn.mass * BODY_MASS_SCALE;
    f32 ext_a = extent_a;
    f32 ext_b = extent_b;
    f32 sum_sq;
    f32 drive;

    if (shape->type == BODY_SHAPE_BOX) {
        ext_a = shape->size.z * extent_scale;
        ext_b = shape->size.x * extent_scale;
    } else if (shape->type == BODY_SHAPE_SPHERE) {
        ext_a = shape->radius * extent_scale;
        ext_b = ext_a;
    }

    sum_sq = sh4_fmac(ext_b, ext_b, ext_a * ext_a);
    body->spin_inertia = UNIT_K10_SPIN(unit) * sum_sq * mass * 0.5f;

    drive = UNIT_K10_DRIVE(unit);
    body->drive_force = drive * mass;
    body->drive_back = unit->k10_speed_back * drive * mass;
    body->drive_fwd = unit->k10_speed_fwd * drive * mass;
    body->drive_130 = UNIT_K10_DRIVE_2D4(unit) * drive * mass;
    body->value_134 = UNIT_K10_VALUE_2D8(unit);

    body->rigid.dyn.pre_step = BODY_PRE_STEP_K10;
    body->rigid.dyn.post_step = NULL;
}
