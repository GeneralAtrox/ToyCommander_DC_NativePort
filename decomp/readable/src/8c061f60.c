#include "game.h"

/* Projects a camera-space point to the screen. Returns 1 and stores 1 / depth when the point is in front of the
 * near plane. Otherwise returns 0 and flags the point with SCREEN_POINT_BEHIND, leaving x and y unscaled. */
s32 Camera_ProjectPoint(ScreenPoint *out, const Vec3 *v)
{
    f32 depth = v->z;
    f32 offsetX;
    f32 offsetY;
    f32 invDepth = 1.0f;
    s32 inFront = depth > g_nearZ;

    offsetX = g_screenCenterX * depth - v->x * g_screenScaleX;
    offsetY = g_screenCenterY * depth - v->y * g_screenScaleY;

    if (inFront) {
        invDepth = 1.0f / depth;
        offsetX = offsetX * invDepth;
        offsetY = offsetY * invDepth;
    }

    out->depth = depth;
    out->x = offsetX;
    out->y = offsetY;
    if (inFront) {
        out->w.inv_depth = invDepth;
    } else {
        out->w.bits = SCREEN_POINT_BEHIND;
    }
    return inFront;
}
