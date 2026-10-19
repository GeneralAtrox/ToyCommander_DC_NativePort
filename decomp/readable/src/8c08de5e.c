#include "game.h"

/* Method at object + 0x3c: maps (object, key) to a slot index, -1 when none. */
typedef s32 (*SlotLookupFn)(s32 object, u32 key);

/* Looks up the word for (object, key) in the 0x6c-byte rows of 12-byte entries that follow
 * g_movieFrameLag: the row comes from fn_8c08df1c(key), the column from the object's lookup method.
 * Returns the empty function fn_8c08dd30 when the object has no slot for the key. */
u32 fn_8c08de5e(s32 param_1, u32 param_2)
{
    u8 *object = (u8 *)(uintptr_t)(u32)param_1;
    u32 row = (u32)fn_8c08df1c((s32)param_2);
    SlotLookupFn lookup = *(SlotLookupFn *)(object + 0x3c);
    s32 slot = lookup(param_1, param_2);
    u8 *table;

    if (slot == -1)
    {
        return (u32)(uintptr_t)fn_8c08dd30;
    }

    table = (u8 *)&g_movieFrameLag + 4;
    return *(u32 *)(table + row * 0x6cu + (u32)slot * 12u + 4u);
}
