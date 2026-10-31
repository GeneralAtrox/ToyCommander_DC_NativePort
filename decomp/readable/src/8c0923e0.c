#include "game.h"

/* Reads the pixel at (x, y) of the frame buffer that is not being shown, through the PVR video memory window,
 * and returns it as ARGB8888 (RGB565 expanded to 8 bits per channel, alpha 0xff). */
u32 Lib_ScreenReadPixel(f32 x, f32 y)
{
    u32 surface[8] = {0, 0, 0, 0, 0, 0, 0, 0}; /* KMSURFACEDESC filled by Km_GetFrameBufferSurface; word 0x0c = stride, 0x1c = buffer */
    u32 surface_stride;
    u32 shown_buffer;
    u32 frame_buffer;
    f32 row_f;
    u32 row;
    f32 offset_f;
    u32 index;
    u32 address;
    u32 pixel;
    u32 red;
    u32 green;
    u32 blue;

    Km_GetFrameBufferSurface((KMSURFACEDESC *)surface);
    surface_stride = *(u32 *)((u8 *)surface + 0x0c);
    shown_buffer = *(u32 *)((u8 *)surface + 0x1c);
    if (shown_buffer == g_frameBuffer0Addr) {
        frame_buffer = g_frameBuffer1Addr;
    } else {
        frame_buffer = g_frameBuffer0Addr;
    }

    /* Clamp the large values into the range the truncation handles. */
    row_f = y;
    if (y > 2147483600.0f) {
        row_f = y + (-4294967300.0f);
    }
    row = (u32)sh4_ftrc(row_f);

    offset_f = Shc_U32ToF32(row * surface_stride) + x;
    sh4_set_fr(0, offset_f);
    index = Shc_F32ToU32();

    address = frame_buffer + (index << 1);
    pixel = *(u16 *)(uintptr_t)(0xa5000000u | address);

    red = (pixel >> 11) & 0x1fu;
    green = (pixel >> 5) & 0x3fu;
    blue = pixel & 0x1fu;
    return 0xff000000u | (red << 19) | (green << 10) | (blue << 3);
}
