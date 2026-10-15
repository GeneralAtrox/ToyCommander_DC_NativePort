#include "game.h"

/* Adds or subtracts an offset (from Mat3_MulVec3) to the node's position at +0x24 and then calls
 * Shc_BitfieldStore with the direction and the node's flags word. Does nothing when the node has no
 * shape, or when its POS_SET flag already matches the direction. */
void Body_SetMeshOffsetAdded(RigidBody *body, s32 added)
{
    s32 param_r4 = (s32)(uintptr_t)body;
    u8 *node = (u8 *)(uintptr_t)(u32)param_r4;
    u32 direction = (added != 0) ? 1u : 0u;
    u32 shape;
    f32 offset[3] = {0.0f, 0.0f, 0.0f};
    f32 *pos = (f32 *)(node + 0x24);
    s32 i;

    shape = *(u32 *)(node + 0x34);
    if (shape == 0) {
        return;
    }
    if (direction == (MESH_NODE_FLAGS(node) & MESH_NODE_POS_SET)) {
        return;
    }

    Mat3_MulVec3((Vec3 *)offset, (const Mat3 *)node, (const Vec3 *)(uintptr_t)(shape + 0xc));

    for (i = 0; i < 3; i++) {
        if (direction == 0) {
            pos[i] = pos[i] - offset[i];
        } else {
            pos[i] = pos[i] + offset[i];
        }
    }

    Shc_BitfieldStore(direction, 0x1f01u, (u32 *)(node + 0x30));
}
