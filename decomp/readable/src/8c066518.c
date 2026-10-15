#include "game.h"

/* ORs together the flags of the bindings that are active: a mouse binding when any of its buttons are held
   (g_mouseButtons), a joypad binding when all its buttons are held on its pad slot (after Pad_PollAll). */
u32 Input_ReadBindings(const InputBinding *bindings, s32 count)
{
    u32 result = 0;
    u32 index;
    const InputBinding *binding;
    PadSlot *pad;

    if (bindings == NULL || count == 0) {
        return result;
    }

    binding = bindings;
    for (index = 0; index < (u32)count; index++) {
        if (binding->device == INPUT_DEVICE_MOUSE) {
            if ((g_mouseButtons & binding->buttons) != 0) {
                result |= binding->unknown_00;
            }
        } else if (binding->device == INPUT_DEVICE_JOYPAD) {
            Pad_PollAll();
            pad = &g_pads[binding->joy];
            if ((pad->held & binding->buttons) == binding->buttons) {
                result |= binding->unknown_00;
            }
        }
        binding++;
    }

    return result;
}
