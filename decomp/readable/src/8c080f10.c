#include "game.h"

/* Updates one pad slot from its port's device. Returns 1 when the pad became g_pad. */
static u32 padRefreshSlot(PadSlot *slot, LibPadDevice *device, s32 index, u32 mask_bit)
{
    u32 old_type;
    u32 type;

    old_type = slot->type;
    slot->type = *device->type;
    slot->caps = device->caps;
    if (slot->type != 0u) {
        if (Pad_IsCompatible(index) != 0) {
            g_padCount += 1;
            g_padMask |= mask_bit;
            if (g_padPrimaryLocked == 0u) {
                g_pad = slot;
                return 1u;
            }
            return 0u;
        }
    }

    type = slot->type | PAD_SLOT_ABSENT;
    if ((old_type & PAD_SLOT_ABSENT) == 0u) {
        /* The device was present last time: clear the slot's input. */
        slot->pressed = 0u;
        slot->released = 0u;
        slot->held = 0u;
        slot->caps = 0u;
        slot->unknown_14 = 0u;
        slot->stick_y = 0.0f;
        slot->stick_x = 0.0f;
        slot->unknown_20 = 0u;
        slot->trigger_b = 0.0f;
        slot->trigger = 0.0f;
    }
    slot->type = type;
    return 0u;
}

/* Re-reads the device of each pad port, from port 3 down to port 0, and updates the matching
 * slot in g_pads. The first compatible pad becomes g_pad (until the primary pad is locked);
 * g_padPrimaryLocked is set after the loop when a pad became g_pad. */
void Lib_PadRefresh(void)
{
    u32 mask_bit;
    u32 primary_chosen;
    s32 index;
    LibPadDevice *device;

    /* The original ORs a stack word into g_padMask here, which it never initializes;
     * the harness pins that word to 0. */
    mask_bit = 0u;
    primary_chosen = 0u;
    g_padCount = 0;
    g_padMask = 0u;

    for (index = LIB_PAD_PORTS - 1; index >= 0; index--) {
        device = pdGetPeripheral(g_padPortIds[index]);
        if (device != NULL) {
            if (padRefreshSlot(&g_pads[index], device, index, mask_bit) != 0u) {
                primary_chosen = 1u;
            }
        }
    }

    if (primary_chosen != 0u) {
        g_padPrimaryLocked = 1u;
    }
}
