#include "game.h"

/* Sets the body's acceleration from its entity's accel zone and damps it by the velocity, caps the speed at 2,
 * and derives the angular momentum and a damping torque. clear != 0 only zeroes the acceleration and torque. */
void Physics_ApplyForcesA(Entity *entity, RigidDynamics *dyn, s32 clear)
{
    const f32 drag = -0.00059999997f;
    const f32 max_speed = 2.0f;
    const f32 min_spin = 0.01f;
    EntityExtBase *ext;
    Mat3 inertia;
    f32 accel_scale;
    f32 speed;
    f32 clamp_scale;
    f32 spin;
    f32 spin_scale;
    f32 momentum_len;
    f32 pass_fr5;

    if (clear != 0) {
        Vec3_Fill(&dyn->accel, 0.0f);
        Vec3_Fill(&dyn->torque, 0.0f);
        return;
    }

    ext = entity->ext.base;
    accel_scale = ext->accel_scale;
    dyn->accel.x = ext->accel_dir.x * accel_scale;
    dyn->accel.y = ext->accel_dir.y * accel_scale;
    dyn->accel.z = ext->accel_dir.z * accel_scale;
    dyn->torque.x = 0.0f;
    dyn->torque.y = 0.0f;
    dyn->torque.z = 0.0f;

    /* Speeds above max_speed are scaled down to it. */
    speed = sh4_fsqrt_rm(Vec3_LengthSq(&dyn->velocity));
    if (speed > max_speed) {
        clamp_scale = max_speed / speed;
        dyn->velocity.x = dyn->velocity.x * clamp_scale;
        dyn->velocity.y = dyn->velocity.y * clamp_scale;
        dyn->velocity.z = dyn->velocity.z * clamp_scale;
    }

    /* Drag: the acceleration gains drag * velocity. pass_fr5 is the fr5 value the original still holds here. */
    if (speed > 0.0f) {
        dyn->accel.x = sh4_fmac(drag, dyn->velocity.x, dyn->accel.x);
        dyn->accel.y = sh4_fmac(drag, dyn->velocity.y, dyn->accel.y);
        dyn->accel.z = sh4_fmac(drag, dyn->velocity.z, dyn->accel.z);
        pass_fr5 = dyn->accel.x;
    } else {
        pass_fr5 = dyn->accel.y;
    }

    /* Angular velocity is limited to min_spin; the momentum is the inverse inertia applied to it. */
    spin = sh4_fsqrt_rm(Vec3_LengthSq(&dyn->ang_velocity));
    if (spin > min_spin) {
        spin_scale = min_spin / spin;
        Vec3_Scale(&dyn->ang_velocity, &dyn->ang_velocity, spin_scale);
        Mat3_Invert(&inertia, &dyn->inv_inertia_world, 0.0f, pass_fr5);
        Mat3_MulVec3(&dyn->ang_momentum, &inertia, &dyn->ang_velocity);
    }

    /* The torque is the angular momentum scaled by drag. */
    momentum_len = sh4_fsqrt_rm(Vec3_LengthSq(&dyn->ang_momentum));
    if (momentum_len > 0.0f) {
        Vec3_Scale(&dyn->torque, &dyn->ang_momentum, drag);
    }
}
