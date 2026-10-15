#include "game.h"

/* Projects each point to the screen. A point in front of the near plane gets its screen position and its inverse
 * depth in w; any other point gets w = SCREEN_POINT_BEHIND. Returns 1 when every point is in front, 0 otherwise. */
s32 Vec3_ProjectToScreen(ScreenPoint *out, const Vec3 *in, s32 count)
{
    /* The two f32 arguments of the original arrive in fr4 and fr5. Each dot product below has the previous screen
     * x (or y) as a fourth term, multiplied by 0, so the first point uses these entry values. */
    f32 prevX = sh4_fr(4);
    f32 prevY = sh4_fr(5);
    f32 nearZ = g_nearZ;
    f32 negScaleX = -g_screenScaleX;
    f32 negScaleY = -g_screenScaleY;
    f32 centerX = g_screenCenterX;
    f32 centerY = g_screenCenterY;
    const Vec3 *point = in;
    ScreenPoint *dst = out;
    s32 allInFront = 1;
    u32 remaining = (u32)count;

    for (; remaining != 0; remaining--) {
        f32 depth = point->z;
        f32 invDepth = 1.0f / depth;
        f32 pointRow[4] = { point->x, point->y, depth, 0.0f };
        f32 yRow[4] = { 0.0f, negScaleY, centerY, prevY };
        f32 xRow[4] = { negScaleX, 0.0f, centerX, prevX };
        f32 screenY = sh4_fipr(pointRow, yRow);
        f32 screenX = sh4_fipr(pointRow, xRow);

        dst->depth = depth;
        if (depth > nearZ) {
            screenY = screenY * invDepth;
            screenX = screenX * invDepth;
            dst->w.inv_depth = invDepth;
        } else {
            dst->w.bits = SCREEN_POINT_BEHIND;
            allInFront = 0;
        }
        dst->x = screenX;
        dst->y = screenY;
        prevX = screenX;
        prevY = screenY;

        point++;
        dst++;
    }
    return allInFront;
}
