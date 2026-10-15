#include "game.h"

/* Applies the preset to the input map of every viewport; viewport i is joy i. */
void Input_ApplyPresetAll(s32 preset)
{
    s32 joy;

    for (joy = 0; joy < VIEWPORT_COUNT; joy++) {
        Viewport *vp = &g_viewports[joy];

        *(u32 *)((u8 *)vp + 0x21c) = 0;
        InputMap_ApplyPreset(VIEWPORT_INPUT_MAP(vp), joy, preset);
    }
}
