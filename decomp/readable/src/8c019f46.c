#include "game.h"

/* Signed angle of `to` minus the angle of `from`, both measured in the Y/Z plane. */
f32 Vec3_AngleDeltaYZ(const Vec3 *from, const Vec3 *to)
{
    f32 toAngle = Math_Atan2(to->y, to->z);
    f32 fromAngle = Math_Atan2(from->y, from->z);

    return toAngle - fromAngle;
}
