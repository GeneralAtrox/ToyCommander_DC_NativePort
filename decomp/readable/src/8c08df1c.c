#include "game.h"

/* Returns the object's cached value at +0x48; when unset (-1), looks it up in a
 * table of 15-byte rows (after g_movieFrameLag) indexed by fn_8c097b54's result
 * and the object's column at +0x14. */
s32 fn_8c08df1c(s32 param_1)
{
    u8 *object = (u8 *)(uintptr_t)(u32)param_1;
    s32 cached = *(s32 *)(object + 0x48);
    const s8 *table;
    u32 row;
    u32 column;

    if (cached != -1) {
        return cached;
    }

    row = fn_8c097b54(param_1);
    column = *(u32 *)(object + 0x14);
    table = (const s8 *)((const u8 *)&g_movieFrameLag + 0xd84);
    return table[row * 15u + column];
}
