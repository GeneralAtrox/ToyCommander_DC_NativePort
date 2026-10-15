#include "game.h"

/* Scales v down to length max_len when it is longer. Returns 1 when it was scaled, 0 when it was left alone. */
static s32 Vec3_LimitLength(Vec3 *v, f32 max_len)
{
    f32 len = sh4_fsqrt_rm(Vec3_LengthSq(v));
    f32 scale;

    if (len > max_len) {
        scale = max_len / len;
        v->z = v->z * scale;
        v->y = v->y * scale;
        v->x = v->x * scale;
        return 1;
    }
    return 0;
}

/* Caps the linear and angular velocity of a body, then sets its torque from the angular momentum. */
void Entity_LimitBodyMotion(Entity *ent)
{
    /* The original's literal is -0.0019999999f, one step from -0.002f. */
    const f32 spin_damping = -0.0019999999f;
    RigidDynamics *dyn = &ent->body->dyn;
    Mat3 inverse;
    f32 momentum_len;

    dyn->accel.x = 0.0f;
    dyn->accel.y = 0.0f;
    dyn->accel.z = 0.0f;
    dyn->torque.x = 0.0f;
    dyn->torque.y = 0.0f;
    dyn->torque.z = 0.0f;

    Vec3_LimitLength(&dyn->velocity, BODY_MAX_SPEED);

    if (Vec3_LimitLength(&dyn->ang_velocity, BODY_MAX_SPIN)) {
        Mat3_Invert(&inverse, &dyn->inv_inertia_world, 0.0f, dyn->ang_velocity.y);
        Mat3_MulVec3(&dyn->ang_momentum, &inverse, &dyn->ang_velocity);
    }

    momentum_len = sh4_fsqrt_rm(Vec3_LengthSq(&dyn->ang_momentum));
    if (momentum_len > 0.0f) {
        dyn->torque.x = dyn->ang_momentum.x * spin_damping;
        dyn->torque.y = dyn->ang_momentum.y * spin_damping;
        dyn->torque.z = dyn->ang_momentum.z * spin_damping;
    }
}
