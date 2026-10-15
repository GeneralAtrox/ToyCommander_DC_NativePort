#include "game.h"

/* Status of a pad slot: PAD_STATUS_READY if the slot has a device, PAD_STATUS_UNSUPPORTED if it
 * only has device type bits without the absent flag, PAD_STATUS_NONE for a free slot. */
s32 Pad_GetStatus(const PadSlot *pad)
{
    u32 type = pad->type;

    if ((type & PAD_SLOT_ABSENT) == 0u) {
        return PAD_STATUS_READY;
    }
    type = type & ~PAD_SLOT_ABSENT;
    if (type != 0u) {
        return PAD_STATUS_UNSUPPORTED;
    }
    return PAD_STATUS_NONE;
}
