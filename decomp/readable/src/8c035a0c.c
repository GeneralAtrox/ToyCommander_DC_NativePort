#include "game.h"

/* One physics step for a kind-11 unit: clears tiny linear velocities, integrates the body, flags it as moved when
 * its transform changed, and refreshes the world inertia tensor and angular velocity. */
void Physics_StepEntityKind11(Entity *entity)
{
    RigidBody *body = entity->body;
    RigidDynamics *dyn = &body->dyn;
    Transform before;
    f32 speed_sq;

    if (body->flags != 0) {
        return;
    }

    speed_sq = Vec3_LengthSq(&dyn->velocity);
    if (speed_sq < 1e-06f) {
        dyn->velocity.x = 0.0f;
        dyn->velocity.y = 0.0f;
        dyn->velocity.z = 0.0f;
    }

    before = body->xform;
    RigidDynamics_Integrate(dyn, &body->xform);
    if (!Transform_Equal(&before, &body->xform)) {
        entity->event_flags |= ENTITY_EVENT_MOVED;
    }

    Mat3_RotateInertia(&dyn->inv_inertia_world, &body->xform.rot, &dyn->inv_inertia);
    Mat3_Scale(&dyn->inv_inertia_world, &dyn->inv_inertia_world, 0.090909086f);
    Mat3_MulVec3(&dyn->ang_velocity, &dyn->inv_inertia_world, &dyn->ang_momentum);
}
