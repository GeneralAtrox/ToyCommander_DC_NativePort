#include "game.h"

/* Bit j of the radicand (mantissa << shift). The mantissa has 24 bits and shift is 27 or 28. */
static u32 radicand_bit(u32 mantissa, u32 shift, u32 j)
{
    if (j < shift || j - shift >= 24u) {
        return 0u;
    }
    return (mantissa >> (j - shift)) & 1u;
}

/* Square root of a positive f32 (a normal number or +inf), rounded to nearest, ties to even, as the SH-4 fsqrt does.
 * The build has no math library and no double, so this is a digit-by-digit integer square root. */
static f32 sqrt_f32(f32 x)
{
    union { f32 f; u32 u; } v;
    u32 bits, exp_field, frac, sig, shift, root, rem, trial, mant, i, p;
    s32 exp, out_exp;

    v.f = x;
    bits = v.u;
    exp_field = (bits >> 23) & 0xffu;
    frac = bits & 0x7fffffu;
    if (exp_field == 0xffu) {
        return x;
    }

    /* x = sig * 2^exp with 2^23 <= sig < 2^24 */
    sig = frac | 0x800000u;
    exp = (s32)exp_field - 150;

    /* sqrt(x) = sqrt(sig << shift) * 2^((exp - shift) / 2), so exp - shift must be even */
    shift = (exp % 2 != 0) ? 27u : 28u;
    root = 0u;
    rem = 0u;
    for (i = 0u; i < 26u; i++) {
        p = 25u - i;
        rem = (rem << 2) | (radicand_bit(sig, shift, 2u * p + 1u) << 1) | radicand_bit(sig, shift, 2u * p);
        trial = (root << 2) | 1u;
        root <<= 1;
        if (rem >= trial) {
            rem -= trial;
            root |= 1u;
        }
    }

    /* root is in [2^25, 2^26): the top 24 bits are the mantissa, then a rounding bit, then a sticky bit */
    mant = root >> 2;
    out_exp = (exp - (s32)shift) / 2 + 2;
    if (((root >> 1) & 1u) != 0u && ((root & 1u) != 0u || rem != 0u || (mant & 1u) != 0u)) {
        mant += 1u;
        if (mant == 0x1000000u) {
            mant = 0x800000u;
            out_exp += 1;
        }
    }
    v.u = ((u32)(out_exp + 150) << 23) | (mant & 0x7fffffu);
    return v.f;
}

/* One integration step of a rigid body: moves the position and velocity, updates the angular momentum and the
 * angular velocity, then turns the orientation (xf->rot) about the angular velocity by dt * |angular velocity|.
 * The pre_step and post_step hooks run before and after the step. */
void RigidDynamics_Integrate(RigidDynamics *dyn, Transform *xf)
{
    Vec3 vel_delta;
    Vec3 axis;
    Quat orient;
    Quat delta;
    f32 accel_weight;
    f32 step_sq;
    f32 ang_speed_sq;
    f32 turn_sq;
    f32 turn;
    s32 angle;

    if (dyn->pre_step != 0) {
        dyn->pre_step(xf, dyn);
    }

    vel_delta.x = dyn->accel.x * g_timeStep;
    vel_delta.y = dyn->accel.y * g_timeStep;
    vel_delta.z = dyn->accel.z * g_timeStep;

    /* position += velocity * dt, then position += accel_weight * vel_delta */
    xf->pos.x = g_timeStep * dyn->velocity.x + xf->pos.x;
    xf->pos.y = g_timeStep * dyn->velocity.y + xf->pos.y;
    xf->pos.z = g_timeStep * dyn->velocity.z + xf->pos.z;

    accel_weight = (g_timeStep + 1.0f) * 0.5f;
    xf->pos.x = accel_weight * vel_delta.x + xf->pos.x;
    xf->pos.y = accel_weight * vel_delta.y + xf->pos.y;
    xf->pos.z = accel_weight * vel_delta.z + xf->pos.z;

    dyn->velocity.x += vel_delta.x;
    dyn->velocity.y += vel_delta.y;
    dyn->velocity.z += vel_delta.z;

    dyn->ang_momentum.x = g_timeStep * dyn->torque.x + dyn->ang_momentum.x;
    dyn->ang_momentum.y = g_timeStep * dyn->torque.y + dyn->ang_momentum.y;
    dyn->ang_momentum.z = g_timeStep * dyn->torque.z + dyn->ang_momentum.z;

    Mat3_MulVec3(&dyn->ang_velocity, &dyn->inv_inertia_world, &dyn->ang_momentum);

    /* turn_sq = (dt * |ang_velocity|)^2, with Vec3_LengthSq giving |ang_velocity|^2 */
    step_sq = g_timeStep * g_timeStep;
    ang_speed_sq = Vec3_LengthSq(&dyn->ang_velocity);
    turn_sq = step_sq * ang_speed_sq;
    if (turn_sq > 1e-6f) {
        Quat_FromMat3(&orient, &xf->rot);
        Vec3_Normalize(&axis, &dyn->ang_velocity);
        turn = sqrt_f32(turn_sq);
        /* 65536 units per turn, so 65536 / (2 * pi) units per radian */
        angle = sh4_ftrc(turn * 10430.378f);
        Quat_FromAxisAngle(&delta, &axis, -angle);
        Quat_Mul(&orient, &orient, &delta);
        Mat3_FromQuat(&xf->rot, &orient);
    }

    if (dyn->post_step != 0) {
        dyn->post_step(xf, dyn);
    }
}
