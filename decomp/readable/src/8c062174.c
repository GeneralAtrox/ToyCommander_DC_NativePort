#include "game.h"

/* Loads one point into the transform input. The fourth word is not touched: it carries over from the previous
 * transform, as the original code leaves it. */
static void load_point(f32 v[4], const Vec3 *point)
{
    v[0] = point->z;
    v[1] = point->y;
    v[2] = point->x;
}

/* Transforms count points by XMTRX and writes a ScreenPoint for each: depth is the camera-space z, x and y the
 * screen position, and w the inverse depth. A point at or behind the near plane keeps x and y unscaled and gets
 * SCREEN_POINT_BEHIND in w. Advances *screen and *src past the points. */
u32 Xmtrx_ProjectPoints(ScreenPoint **screen, const Vec3 **src, s32 count)
{
    ScreenPoint *out;
    const Vec3 *in;
    f32 near_z;
    f32 x_row[4];
    f32 y_row[4];
    f32 v[4];
    f32 inv_depth;
    f32 screen_x;
    f32 screen_y;
    s32 i;

    if (count == 0) {
        return 1;
    }

    out = *screen;
    in = *src;
    near_z = g_nearZ;
    x_row[0] = g_screenCenterX;
    x_row[1] = 0.0f;
    x_row[2] = -g_screenScaleX;
    x_row[3] = 0.0f;
    y_row[0] = g_screenCenterY;
    y_row[1] = -g_screenScaleY;
    y_row[2] = 0.0f;
    y_row[3] = 0.0f;

    v[3] = 1.0f;
    load_point(v, in);
    sh4_ftrv(v);

    for (i = 0; i < count; i++) {
        screen_y = sh4_fipr(v, y_row);
        screen_x = sh4_fipr(v, x_row);
        out->depth = v[0];
        out->w.bits = SCREEN_POINT_BEHIND;
        if (v[0] > near_z) {
            inv_depth = 1.0f / v[0];
            out->w.inv_depth = inv_depth;
            screen_x = screen_x * inv_depth;
            screen_y = screen_y * inv_depth;
        }
        out->x = screen_x;
        out->y = screen_y;
        out++;

        in++;
        load_point(v, in);
        sh4_ftrv(v);
    }

    *screen = out;
    *src = in;
    return (u32)(uintptr_t)screen;
}
