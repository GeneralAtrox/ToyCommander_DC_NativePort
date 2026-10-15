#include "game.h"

/* Draws a Gouraud-shaded, alpha-blended quad: submits the translucent-list header g_pvrHeaders[9],
 * then sends the four corners in strip order (top-left, top-right, bottom-left, bottom-right). */
void Draw_GouraudRectAlpha(u32 argb_tl, u32 argb_tr, u32 argb_br, u32 argb_bl, f32 x0, f32 y0, f32 x1, f32 y1, f32 z)
{
    PvrPolyHeader *header = &g_pvrHeaders[9];

    PvrHeader_Submit(header);

    PvrVertex_SendColorCopy(x0, y0, z, argb_tl);
    PvrVertex_SendColorCopy(x1, y0, z, argb_tr);
    PvrVertex_SendColorCopy(x0, y1, z, argb_bl);
    PvrVertex_SendColorEndCopy(x1, y1, z, argb_br);
}
