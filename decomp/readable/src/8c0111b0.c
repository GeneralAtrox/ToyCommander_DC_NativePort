#include "game.h"

/* Per-frame update of the current world's objects. Each object's mesh node and grid node are updated. A grid
 * update that returns 0 continues at the object World_FreeObject gives back; otherwise it continues at the next
 * in-use object. */
void World_UpdateObjects(void)
{
    WorldMemory *mem;
    WorldObject *obj;
    s32 updateArg;

    mem = WORLD_MEMORY(g_world);
    if (mem->objects.used == 0) {
        return;
    }
    g_scratchCur = mem->heap_cur;
    obj = (WorldObject *)mem->objects.active;

    while (obj != NULL) {
        Anim_Advance((MeshNode *)(uintptr_t)((s32)(uintptr_t)WORLD_OBJECT_NODE(obj)), g_gameTime);
        updateArg = WorldObject_GetUpdateArg(obj);
        MeshNode_Update(WORLD_OBJECT_NODE(obj), updateArg, MESH_UPDATE_A | MESH_UPDATE_B);

        /* The calls above may change g_world, so it is read again. */
        mem = WORLD_MEMORY(g_world);
        mem->heap_cur = g_scratchCur;

        if (GridNode_Update(&obj->grid) == 0) {
            obj = World_FreeObject(obj);
        } else {
            obj = obj->next;
        }
    }
}
