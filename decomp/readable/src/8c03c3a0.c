#include "game.h"

/* Clamps a speed to [0.2, 0.9]. A NaN is returned unchanged. */
static f32 k11_clamp_speed(f32 speed)
{
    if (speed > 0.9f) {
        return 0.9f;
    }
    if (0.19999999f > speed) {
        return 0.19999999f;
    }
    return speed;
}

/* True when a float is zero. A denormal counts as zero (FPSCR.DN). */
static u32 k11_is_zero(f32 value)
{
    union {
        u32 bits;
        f32 value;
    } v;

    v.value = value;
    return (v.bits & 0x7f800000u) == 0u;
}

/* True when the body has come to rest: it is not spinning or sliding, and it is within 1 unit of its rest
 * position. The two words at 0x140 and 0x144 are K11 body fields that RigidBody does not declare yet. */
static u32 k11_is_at_rest(RigidBody *body)
{
    if (!k11_is_zero(*(f32 *)((u8 *)body + 0x144))) {
        return 0u;
    }
    if (!k11_is_zero(*(f32 *)((u8 *)body + 0x140))) {
        return 0u;
    }
    if (Vec3_LengthSq(&body->dyn.velocity) > 0.0009999999f) {
        return 0u;
    }
    if (Vec3_LengthSq(&body->dyn.ang_velocity) > 0.0009999999f) {
        return 0u;
    }
    return !(Vec3_DistanceSq(&body->rest_pos, &body->xform.pos) > 1.0f);
}

/* Adds the unit's gravity (accel_dir scaled by accel_scale, or a reduced factor) to its acceleration. */
void Unit_ApplyK11Gravity(Entity *e, u32 wheels_down)
{
    EntityExtBase *ext = e->ext.base;
    RigidBody *body = e->body;
    RigidDynamics *dyn = &body->dyn;
    f32 accel_scale = ext->accel_scale;
    f32 factor = accel_scale;
    Mat3 axes;

    /* The rows of axes are the body's local axes in world space. */
    Mat3_Transpose(&axes, &body->xform.rot);

    if (wheels_down >= 4u) {
        if (k11_is_at_rest(body)) {
            return;
        }
        factor = accel_scale * 0.19999999f;
    } else if (wheels_down == 0u) {
        if (Vec3_Dot(&ext->accel_dir, &axes.row[1]) > 0.5f) {
            f32 speed = k11_clamp_speed(Vec3_Dot(&dyn->velocity, &axes.row[2]));
            factor = -((sh4_fmac(speed, 0.19999997f, -0.23999998f) * accel_scale) * 2.5f);
        }
    }

    dyn->accel.x = sh4_fmac(factor, ext->accel_dir.x, dyn->accel.x);
    dyn->accel.y = sh4_fmac(factor, ext->accel_dir.y, dyn->accel.y);
    dyn->accel.z = sh4_fmac(factor, ext->accel_dir.z, dyn->accel.z);
}
