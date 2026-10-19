#include "game.h"

/* Returns the word at offset 0x18 of the given object, or 0 when there is no object. */
u32 fn_8c097b54(s32 param_1)
{
    const u8 *object = (const u8 *)(uintptr_t)(u32)param_1;

    if (object == NULL) {
        return 0u;
    }

    return *(const u32 *)(object + 0x18);
}
