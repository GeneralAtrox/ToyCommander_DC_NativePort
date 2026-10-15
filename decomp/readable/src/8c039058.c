#include "game.h"

/* Writes the second face of a box: corners 4..7 are corners 0..3 moved by -edge. */
void Corners_ExtrudeSub(Vec3 *corners, const Vec3 *edge)
{
    Vec3 step = *edge;
    s32 i;

    for (i = 0; i < 4; i++) {
        corners[4 + i].x = corners[i].x - step.x;
        corners[4 + i].y = corners[i].y - step.y;
        corners[4 + i].z = corners[i].z - step.z;
    }
}
