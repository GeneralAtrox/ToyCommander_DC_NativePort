#include "game.h"

/* Returns the object's cached value at +0x48; when unset (-1), looks it up in a
 * table of 15-byte rows (after g_movieFrameLag) indexed by Obj_GetTypeIndex's result
 * and the object's column at +0x14. */
s32 Lib_MovieResolveValue(void *object)
{
    s32 param_1 = (s32)(uintptr_t)object;
    u8 *object_local = (u8 *)(uintptr_t)(u32)param_1;
    s32 cached = *(s32 *)(object_local + 0x48);
    const s8 *table;
    u32 row;
    u32 column;

    if (cached != -1) {
        return cached;
    }

    row = Obj_GetTypeIndex((void *)(uintptr_t)param_1);
    column = *(u32 *)(object_local + 0x14);
    table = (const s8 *)((const u8 *)&g_movieFrameLag + 0xd84);
    return table[row * 15u + column];
}
