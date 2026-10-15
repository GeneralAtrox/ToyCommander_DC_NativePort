#include "game.h"

/* Waits for rendering and the vertical blank, then copies the frame buffer into dst. */
void Screen_ReadFrameBuffer(void *dst)
{
    u8 surface[36];

    Pvr_WaitRenderDone();
    Km_WaitVSync();
    Km_GetFrameBufferSurface((KMSURFACEDESC *)surface);
    Km_ReadSurface(dst, (KMSURFACEDESC *)surface);
}
