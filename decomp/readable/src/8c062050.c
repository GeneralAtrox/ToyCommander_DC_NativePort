#include "game.h"

/* Transforms one source point by the current view matrix into cam. The matrix takes (z, y, x, w), so the point
 * goes in reversed. cam[3] (w) is not reloaded: it keeps the w the previous transform left there. */
static void TransformPoint(f32 cam[4], const Vec3 *point)
{
    cam[0] = point->z;
    cam[1] = point->y;
    cam[2] = point->x;
    sh4_ftrv(cam);
}

/* Transforms count points by the view matrix. Each point is written to *view (camera space) and to *screen
 * (depth, screen x and y, and w = 1/depth, or SCREEN_POINT_BEHIND when the point is not in front of the near
 * plane). The three pointers are advanced past the items. Returns 1 when every point is in front, else 0. */
s32 Xmtrx_ProjectPointsKeepView(ScreenPoint **screen, Vec3 **view, const Vec3 **src, s32 count)
{
    ScreenPoint *out_screen;
    Vec3 *out_view;
    const Vec3 *in;
    f32 cam[4];
    f32 x_row[4];
    f32 y_row[4];
    f32 near_z;
    f32 dot_x;
    f32 dot_y;
    f32 inv_depth;
    s32 in_front;
    s32 all_front;
    s32 i;

    if (count == 0) {
        return 1;
    }

    out_screen = *screen;
    out_view = *view;
    in = *src;
    near_z = g_nearZ;

    /* screen x = centre_x - scale_x * x / depth, screen y = centre_y - scale_y * y / depth; the dot products
       below are the numerators, and the divide by depth is the inv_depth multiply. */
    x_row[0] = g_screenCenterX;
    x_row[1] = 0.0f;
    x_row[2] = -g_screenScaleX;
    x_row[3] = 0.0f;
    y_row[0] = g_screenCenterY;
    y_row[1] = -g_screenScaleY;
    y_row[2] = 0.0f;
    y_row[3] = 0.0f;

    cam[3] = 1.0f;
    TransformPoint(cam, in);
    all_front = 1;
    for (i = 0; i < count; i++) {
        in_front = (cam[0] > near_z);
        dot_x = sh4_fipr(cam, x_row);
        dot_y = sh4_fipr(cam, y_row);

        out_view[i].x = cam[2];
        out_view[i].y = cam[1];
        out_view[i].z = cam[0];

        out_screen[i].depth = cam[0];
        if (in_front) {
            inv_depth = 1.0f / cam[0];
            out_screen[i].x = dot_x * inv_depth;
            out_screen[i].y = dot_y * inv_depth;
            out_screen[i].w.inv_depth = inv_depth;
        } else {
            out_screen[i].x = dot_x;
            out_screen[i].y = dot_y;
            out_screen[i].w.bits = SCREEN_POINT_BEHIND;
            all_front = 0;
        }

        if (i + 1 < count) {
            TransformPoint(cam, in + i + 1);
        }
    }

    *src = in + count;
    *view = out_view + count;
    *screen = out_screen + count;
    return all_front;
}
