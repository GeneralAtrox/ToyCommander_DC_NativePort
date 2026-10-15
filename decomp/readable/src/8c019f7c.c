#include "game.h"

/* Correctly rounded single-precision square root. There is no sqrt callee to use, so this starts from
 * sh4_fsrra and refines the root with an exact residual (Dekker product). */
static f32 Sqrt_Rn(f32 x)
{
    f32 y;
    f32 c;
    f32 yh;
    f32 yl;
    f32 p;
    f32 e;
    f32 r;
    s32 i;

    if (!(x > 0.0f)) {
        if (x < 0.0f) {
            /* Invalid operation: positive quiet NaN (0x7fc00000), built at run time. */
            c = x * 0.0f;
            return -(c / c);
        }
        return x;
    }
    y = x * sh4_fsrra(x);
    for (i = 0; i < 3; i++) {
        c = 4097.0f * y;
        yh = c - (c - y);
        yl = y - yh;
        p = y * y;
        e = (((yh * yh) - p) + ((2.0f * yh) * yl)) + (yl * yl);
        r = (x - p) - e;
        y = y + r / (2.0f * y);
    }
    return y;
}

/* Pitch angle that aims the muzzle at the target, measured in the vertical (YZ) plane. */
f32 Aim_PitchAngle(const Vec3 *muzzle, const Vec3 *target)
{
    Vec3 muzzleYZ = {0.0f, muzzle->y, muzzle->z};
    Vec3 targetYZ = {0.0f, target->y, target->z};
    Vec3 unitZ = {0.0f, 0.0f, 1.0f};
    Vec3 negMuzzle;
    f32 deltaAngle;
    f32 backAngle;
    f32 muzzleDist;
    f32 sideOffset;
    f32 targetDist;
    f32 pitch;
    f32 t;

    deltaAngle = Vec3_AngleDeltaYZ(muzzle, target);

    negMuzzle.x = -muzzle->x;
    negMuzzle.y = -muzzle->y;
    negMuzzle.z = -muzzle->z;
    backAngle = Vec3_AngleDeltaYZ(&unitZ, &negMuzzle);

    muzzleDist = Sqrt_Rn(Vec3_LengthSq(&muzzleYZ));
    sideOffset = muzzleDist * sinf(backAngle);

    targetDist = Sqrt_Rn(Vec3_LengthSq(&targetYZ));
    if (targetDist < 0.0001f) {
        targetDist = 0.0001f;
    }

    if (sideOffset > targetDist) {
        pitch = 1.5707961f - backAngle;
    } else {
        t = -backAngle + Math_Acos(sideOffset / targetDist);
        pitch = t + 1.5707961f;
    }

    return pitch - deltaAngle;
}
