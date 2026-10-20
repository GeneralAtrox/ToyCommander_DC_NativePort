#include "game.h"

/* Clears each viewport's trigger latch and applies the preset to its input map, as joypad i. */
void Input_ApplyPresetAll(s32 preset)
{
    s32 i;

    for (i = 0; i < VIEWPORT_COUNT; i++) {
        Viewport *vp = &g_viewports[i];

        vp->trigger_latch = 0;
        InputMap_ApplyPreset(vp->input_map, i, preset);
    }
}
