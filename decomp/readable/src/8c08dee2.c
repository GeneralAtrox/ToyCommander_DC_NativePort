#include "game.h"

/* Looks up a word in the 9-column table that follows g_movieFrameLag: the column comes from the object's
 * callback at +0x3c, the row from Lib_MovieResolveValue(param_2). */
u32 Lib_MovieLookupWord(void *object, u32 key)
{
    s32 param_1 = (s32)(uintptr_t)object;
    typedef u32 (*ColumnFn)(s32 self, u32 arg);
    typedef struct TableEntry {
        u32 unknown_00;
        u32 unknown_04;
        u32 value;
    } TableEntry;
    typedef TableEntry TableRow[9]; /* 0x6c bytes */

    ColumnFn get_column = *(ColumnFn *)((u8 *)(uintptr_t)(u32)param_1 + 0x3c);
    u32 column = get_column(param_1, key);
    s32 row = Lib_MovieResolveValue((void *)(uintptr_t)((s32)key));
    TableRow *table = (TableRow *)((u8 *)&g_movieFrameLag + 4);

    return table[row][column].value;
}
