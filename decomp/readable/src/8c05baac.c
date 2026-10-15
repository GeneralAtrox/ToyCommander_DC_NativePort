#include "game.h"

/* Draws a box as 12 lines between its 8 corners: corners 0-3 form one face, 4-7 the opposite face,
 * and each corner i is joined to i + 4. Submits g_pvrHeaders[0] before drawing. */
void Draw_Box3DB(const Vec3 *corners, u32 color)
{
    PvrHeader_Submit(&g_pvrHeaders[0]);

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
