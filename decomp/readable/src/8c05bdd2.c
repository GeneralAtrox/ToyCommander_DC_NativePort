#include "game.h"

/* Draws a closed ring of 16 lines: each point joined to the next, the last one back to the first. */
void Draw_Ring16(const Vec3 *points, u32 color)
{
    s32 i;

    for (i = 0; i < 16; i++) {
        Draw_Line3D(&points[i], &points[(i + 1) & 15], color);
    }
}
