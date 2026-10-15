#include "game.h"

/* out = a x b */
static void Stabilize_Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    Vec3 c;

    c.x = a->y * b->z - a->z * b->y;
    c.y = a->z * b->x - a->x * b->z;
    c.z = a->x * b->y - a->y * b->x;
    *out = c;
}

static f32 Stabilize_Abs(f32 v)
{
    if (v < 0.0f) {
        return -v;
    }
    return v;
}

/* Holds a rigid body upright: limits its spin, sets the lift and the yaw and pitch torques, and rolls the
 * body back toward upright by at most g_timeStep of the tilt angle per tick. */
void Entity_StabilizeBody(Entity *ent)
{
    RigidBody *body = ent->body;
    RigidDynamics *dyn = &body->dyn;
    UnitExt *unit = ENTITY_UNIT(ent);
    f32 mass_scaled = dyn->mass * BODY_MASS_SCALE;
    f32 spin;
    f32 limit_scale;
    f32 reduce = 0.0f;
    f32 torque_gain;
    f32 yaw_scale;
    f32 pitch_scale;
    f32 thrust;
    f32 inv_mass;
    f32 cos_tilt;
    f32 tilt_angle;
    f32 turn;
    s32 turn_units;
    Mat3 axes = {{{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}}};
    Mat3 correction;
    Vec3 *axis_x;
    Vec3 *axis_y;
    Vec3 *axis_z;
    Vec3 lift;
    Vec3 damping;
    Vec3 yaw_torque;
    Vec3 pitch_torque;
    Vec3 spin_drag;
    Vec3 up;
    Vec3 tilt_axis;
    Vec3 flip_axis;

    /* A unit with a target and touching body contacts starts righting, for 500 ticks. */
    if (ent->ext.base->target != NULL && (UNIT_BODY_CONTACTS(unit) & 1u) != 0u) {
        UNIT_RIGHTING_DEADLINE(unit) = g_gameTime + 500u;
        ent->state_flags |= ENTITY_STATE_RIGHTING;
    }
    if ((ent->state_flags & ENTITY_STATE_RIGHTING) != 0u && g_gameTime > UNIT_RIGHTING_DEADLINE(unit)) {
        ent->state_flags &= ~ENTITY_STATE_RIGHTING;
    }

    /* Spin above 0.002 is scaled down to 0.002; the angular momentum follows the new spin. */
    spin = sh4_fsqrt_rm(Vec3_LengthSq(&dyn->ang_velocity));
    if (spin > 0.0019999999f) {
        limit_scale = 0.0019999999f / spin;
        dyn->ang_velocity.x = dyn->ang_velocity.x * limit_scale;
        dyn->ang_velocity.y = dyn->ang_velocity.y * limit_scale;
        dyn->ang_velocity.z = dyn->ang_velocity.z * limit_scale;
        Mat3_Invert(&axes, &dyn->inv_inertia_world, 0.0f, dyn->ang_velocity.x);
        Mat3_MulVec3(&dyn->ang_momentum, &axes, &dyn->ang_velocity);
    }

    /* axes holds the body's axes as rows (the transpose of its rotation). */
    Mat3_Transpose(&axes, &body->xform.rot);
    axis_x = &axes.row[0];
    axis_y = &axes.row[1];
    axis_z = &axes.row[2];

    /* Thrust along the body's z axis; while righting there is none, and the torque gains are raised. */
    if ((ent->state_flags & ENTITY_STATE_RIGHTING) != 0u) {
        lift.x = 0.0f;
        lift.y = 0.0f;
        lift.z = 0.0f;
        *(f32 *)((u8 *)body + 0x144) = *(f32 *)((u8 *)body + 0x144) * 1.25f;
        *(f32 *)((u8 *)body + 0x148) = *(f32 *)((u8 *)body + 0x148) * 1.25f;
    } else {
        thrust = *(f32 *)((u8 *)body + 0x140);
        lift.x = axis_z->x * thrust;
        lift.y = axis_z->y * thrust;
        lift.z = axis_z->z * thrust;
    }

    /* Velocity damping, then the acceleration is the net force over the mass. */
    damping.x = dyn->velocity.x * BODY_K11_MASS_SCALE(body);
    damping.y = dyn->velocity.y * BODY_K11_MASS_SCALE(body);
    damping.z = dyn->velocity.z * BODY_K11_MASS_SCALE(body);
    inv_mass = 1.0f / mass_scaled;
    dyn->accel.x = (lift.x - damping.x) * inv_mass;
    dyn->accel.y = (lift.y - damping.y) * inv_mass;
    dyn->accel.z = (lift.z - damping.z) * inv_mass;

    /* Player units lower the torque gains as the thrust approaches its high value (not on group 9 scenes). */
    if ((ent->state_flags & ENTITY_STATE_PLAYER) != 0u) {
        f32 thrust_gap = BODY_K11_THRUST_HIGH(body) - *(f32 *)((u8 *)body + 0x140);

        if (g_sceneIsGroup9 == 0u && thrust_gap > 0.0f) {
            f32 ratio = thrust_gap / (BODY_K11_THRUST_HIGH(body) - BODY_K11_THRUST_LOW(body));

            if (ratio > 1.0f) {
                ratio = 1.0f;
            }
            reduce = ratio * 0.5f;
        }
    }
    torque_gain = 1.0f - reduce;
    yaw_scale = *(f32 *)((u8 *)body + 0x144) * torque_gain * 11.0f;
    pitch_scale = *(f32 *)((u8 *)body + 0x148) * torque_gain * 11.0f;

    Stabilize_Cross(&yaw_torque, axis_x, axis_z);
    yaw_torque.x = yaw_torque.x * yaw_scale;
    yaw_torque.y = yaw_torque.y * yaw_scale;
    yaw_torque.z = yaw_torque.z * yaw_scale;

    Stabilize_Cross(&pitch_torque, axis_z, axis_y);
    pitch_torque.x = pitch_torque.x * pitch_scale;
    pitch_torque.y = pitch_torque.y * pitch_scale;
    pitch_torque.z = pitch_torque.z * pitch_scale;

    /* Torque = yaw + pitch, minus a fraction of the angular momentum. */
    spin_drag.x = dyn->ang_momentum.x * 0.01f;
    spin_drag.y = dyn->ang_momentum.y * 0.01f;
    spin_drag.z = dyn->ang_momentum.z * 0.01f;
    dyn->torque.x = (yaw_torque.x + pitch_torque.x) - spin_drag.x;
    dyn->torque.y = (yaw_torque.y + pitch_torque.y) - spin_drag.y;
    dyn->torque.z = (yaw_torque.z + pitch_torque.z) - spin_drag.z;

    /* Tilt: the angle from the body's x axis to the world-up tilt axis, signed by the body's z axis. */
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    Stabilize_Cross(&tilt_axis, &up, axis_z);
    if (Vec3_LengthSq(&tilt_axis) > 0.0001f) {
        Vec3_Normalize(&tilt_axis, &tilt_axis);
        cos_tilt = Vec3_Dot(&tilt_axis, axis_x);
        if (cos_tilt < -1.0f) {
            cos_tilt = -1.0f;
        } else if (cos_tilt > 1.0f) {
            cos_tilt = 1.0f;
        }
        tilt_angle = Math_Acos(cos_tilt);
        K11Math_Cross(&flip_axis, &tilt_axis, axis_x);
        if (Vec3_Dot(&flip_axis, axis_z) > 0.0f) {
            tilt_angle = -tilt_angle;
        }

        /* Stored in the body word the K11 layer names BODY_K11_LIFT_GAIN. */
        BODY_K11_LIFT_GAIN(body) = *(f32 *)((u8 *)body + 0x148);
        if (BODY_K11_PITCH_SCALE(body) * 0.099999994f > Stabilize_Abs(*(f32 *)((u8 *)body + 0x148))) {
            turn = g_timeStep * tilt_angle * 0.0029999998f;
            if (Stabilize_Abs(turn) > Stabilize_Abs(tilt_angle)) {
                turn = tilt_angle;
            }
            turn_units = (s32)sh4_ftrc(turn * 10430.378f);
            /* The float arguments in fr9 and fr11 are what the original leaves in those registers:
             * fr9 is the up.x * axis_z.y term of the tilt cross product, fr11 the torque reduction. */
            Mat3_FromAxisAngle(&correction, axis_z, turn_units,
                               0.0f, 0.0f, 0.0f, 0.0f, 0.0f, up.x * axis_z->y, 0.0f, reduce);
            Mat3_Mul(&body->xform.rot, &correction, &body->xform.rot);
        }
    }

    body->unknown_110 = 0;
}
