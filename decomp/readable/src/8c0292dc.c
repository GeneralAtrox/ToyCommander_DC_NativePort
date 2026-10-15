#include "game.h"

/* Submits the disc's translucent header, then draws the disc with the given colours and radii. */
void Draw_DiscAlpha(const Vec2 *center, u32 center_argb, u32 mid_argb, u32 rim_argb, f32 radius_a, f32 radius_b)
{
    PvrPolyHeader *header = &g_pvrHeaders[9];

    PvrHeader_Submit(header);
    Draw_Disc(center, center_argb, mid_argb, rim_argb, radius_a, radius_b);
}
