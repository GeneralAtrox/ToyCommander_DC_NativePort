#include "game.h"

/* Sets the two overlay text colours (the second is the shadow colour) from RGB floats; alpha is forced opaque. */
void Overlay_SetTextColors(f32 r, f32 g, f32 b, f32 r_b, f32 g_b, f32 b_b)
{
    ColorRgbF color;

    color.r = r;
    color.g = g;
    color.b = b;
    g_overlayTextColor = Color_PackRgb(&color) | 0xff000000u;

    color.r = r_b;
    color.g = g_b;
    color.b = b_b;
    g_overlayTextColorB = Color_PackRgb(&color) | 0xff000000u;
}
