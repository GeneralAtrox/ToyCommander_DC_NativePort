#include "game.h"

/* Yaw difference in the XZ plane: heading of `to` minus heading of `from`.
 * Math_Atan2 takes (y, x), so the x component goes in the y slot and z in the x slot. */
f32 Vec3_AngleDeltaXZ(const Vec3 *from, const Vec3 *to)
{
    f32 to_angle;
    f32 from_angle;

    to_angle = Math_Atan2(to->x, to->z);
    from_angle = Math_Atan2(from->x, from->z);
    return to_angle - from_angle;
}
