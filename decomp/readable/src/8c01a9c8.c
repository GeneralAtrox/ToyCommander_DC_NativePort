#include "game.h"

/* Sets up a K12 unit body's dynamics: the shape's size (or the given extents) scales the unit's speed and mass
 * terms, and the body gets the K12 pre-step hook with no post-step. */
void Body_InitK12Dynamics(UnitBodyK12 *body, const UnitExt *unit, f32 extent_a, f32 extent_b)
{
    RigidBody *rigid = &body->rigid;
    const BodyModel *model = rigid->model;
    const BodyShape *shape = (const BodyShape *)((const u8 *)model + model->shape_offset);
    f32 dim_a = extent_a;
    f32 dim_b = extent_b;
    f32 dim_sq;
    f32 mass_scale;
    f32 scale;

    if (shape->type == BODY_SHAPE_BOX) {
        dim_a = shape->size.x * 0.0009999999f;
        dim_b = shape->size.y * 0.0009999999f;
    } else if (shape->type == BODY_SHAPE_SPHERE) {
        dim_a = shape->radius * 0.0009999999f;
        dim_b = dim_a;
    }

    dim_sq = sh4_fmac(dim_a, dim_a, dim_b * dim_b);
    mass_scale = rigid->dyn.mass * BODY_MASS_SCALE;

    body->spin_inertia = UNIT_K12_SPIN(unit) * dim_sq * mass_scale;

    scale = mass_scale * BODY_K12_FORCE_SCALE;
    body->force = scale;
    body->value_124 = UNIT_K12_VALUE_2EC(unit) * scale;
    body->speed_back = unit->k12_speed_back * scale;
    body->speed_fwd = unit->k12_speed_fwd * scale;
    body->value_130 = UNIT_K12_VALUE_2F8(unit) * scale;

    rigid->dyn.pre_step = Physics_StepUpright;
    rigid->dyn.post_step = NULL;
}
