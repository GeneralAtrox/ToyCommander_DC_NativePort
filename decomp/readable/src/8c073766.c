#include "game.h"

/* Returns the material of descriptor 'index' from the list, loaded through the material cache.
 * Index -1 or past the end of the list gives the default material. */
Material *Lib_MaterialLoadFromList(s32 index, const LibMaterialList *list)
{
    u8 *desc;
    s32 entry;

    if (index == -1 || index >= list->count) {
        return &g_defaultMaterial;
    }
    desc = list->entries + index * LIB_MATERIAL_DESC_SIZE;
    entry = Lib_CacheAcquire(&g_libMaterialCache, (u32)(uintptr_t)desc, 0u);
    return (Material *)(uintptr_t)(u32)entry;
}
