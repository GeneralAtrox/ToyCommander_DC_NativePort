#include "game.h"

/* The original passes r5..r7 to each callee; the callees that return a value in r5 or r7 leave it there. */
static void pass_regs(u32 r5, u32 r6, u32 r7)
{
    sh4_set_r(5, r5);
    sh4_set_r(6, r6);
    sh4_set_r(7, r7);
}

/* Updates an entity's mesh. Bit 0 of parts poses the body's joints and rebuilds its shapes in the scratch
 * areas; bit 1 relights the mesh. The scratch pointer is restored at the end. */
void Entity_UpdateMesh(Entity *e, u32 parts)
{
    u8 *saved_scratch = g_scratchCur;
    MeshNode *node = (MeshNode *)e->body;
    /* The original saves the caller's r10..r13 and restores them on return. */
    u32 saved_r10 = sh4_r(10);
    u32 saved_r11 = sh4_r(11);
    u32 saved_r12 = sh4_r(12);
    u32 saved_r13 = sh4_r(13);
    u32 carried_r5 = parts;
    u32 carried_r6 = sh4_r(6);
    u32 carried_r7 = sh4_r(7);
    JointPose *poses;

    pass_regs(carried_r5, carried_r6, carried_r7);
    poses = Entity_GetJointPoses(e);
    carried_r5 = (u32)(uintptr_t)poses;

    if ((parts & 1) != 0) {
        g_scratchCur = ENTITY_SCRATCH_A(e);
        pass_regs(carried_r5, carried_r6, carried_r7);
        MeshNode_PoseJoints(node, poses);
        carried_r5 = sh4_r(5);
        carried_r6 += sh4_r(6);
        carried_r7 += sh4_r(7);

        g_scratchCur = ENTITY_SCRATCH_SHAPES(e);
        pass_regs(carried_r5, carried_r6, carried_r7);
        MeshNode_UpdateShapes(node);
    }

    if ((parts & 2) != 0) {
        pass_regs(carried_r5, carried_r6, carried_r7);
        Light_SetList(NULL);

        pass_regs(carried_r5, carried_r6, carried_r7);
        Lights_AddWorldLights();
        carried_r5 += sh4_r(5);

        if ((e->state_flags & ENTITY_STATE_NO_GRID) == 0) {
            pass_regs(carried_r5, carried_r6, carried_r7);
            Lights_AddInGridRange(&e->grid);
            carried_r5 += sh4_r(5);
        }

        g_scratchCur = ENTITY_SCRATCH_MESH(e);
        pass_regs(carried_r5, carried_r6, carried_r7);
        MeshNode_UpdateLighting(node);
        carried_r7 += sh4_r(7);
        e->state_flags |= ENTITY_STATE_MESH_LIT;
    }

    g_scratchCur = saved_scratch;
    sh4_set_r(5, carried_r5);
    sh4_set_r(6, carried_r6);
    sh4_set_r(7, carried_r7);
    sh4_set_r(10, saved_r10);
    sh4_set_r(11, saved_r11);
    sh4_set_r(12, saved_r12);
    sh4_set_r(13, saved_r13);
}
