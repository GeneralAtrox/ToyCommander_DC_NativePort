#include "game.h"

/* fabs: clears the sign bit. DN=1, so a denormal operand counts as zero and gives +0. */
static f32 fabs_f32(f32 x)
{
    union {
        f32 f;
        u32 u;
    } v;

    v.f = x;
    if ((v.u & 0x7f800000u) == 0u) {
        v.u = 0u;
    } else {
        v.u &= 0x7fffffffu;
    }
    return v.f;
}

/* Updates the six blend weights of a kind-10 unit's pose mixer from its motion: they decay each frame and grow
 * with the turn rate, the roll, the vertical speed and the forward speed. */
void Unit_UpdateK10PoseWeights(Entity *e)
{
    RigidBody *body;
    UnitExt *unit;
    UnitPoseMix *mix;
    RampedValue *throttle;
    RigidDynamics *dyn;
    Mat3 axes;
    f32 throttle_dir;
    f32 turn_rate;
    f32 turn_amount;
    f32 speed;
    f32 roll;
    f32 vertical;
    f32 blend;
    f32 forward;
    f32 drive;

    if ((e->state_flags & ENTITY_STATE_POSE_STATIC) == 0u) {
        return;
    }

    body = e->body;
    unit = e->ext.unit;
    mix = UNIT_POSE_MIX(body);
    dyn = &body->dyn;
    throttle = &unit->throttle;

    /* axes.row[i] is the world direction of the body's local axis i */
    Mat3_Transpose(&axes, &body->xform.rot);

    if (throttle->value > throttle->target) {
        throttle_dir = -1.0f;
    } else if (throttle->target > throttle->value) {
        throttle_dir = 1.0f;
    } else {
        throttle_dir = 0.0f;
    }

    mix->weights[2] = mix->weights[2] * 0.5f;
    mix->weights[3] = mix->weights[3] * 0.5f;

    turn_rate = Vec3_Dot(&dyn->ang_velocity, &axes.row[1]);
    speed = sh4_fsqrt_rm(Vec3_LengthSq(&dyn->velocity));

    turn_amount = speed / unit->k10_speed_fwd * fabs_f32(turn_rate) * 500.0f;
    if (0.0f > turn_amount) {
        turn_amount = 0.0f;
    }
    if (turn_amount > 1.0f) {
        turn_amount = 1.0f;
    }
    turn_amount = turn_amount * 0.5f;

    if (turn_rate < 0.0f) {
        mix->weights[2] = mix->weights[2] + turn_amount;
    } else if (Vec3_Dot(&dyn->ang_velocity, &axes.row[1]) > 0.0f) {
        mix->weights[3] = mix->weights[3] + turn_amount;
    }

    mix->weights[4] = mix->weights[4] * 0.84999996f;
    mix->weights[5] = mix->weights[5] * 0.84999996f;
    mix->weights[0] = mix->weights[0] * 0.9f;
    mix->weights[1] = mix->weights[1] * 0.9f;

    /* roll: the angular rate about the body's x axis, scaled and kept in -1..1 */
    roll = Vec3_Dot(&dyn->ang_velocity, &axes.row[0]) * 100.0f;
    if (roll > 1.0f) {
        roll = 1.0f;
    }
    if (-1.0f > roll) {
        roll = -1.0f;
    }

    vertical = Vec3_Dot(&dyn->velocity, &axes.row[1]);
    blend = fabs_f32(vertical) * 10.0f;
    if (blend > 1.0f) {
        blend = 1.0f;
    }
    if (vertical > 0.0f) {
        blend = blend * (1.0f - fabs_f32(roll));
        mix->weights[4] = sh4_fmac(0.14999999f, blend, mix->weights[4]);
        if (roll > 0.0f) {
            mix->weights[0] = mix->weights[0] + roll * 0.5f;
        } else {
            mix->weights[1] = mix->weights[1] - roll * 0.5f;
        }
    } else {
        mix->weights[5] = sh4_fmac(0.14999999f, blend, mix->weights[5]);
    }

    /* forward speed in track-speed units; moving backward counts less when the throttle is reversing */
    forward = Vec3_Dot(&dyn->velocity, &axes.row[2]);
    if (forward > 0.0f) {
        forward = forward / unit->k10_speed_fwd;
    }
    if (0.0f > forward) {
        forward = forward / unit->k10_speed_back;
        if (throttle_dir == -1.0f) {
            forward = forward * 0.25f;
        }
    }

    drive = throttle_dir * forward;
    if (0.0f > drive) {
        forward = -forward;
        blend = fabs_f32(forward) - 0.099999994f;
    } else if (drive > 0.0f) {
        blend = 1.0999999f - fabs_f32(forward);
    }
    if (blend > 1.0f) {
        blend = 1.0f;
    }
    if (0.0f > blend) {
        blend = 0.0f;
    }

    if (forward > 0.099999994f) {
        mix->weights[0] = sh4_fmac(0.099999994f, blend * (1.0f - fabs_f32(roll)), mix->weights[0]);
    } else if (-0.099999994f > forward) {
        mix->weights[1] = sh4_fmac(0.099999994f, blend * (1.0f - fabs_f32(roll)), mix->weights[1]);
    }

    if (mix->weights[2] > 1.0f) {
        mix->weights[2] = 1.0f;
    }
    if (mix->weights[3] > 1.0f) {
        mix->weights[3] = 1.0f;
    }
}
