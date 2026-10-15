#include "game.h"

/* Draws a box as 12 lines: 4 around the first face (corners 0-3), 4 around the second (corners 4-7),
 * and 4 joining the two faces. */
void Draw_Box3D(const Vec3 *corners, u32 color)
{
    PvrHeader_Submit(g_pvrHeaders);

    Draw_Line3D(&corners[0], &corners[1], color);
    Draw_Line3D(&corners[1], &corners[2], color);
    Draw_Line3D(&corners[2], &corners[3], color);
    Draw_Line3D(&corners[3], &corners[0], color);

    Draw_Line3D(&corners[4], &corners[5], color);
    Draw_Line3D(&corners[5], &corners[6], color);
    Draw_Line3D(&corners[6], &corners[7], color);
    Draw_Line3D(&corners[7], &corners[4], color);

    Draw_Line3D(&corners[0], &corners[4], color);
    Draw_Line3D(&corners[1], &corners[5], color);
    Draw_Line3D(&corners[2], &corners[6], color);
    Draw_Line3D(&corners[3], &corners[7], color);
}
