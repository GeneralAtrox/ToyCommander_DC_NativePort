#include "game.h"

/* Refreshes one pad slot from its device record. Returns 1 when Pad_IsCompatible accepts the pad. Otherwise the
 * slot is marked absent, and its input state is cleared the first time it goes absent. */
static u32 pad_update_slot(PadSlot *slot, const LibPadDevice *device, s32 index)
{
    u32 oldType;
    u32 *typeWord;

    oldType = slot->type;
    slot->caps = *(const u32 *)((const u8 *)device + 0x4u);
    typeWord = (u32 *)(uintptr_t)*(const u32 *)((const u8 *)device + 0x30u);
    slot->type = *typeWord;

    if (slot->type != 0u) {
        if (Pad_IsCompatible(index) != 0) {
            return 1u;
        }
    }

    if ((oldType & PAD_SLOT_ABSENT) == 0u) {
        slot->held = 0u;
        slot->pressed = 0u;
        slot->released = 0u;
        slot->stick_x = 0.0f;
        slot->stick_y = 0.0f;
        slot->unknown_14 = 0u;
        slot->trigger = 0.0f;
        slot->trigger_b = 0.0f;
        slot->unknown_20 = 0u;
        slot->caps = 0u;
    }
    slot->type = slot->type | PAD_SLOT_ABSENT;
    return 0u;
}

/* Scans the pad ports from the last slot down to the first, counting the pads that are present. The first
 * counted pad becomes g_pad unless the primary pad is locked, and then the primary pad is locked. */
void Lib_PadRefresh(void)
{
    /* The original ORs a stack word into g_padMask here. It is never initialized, and the harness reads it as 0. */
    u32 maskBit = 0u;
    u32 primaryFound = 0u;
    LibPadDevice *device;
    s32 i;

    g_padCount = 0;
    g_padMask = 0u;

    for (i = PAD_SLOT_COUNT - 1; i >= 0; i--) {
        device = (LibPadDevice *)(uintptr_t)fn_8c0b3784((s32)g_padPortIds[i]);
        if (device != NULL) {
            if (pad_update_slot(&g_pads[i], device, i) != 0u) {
                g_padCount = g_padCount + 1;
                g_padMask = g_padMask | maskBit;
                if (g_padPrimaryLocked == 0u) {
                    g_pad = &g_pads[i];
                    primaryFound = 1u;
                }
            }
        }
        maskBit = maskBit >> 1;
    }

    if (primaryFound != 0u) {
        g_padPrimaryLocked = 1u;
    }
}
