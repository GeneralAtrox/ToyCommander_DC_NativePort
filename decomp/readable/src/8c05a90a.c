#include "game.h"

/* Applies an impulse at a world point: changes the linear velocity and the angular momentum about the centre
 * of mass, then hands the new angular momentum to S25 to get the angular velocity. */
void RigidBody_ApplyImpulse(RigidBody *body, const Vec3 *point, const Vec3 *impulse)
{
    RigidDynamics *dyn = &body->dyn;
    const Vec3 *pos = &body->xform.pos;
    f32 inv_mass;
    f32 dv_x, dv_y, dv_z;
    f32 lever_x, lever_y, lever_z;
    f32 ang_impulse_x, ang_impulse_y, ang_impulse_z;

    inv_mass = 1.0f / (dyn->mass * RIGID_IMPULSE_MASS_SCALE);
    dv_x = impulse->x * inv_mass;
    dv_y = impulse->y * inv_mass;
    dv_z = impulse->z * inv_mass;

    dyn->velocity.x = dyn->velocity.x + dv_x;
    dyn->velocity.y = dyn->velocity.y + dv_y;
    dyn->velocity.z = dyn->velocity.z + dv_z;

    lever_x = point->x - pos->x;
    lever_y = point->y - pos->y;
    lever_z = point->z - pos->z;

    ang_impulse_x = lever_y * impulse->z - lever_z * impulse->y;
    ang_impulse_y = lever_z * impulse->x - lever_x * impulse->z;
    ang_impulse_z = lever_x * impulse->y - lever_y * impulse->x;

    dyn->ang_momentum.x = dyn->ang_momentum.x + ang_impulse_x;
    dyn->ang_momentum.y = dyn->ang_momentum.y + ang_impulse_y;
    dyn->ang_momentum.z = dyn->ang_momentum.z + ang_impulse_z;

    Mat3_MulVec3(&dyn->ang_velocity, &dyn->inv_inertia_world, &dyn->ang_momentum);
}
