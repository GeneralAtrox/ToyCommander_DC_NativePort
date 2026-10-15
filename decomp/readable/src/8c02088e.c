#include "game.h"

/* Spawns an object at the position of a world locator. Skipped when either id is 0. */
void Locator_SpawnObject(s32 locator_id, s32 mesh_id, s32 res_id, s32 count, u32 value)
{
    Transform *locator;

    if (locator_id == 0 || mesh_id == 0) {
        return;
    }

    locator = World_GetLocator(locator_id);
    World_SpawnObject(&locator->pos, mesh_id, res_id, count, value);
}
