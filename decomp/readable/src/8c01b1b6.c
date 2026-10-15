#include "game.h"

/* Reads the throttle (reverse) and accelerator (accel) of a viewport, each 0..1. With an analog preset they come
 * from the pad triggers (swapped by INPUT_PRESET_SWAP_TRIGGERS) and a trigger under 0.01 counts as released.
 * Otherwise they are digital: 1 while the input map holds the action, else 0. */
void Player_ReadPedals(Viewport *vp, f32 *reverse, f32 *accel)
{
    s32 preset;
    InputMap *input_map;
    PadState *pad;
    f32 reverse_trigger;
    f32 accel_trigger;

    preset = g_inputPresetKind;
    if ((preset & INPUT_PRESET_ANALOG) == 0) {
        input_map = vp->input_map;
        if ((input_map->held & INPUT_ACTION_ACCEL) != 0) {
            *accel = 1.0f;
        } else {
            *accel = 0.0f;
        }
        if ((input_map->held & INPUT_ACTION_REVERSE) != 0) {
            *reverse = 1.0f;
        } else {
            *reverse = 0.0f;
        }
        return;
    }

    pad = vp->pad;
    if ((preset & INPUT_PRESET_SWAP_TRIGGERS) == 0) {
        reverse_trigger = pad->trigger;
        accel_trigger = pad->trigger_b;
    } else {
        reverse_trigger = pad->trigger_b;
        accel_trigger = pad->trigger;
    }

    if (reverse_trigger > 0.01f) {
        *reverse = reverse_trigger;
    } else {
        *reverse = 0.0f;
    }
    if (accel_trigger > 0.01f) {
        *accel = accel_trigger;
    } else {
        *accel = 0.0f;
    }
}
