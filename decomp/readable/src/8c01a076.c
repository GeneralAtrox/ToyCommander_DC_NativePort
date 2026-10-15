#include "game.h"

/* Yaw angle that aims from the muzzle at the target: the horizontal angle between the two, corrected by the
 * muzzle's offset from the target's horizontal distance. */
f32 Aim_YawAngle(const Vec3 *muzzle, const Vec3 *target)
{
    Vec3 muzzleFlat;
    Vec3 targetFlat;
    Vec3 zAxis;
    Vec3 negMuzzle;
    f32 yawDelta;
    f32 muzzleAngle;
    f32 muzzleDist;
    f32 muzzleSide;
    f32 targetDist;
    f32 minDist;
    f32 safeDist;
    f32 angleOut;

    muzzleFlat.x = muzzle->x;
    muzzleFlat.y = 0.0f;
    muzzleFlat.z = muzzle->z;
    targetFlat.x = target->x;
    targetFlat.y = 0.0f;
    targetFlat.z = target->z;

    yawDelta = Vec3_AngleDeltaXZ(muzzle, target);

    zAxis.x = 0.0f;
    zAxis.y = 0.0f;
    zAxis.z = 1.0f;
    negMuzzle.x = -muzzle->x;
    negMuzzle.y = -muzzle->y;
    negMuzzle.z = -muzzle->z;
    muzzleAngle = Vec3_AngleDeltaXZ(&zAxis, &negMuzzle);

    muzzleDist = sh4_fsqrt_rm(Vec3_LengthSq(&muzzleFlat));
    muzzleSide = muzzleDist * sinf(muzzleAngle);

    targetDist = sh4_fsqrt_rm(Vec3_LengthSq(&targetFlat));
    minDist = 0.0001f;
    safeDist = targetDist;
    if (minDist > targetDist) {
        safeDist = minDist;
    }

    if (muzzleSide > safeDist) {
        angleOut = 1.5707961f - muzzleAngle;
    } else {
        f32 ratio = muzzleSide / safeDist;
        f32 arc = Math_Acos(ratio);
        f32 negAngle = -muzzleAngle;
        f32 sum = negAngle + arc;
        angleOut = sum + 1.5707961f;
    }

    return yawDelta - angleOut;
}
