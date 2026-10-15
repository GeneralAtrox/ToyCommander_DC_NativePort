#include "game.h"

/* Releases the model in *slot from g_modelCache and clears the slot. Does nothing for a null slot or an empty one. */
void Model_Release(Mesh **slot)
{
    Mesh *mesh;

    if (slot == NULL) {
        return;
    }
    mesh = *slot;
    if (mesh == NULL) {
        return;
    }
    Lib_CacheRelease(&g_modelCache, (s32)(uintptr_t)mesh);
    *slot = NULL;
}
