#include "game.h"

/* Keeps the world's heap cursor at the scratch cursor, so the scratch allocated while posing is kept. */
static void Entity_StoreScratchCursor(void)
{
    WorldMemory *mem = WORLD_MEMORY(g_world);

    mem->heap_cur = g_scratchCur;
}

/* Poses the entity's mesh, then links the entity into the grid and relights it when relight is set.
 * Entities with ENTITY_STATE_NO_GRID stay out of the grid. */
void Entity_UpdateNodeAndLights(Entity *e, s32 relight)
{
    RigidBody *body = e->body;
    JointPose *poses = Entity_GetJointPoses(e);

    MeshNode_Update((MeshNode *)body, (u32)(uintptr_t)poses, MESH_UPDATE_A | MESH_UPDATE_B);
    Entity_StoreScratchCursor();

    if (relight != 0) {
        Light_SetList(NULL);
        Lights_AddWorldLights();
    }

    if ((e->state_flags & ENTITY_STATE_NO_GRID) == 0) {
        GridNode_Insert(&e->grid);
        if (relight == 0) {
            return;
        }
        Lights_AddInGridRange(&e->grid);
    } else {
        e->grid.cells[0] = GRID_CELL_NONE;
    }

    if (relight != 0) {
        MeshNode_UpdateLighting((MeshNode *)body);
        Entity_StoreScratchCursor();
    }
}
