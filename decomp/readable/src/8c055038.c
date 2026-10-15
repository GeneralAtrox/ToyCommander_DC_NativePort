#include "game.h"

/* Converts one colour component in 0..1 to a byte. Negative components give 0 and components of 1.0 or more
 * (and NaN) give 255; the test is on the float's bits, so -0.0 and NaN are handled as the hardware does. */
static u32 color_component_to_byte(f32 component)
{
    union {
        f32 f;
        u32 u;
    } bits;
    f32 scaled;
    s32 truncated;

    bits.f = component;
    scaled = component * 255.0f;
    if ((bits.u & 0x80000000u) != 0) {
        return 0;
    }
    if (bits.u >= 0x3f800000u) {
        return 255;
    }
    truncated = sh4_ftrc(scaled);
    return (u32)truncated;
}

/* Packs an RGB colour in 0..1 into 0x00RRGGBB, each component scaled to 0..255. */
u32 Color_PackRgb(const ColorRgbF *color)
{
    u32 red;
    u32 green;
    u32 blue;

    red = color_component_to_byte(color->r);
    green = color_component_to_byte(color->g);
    blue = color_component_to_byte(color->b);
    return (red << 16) | (green << 8) | blue;
}
