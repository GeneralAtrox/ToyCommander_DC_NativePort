#include "game.h"

/* Splits a packed 0xRRGGBB colour into float channels in 0..1. */
void Color_UnpackRgb(u32 rgb, ColorRgbF *out)
{
    f32 scale = g_byteToUnit;
    u32 red = (rgb >> 16) & 0xff;
    u32 green = (rgb >> 8) & 0xff;
    u32 blue = rgb & 0xff;

    out->r = (f32)red * scale;
    out->g = (f32)green * scale;
    out->b = (f32)blue * scale;
}
