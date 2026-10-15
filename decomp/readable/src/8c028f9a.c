#include "game.h"

/* Fills the screen with a two-band vertical gradient: the top band runs from y = 0 to split_y
   (top to mid colour), the bottom band from split_y to the bottom edge (mid to bottom colour). */
void Menu_DrawGradient(u32 argb_top, u32 argb_mid, u32 argb_bottom, f32 split_y)
{
    f32 depth = 1e-5f;

    Draw_GouraudRect(argb_top, argb_top, argb_mid, argb_mid,
                     0.0f, 0.0f, g_screenWidth - 1.0f, split_y, depth);

    Draw_GouraudRect(argb_mid, argb_mid, argb_bottom, argb_bottom,
                     0.0f, split_y, g_screenWidth - 1.0f, g_screenHeight - 1.0f, depth);
}
