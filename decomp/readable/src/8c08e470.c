#include "game.h"

/* Maps the kind word at +0x14 of a record to a small class code (1..4), or -1 when the kind has none. */
u32 Gfx_ClassifyKind(void *record)
{
    s32 param_1 = (s32)(uintptr_t)record;
    s32 kind = *(s32 *)(uintptr_t)((u32)param_1 + 0x14u);

    switch (kind) {
    case 1:
    case 6:
    case 14:
        return 1u;
    case 2:
    case 5:
    case 7:
    case 8:
    case 11:
        return 2u;
    case 3:
        return 3u;
    case 12:
        return 4u;
    default:
        return 0xffffffffu;
    }
}
