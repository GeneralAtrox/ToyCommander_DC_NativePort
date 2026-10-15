#include "game.h"

/* Draws an opaque disc: selects the Gouraud opaque header for the list, then draws the disc with it. */
void Draw_DiscOpaque(const Vec2 *center, u32 center_argb, u32 mid_argb, u32 rim_argb, f32 radius_a, f32 radius_b)
{
    PvrHeader_Submit(&g_pvrHeaders[PVR_HEADER_GOURAUD]);
    Draw_Disc(center, center_argb, mid_argb, rim_argb, radius_a, radius_b);
}
