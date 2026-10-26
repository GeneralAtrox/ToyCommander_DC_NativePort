#include "game.h"

/* Sets up the dynamics of a kind-11 unit body: the inertia terms come from the body's collision shape (or the
 * given extents), the thrust and torque scales from the unit's K11 tuning values, and the step hook is set. */
void Body_InitK11Dynamics(UnitBodyK11 *body, const UnitExt *unit, f32 extent_x, f32 extent_y, f32 extent_z)
{
    RigidBody *rigid = (RigidBody *)body;
    BodyModel *model = rigid->model;
    const BodyShape *shape = (const BodyShape *)((u8 *)model + model->shape_offset);
    f32 impulse_scale = rigid->dyn.mass * RIGID_IMPULSE_MASS_SCALE;
    f32 size_x = extent_z;
    f32 size_y = extent_y;
    f32 size_z = extent_x;
    f32 radius;
    f32 size_sq;
    f32 sum_xy;
    f32 sum_xz;
    f32 mass_scale;
    f32 thrust_low;
    f32 thrust_high;
    f32 hover_thrust;
    f32 lift_gain;

    if (shape->type == BODY_SHAPE_BOX) {
        size_x = shape->size.x * 0.0009999999f;
        size_y = shape->size.y * 0.0009999999f;
        size_z = shape->size.z * 0.0009999999f;
    } else if (shape->type == BODY_SHAPE_SPHERE) {
        radius = shape->radius * 0.0009999999f;
        size_x = radius;
        size_y = radius;
        size_z = radius;
    }

    size_sq = size_x * size_x;
    sum_xy = sh4_fmac(size_y, size_y, size_sq);
    sum_xz = sh4_fmac(size_z, size_z, size_sq);

    BODY_K11_YAW_SCALE(body) = UNIT_K11_YAW(unit) * sum_xy * impulse_scale;
    BODY_K11_PITCH_SCALE(body) = UNIT_K11_PITCH(unit) * sum_xz * impulse_scale;

    mass_scale = impulse_scale * 0.005f;
    BODY_K11_MASS_SCALE(body) = mass_scale;

    thrust_low = UNIT_K11_THRUST_LOW(unit) * impulse_scale * 0.005f;
    BODY_K11_THRUST_LOW(body) = thrust_low;
    thrust_high = unit->k11_speed * impulse_scale * 0.005f;
    BODY_K11_THRUST_HIGH(body) = thrust_high;
    hover_thrust = (thrust_low + thrust_high) * 0.5f;
    BODY_K11_HOVER_THRUST(body) = hover_thrust;

    BODY_K11_THRUST_BOOST(body) = UNIT_K11_BOOST(unit) * impulse_scale * 0.005f;

    lift_gain = -(impulse_scale * impulse_scale * mass_scale * 9.809999f) / hover_thrust;
    BODY_K11_LIFT_GAIN(body) = lift_gain;

    rigid->dyn.pre_step = Physics_StepK11;
    rigid->dyn.post_step = NULL;
}
