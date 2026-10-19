#include "game.h"

/* Handler stored at word 0x3c of the object: takes the object and a key, returns a column index. */
typedef u32 (*ObjectIndexFn)(s32 object, u32 key);

/* Looks up a word in the 0x6c-byte-row table that follows g_movieFrameLag: the row comes from
 * fn_8c08df1c(key), the 12-byte column from the object's own handler. */
u32 fn_8c08deaa(s32 param_1, u32 param_2)
{
    u32 saved[3];
    ObjectIndexFn get_column;
    u32 column;
    s32 row;
    u8 *table;

    saved[0] = param_2;
    saved[1] = param_2;

    get_column = *(ObjectIndexFn *)((u8 *)(uintptr_t)param_1 + 0x3c);
    column = get_column(param_1, param_2);
    saved[2] = column;

    row = fn_8c08df1c((s32)saved[0]);

    table = (u8 *)&g_movieFrameLag + 4;
    return *(u32 *)(table + (u32)row * 0x6cu + column * 12u);
}
