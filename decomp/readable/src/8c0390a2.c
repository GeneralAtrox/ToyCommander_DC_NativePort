#include "game.h"

/* Writes the first four corners, moved by edge, into the four corners after them (extrude). */
void Corners_ExtrudeAdd(Vec3 *corners, const Vec3 *edge)
{
    Vec3 offset = *edge;
    Vec3 *source = corners;
    Vec3 *moved = corners + 4;
    s32 i;

    for (i = 0; i < 4; i++) {
        moved[i].x = source[i].x + offset.x;
        moved[i].y = source[i].y + offset.y;
        moved[i].z = source[i].z + offset.z;
    }
}
