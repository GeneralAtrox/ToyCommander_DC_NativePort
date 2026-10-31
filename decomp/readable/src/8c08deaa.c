#include "game.h"

/* Handler stored at word 0x3c of the object: takes the object and a key, returns a column index. */
typedef u32 (*ObjectIndexFn)(s32 object, u32 key);

/* Looks up a word in the 0x6c-byte-row table that follows g_movieFrameLag: the row comes from
 * Lib_MovieResolveValue(key), the 12-byte column from the object's own handler. */
u32 Lib_MovieLookupFrameLag(void *object, u32 key)
{
    s32 param_1 = (s32)(uintptr_t)object;
    u32 saved[3];
    ObjectIndexFn get_column;
    u32 column;
    s32 row;
    u8 *table;

    saved[0] = key;
    saved[1] = key;

    get_column = *(ObjectIndexFn *)((u8 *)(uintptr_t)param_1 + 0x3c);
    column = get_column(param_1, key);
    saved[2] = column;

    row = Lib_MovieResolveValue((void *)(uintptr_t)((s32)saved[0]));

    table = (u8 *)&g_movieFrameLag + 4;
    return *(u32 *)(table + (u32)row * 0x6cu + column * 12u);
}
