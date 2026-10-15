#include "game.h"

/* Runs the update steps selected by the MESH_UPDATE_* bits in parts. Each step gets the node, step A also gets arg. */
void MeshNode_Update(MeshNode *node, u32 arg, u32 parts)
{
    if ((parts & MESH_UPDATE_A) != 0) {
        MeshNode_PoseJoints((MeshNode *)node, (const JointPose *)(uintptr_t)arg);
    }
    if ((parts & MESH_UPDATE_B) != 0) {
        MeshNode_UpdateShapes((MeshNode *)node);
    }
    if ((parts & MESH_UPDATE_C) != 0) {
        MeshNode_CullToFrustum((MeshNode *)node);
    }
}
