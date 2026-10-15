#include "game.h"

/* Adds the offset to each of the 8 hull corners, writing the results to out.
 * Each corner and the offset are read in full before the corner's result is stored, so out may overlap the inputs. */
void Hull_OffsetCorners(Vec3 *out, const Vec3 *corners, const Vec3 *offset)
{
    s32 index;

    for (index = 0; index < 8; index++) {
        Vec3 corner = corners[index];
        Vec3 shift = *offset;

        out[index].x = corner.x + shift.x;
        out[index].y = corner.y + shift.y;
        out[index].z = corner.z + shift.z;
    }
}
