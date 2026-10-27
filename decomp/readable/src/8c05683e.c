#include "game.h"

/* Clamps a channel value (already scaled to 0..255) to a byte. */
static u8 Screen_ChannelToByte(f32 value)
{
    if (value > 255.0f) {
        return 255;
    }
    if (0.0f > value) {
        return 0;
    }
    return (u8)sh4_ftrc(value);
}

/* Reads the frame buffer into buf. An RGB565 frame is then expanded in place to 3 bytes per pixel, working from the
 * last pixel back to the first, so each source pixel is read before its bytes are overwritten. */
void *Screen_CaptureRgb(void *buf)
{
    const s32 pixel_count = 640 * 480;
    const f32 scale_5bit = 8.2258064516f; /* 255 / 31 */
    const f32 scale_6bit = 4.0476190476f; /* 255 / 63 */
    const f32 rounding = 0.5f;
    u16 *pixels;
    s32 index;

    if (buf == 0) {
        return 0;
    }

    Screen_ReadFrameBuffer(buf);

    if (g_frameBufferFormat != FB_FORMAT_RGB565) {
        return buf;
    }

    pixels = (u16 *)buf;
    for (index = pixel_count - 1; index >= 0; index--) {
        u16 pixel = pixels[index];
        f32 blue = (f32)(pixel & 0x1f);
        f32 green = (f32)((pixel >> 5) & 0x3f);
        f32 red = (f32)((pixel >> 11) & 0x1f);
        u8 *out = (u8 *)buf + 3 * index;

        out[0] = Screen_ChannelToByte(sh4_fmac(scale_5bit, blue, rounding));
        out[1] = Screen_ChannelToByte(sh4_fmac(scale_6bit, green, rounding));
        out[2] = Screen_ChannelToByte(sh4_fmac(scale_5bit, red, rounding));
    }

    return buf;
}
