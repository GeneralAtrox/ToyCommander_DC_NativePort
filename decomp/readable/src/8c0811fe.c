#include "game.h"

/* Reads one pad's device record into its slot: the sticks and triggers as floats, the stick direction bits
 * added to held, and the soft-reset combo that sets g_exitRequest bit 0 while it is held. */
void Lib_PadReadSlot(PadSlot *pad)
{
    LibPadDevice *device;
    u32 held;

    device = pdGetPeripheral(*(const u32 *)(uintptr_t)pad->port);
    if (device == NULL) {
        return;
    }

    /* Sticks run -128..127; they are shifted to 0..255 before scaling to -1..1 (the y axis is flipped). */
    pad->stick_x = Math_LerpProgress(-1.0f, 1.0f, 255.0f, (f32)device->stick_x + 128.0f);
    pad->stick_y = Math_LerpProgress(1.0f, -1.0f, 255.0f, (f32)device->stick_y + 128.0f);
    pad->trigger = Math_LerpProgress(0.0f, 1.0f, 255.0f, (f32)device->trigger);
    pad->trigger_b = Math_LerpProgress(0.0f, 1.0f, 255.0f, (f32)device->trigger_b);

    held = device->held;
    if (pad->stick_x < -0.6666667f) {
        held |= PAD_STICK_LEFT;
    }
    if (pad->stick_x > 0.6666666f) {
        held |= PAD_STICK_RIGHT;
    }
    if (pad->stick_y < -0.6666667f) {
        held |= PAD_STICK_DOWN;
    }
    if (pad->stick_y > 0.6666666f) {
        held |= PAD_STICK_UP;
    }
    pad->held = held;

    if ((g_exitRequest & 1u) != 0) {
        return;
    }
    if ((pad->held & PAD_RESET_COMBO) == PAD_RESET_COMBO) {
        if (g_padResetSlot == NULL) {
            g_exitRequest |= 1u;
            g_padResetSlot = pad;
        }
    } else if (g_padResetSlot == pad) {
        g_padResetSlot = NULL;
        g_exitRequest &= ~1u;
    }
}
