#include "game.h"

/* Returns the word at offset 0x18 of the given object, or 0 when there is no object. */
u32 Obj_GetTypeIndex(void *object)
{
    s32 param_1 = (s32)(uintptr_t)object;
    const u8 *object_local = (const u8 *)(uintptr_t)(u32)param_1;

    if (object_local == NULL) {
        return 0u;
    }

    return *(const u32 *)(object_local + 0x18);
}
