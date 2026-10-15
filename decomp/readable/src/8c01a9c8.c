#include "game.h"

/* Sets up a K12 unit body's dynamics: the shape's size (or the given extents) scales the unit's speed and mass
 * terms, and the body gets the K12 pre-step hook with no post-step. */
void Body_InitK12Dynamics(UnitBodyK12 *body, const UnitExt *unit, f32 extent_a, f32 extent_b)
{
    RigidBody *rigid = (RigidBody *)body;
    u8 *body_bytes = (u8 *)body;
    const u8 *unit_bytes = (const u8 *)unit;
    const BodyModel *model = rigid->model;
    const BodyShape *shape = (const BodyShape *)((const u8 *)model + model->shape_offset);
    f32 dim_a;
    f32 dim_b;
    f32 dim_sq;
    f32 mass_scale;
    f32 scale;

    if (shape->type == BODY_SHAPE_BOX) {
        dim_a = shape->size.x * 0.0009999999f;
        dim_b = shape->size.y * 0.0009999999f;
    } else if (shape->type == BODY_SHAPE_SPHERE) {
        dim_a = shape->radius * 0.0009999999f;
        dim_b = dim_a;
    } else {
        dim_a = extent_a;
        dim_b = extent_b;
    }

    dim_sq = dim_a * dim_a + dim_b * dim_b;
    mass_scale = rigid->dyn.mass * 0.000001f;

    /* MISSING FIELD: body + 0x120, + 0x124, + 0x128, + 0x12c, + 0x130 and + 0x11c are unnamed. */
    *(f32 *)(body_bytes + 0x120) = *(const f32 *)(unit_bytes + 0x2e8) * dim_sq * mass_scale;

    scale = mass_scale * 0.005f;
    *(f32 *)(body_bytes + 0x11c) = scale;
    *(f32 *)(body_bytes + 0x124) = *(const f32 *)(unit_bytes + 0x2ec) * scale;
    *(f32 *)(body_bytes + 0x128) = unit->k12_speed_back * scale;
    *(f32 *)(body_bytes + 0x12c) = unit->k12_speed_fwd * scale;
    *(f32 *)(body_bytes + 0x130) = *(const f32 *)(unit_bytes + 0x2f8) * scale;

    rigid->dyn.pre_step = Physics_StepUpright;
    rigid->dyn.post_step = NULL;
}
