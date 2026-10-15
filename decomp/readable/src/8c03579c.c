#include "game.h"

/* Updates an entity's mesh. Bit 0 of parts poses the body's joints and rebuilds its shapes in the scratch
 * areas; bit 1 relights the mesh. The scratch pointer is restored at the end. */
void Entity_UpdateMesh(Entity *e, u32 parts)
{
    u8 *saved_scratch;
    RigidBody *body;
    JointPose *poses;

    saved_scratch = g_scratchCur;
    body = e->body;
    poses = Entity_GetJointPoses(e);

    if ((parts & 1) != 0) {
        g_scratchCur = ENTITY_SCRATCH_A(e);
        MeshNode_PoseJoints((MeshNode *)body, poses);
        g_scratchCur = ENTITY_SCRATCH_SHAPES(e);
        MeshNode_UpdateShapes((MeshNode *)body);
    }

    if ((parts & 2) != 0) {
        Light_SetList(NULL);
        Lights_AddWorldLights();
        if ((e->state_flags & ENTITY_STATE_NO_GRID) == 0) {
            Lights_AddInGridRange(&e->grid);
        }
        g_scratchCur = ENTITY_SCRATCH_MESH(e);
        MeshNode_UpdateLighting((MeshNode *)body);
        e->state_flags |= ENTITY_STATE_FLAG_1000000;
    }

    g_scratchCur = saved_scratch;
}
