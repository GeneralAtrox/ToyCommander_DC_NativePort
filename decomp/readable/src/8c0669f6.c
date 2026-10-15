#include "game.h"

/* Whether the pad in slot index has a device type the requirement accepts and all the capabilities it needs.
 * With no requirement set, every pad is compatible. */
s32 Pad_IsCompatible(s32 index)
{
    PadRequirement *requirement;
    PadSlot *slot;

    requirement = g_padRequirement;
    if (requirement == NULL) {
        return 1;
    }

    slot = &g_pads[index];
    if (slot->type == 0 || (slot->type & PAD_SLOT_ABSENT) != 0) {
        return 0;
    }
    if ((requirement->type_mask & slot->type) == 0) {
        return 0;
    }
    if ((slot->caps & requirement->caps) != requirement->caps) {
        return 0;
    }
    return 1;
}
