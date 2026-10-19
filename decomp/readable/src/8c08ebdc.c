#include "game.h"

/* Links an owner and an object to each other (either may be given; the other is found from it): owner word 0xc0
 * points to the object, object word 0x00 back to the owner. Initialises the object when its word 0x44 is clear,
 * then, unless owner word 0xc4 is set, processes entries until there are none left or one is handled. */
void fn_8c08ebdc(s32 param_1, u32 param_2)
{
    u8 *owner = (u8 *)(uintptr_t)(u32)param_1;
    u8 *link = (u8 *)(uintptr_t)param_2;
    u32 data;
    u32 entry = 0u; /* fn_8c08ea7c does not always set it */
    s32 handle;

    data = link != NULL ? *(u32 *)(link + 0x08) : 0u;
    if (owner == NULL) {
        if (link == NULL) {
            return;
        }
        owner = *(u8 **)link;
    } else if (link == NULL) {
        link = *(u8 **)(owner + 0xc0);
    }
    if (link == NULL || owner == NULL) {
        return;
    }

    *(u8 **)(owner + 0xc0) = link;
    *(u8 **)link = owner;
    if (*(u32 *)(link + 0x44) == 0u) {
        fn_8c098cb4((u32)(uintptr_t)link, data, *(u32 *)(owner + 0xc8));
    }
    if (*(u32 *)(owner + 0xc4) != 0u) {
        return;
    }

    for (;;) {
        handle = fn_8c08ea7c((s32)(uintptr_t)owner, (u32)(uintptr_t)&entry, data, 0x4000);
        if (handle == 0) {
            return;
        }
        if (fn_8c08e6ea((s32)(uintptr_t)owner, entry, (s32)data, handle) != 0u) {
            return;
        }
    }
}
