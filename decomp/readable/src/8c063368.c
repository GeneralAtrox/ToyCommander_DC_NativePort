#include "game.h"

/* Recomputes the body's world-space inverse inertia for the new rotation, then the angular momentum from the
 * angular velocity. */
void RigidDyn_UpdateWorldInertia(RigidDynamics *dyn, const Mat3 *rot)
{
    Mat3 *inv_inertia_world = &dyn->inv_inertia_world;

    Xmtrx_LoadMat3(rot);
    Xmtrx_RotateMat3(&dyn->inv_inertia);
    Xmtrx_StoreMat3(inv_inertia_world);
    Mat3_MulVec3Transposed(&dyn->ang_momentum, inv_inertia_world, &dyn->ang_velocity, 0.0f, 0.0f, 0.0f, sh4_fr(7));
}
