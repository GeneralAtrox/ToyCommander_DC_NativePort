#include "game.h"

/* Polls the input devices and, if a button is pressed, stores it in binding and marks a capture as busy.
 * Returns 1 when a button was captured, 0 otherwise. */
s32 Input_CaptureBinding(InputBinding *binding)
{
    PadSlot *pad;
    s32 slotIndex;
    u32 mouseButtons;

    if (g_bindCaptureBusy != 0 || binding->buttons != 0) {
        if (g_mouseButtons != 0) {
            return 0;
        }
        g_bindCaptureBusy = 0;
        binding->buttons = 0;
    }

    Pad_PollAll();

    mouseButtons = g_mouseButtons;
    if (mouseButtons != 0) {
        binding->device = INPUT_DEVICE_MOUSE;
        binding->buttons = mouseButtons;
        g_bindCaptureBusy = 1;
        return 1;
    }

    for (slotIndex = 0; slotIndex < PAD_SLOT_COUNT; slotIndex++) {
        pad = &g_pads[slotIndex];
        if (pad->type != 0 && pad->pressed != 0) {
            binding->device = INPUT_DEVICE_JOYPAD;
            binding->buttons = pad->pressed;
            binding->joy = slotIndex;
            g_bindCaptureBusy = 1;
            return 1;
        }
    }

    return 0;
}
