#include "game.h"

/* Applies the widescreen option: sets the pixel aspect, scales the viewports by the new aspect and scales the
 * projections of the shared and the level world. Does nothing when the state already matches the option. */
void Display_ApplyWidescreen(void)
{
    f32 scale;

    if (g_optWidescreen == 0) {
        if (g_widescreenApplied == 0) {
            return;
        }
        g_widescreenApplied = 0;
        g_pixelAspect = 1.0f;
        scale = 0.75f;
    } else {
        if (g_widescreenApplied == 1) {
            return;
        }
        g_widescreenApplied = 1;
        g_pixelAspect = WIDESCREEN_ASPECT;
        scale = WIDESCREEN_ASPECT;
    }

    Viewports_ScaleAspect(scale);

    g_sharedWorld.proj.scale_x = g_sharedWorld.proj.scale_x * scale;
    if ((g_gameFlags & GAME_FLAG_SCENE_RUNNING) == 0) {
        return;
    }
    g_levelWorld.proj.scale_x = g_levelWorld.proj.scale_x * scale;
}
