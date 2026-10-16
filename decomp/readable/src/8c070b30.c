#include "game.h"

/* Clips the segment from *param_1 to *param_2 at the near plane and writes one 32-byte record at the output
 * cursor (r14). fn_8c074e08 gets the cursor and the clip fraction t; the record is then terminated and the
 * cursor advances by 32 bytes. */
void fn_8c070b30(u32 param_1, u32 param_2, u32 param_3, u32 param_r5)
{
    u32 cursor = sh4_r(14);
    u32 saved_r13 = sh4_r(13);
    f32 *from = (f32 *)(uintptr_t)param_1;
    f32 *to = (f32 *)(uintptr_t)param_2;
    f32 *record = (f32 *)(uintptr_t)cursor;
    f32 dx;
    f32 abs_dx;
    f32 near_z;
    f32 inv_near_z;
    f32 t;
    f32 y_delta;
    f32 z_delta;
    f32 y;
    f32 z;
    u32 frame_r13;
    u32 frame_param_3;
    f32 frame_t;

    frame_r13 = saved_r13;
    frame_param_3 = param_3;

    dx = from[0] - to[0];
    near_z = g_nearZ;
    inv_near_z = g_invNearZ;

    abs_dx = dx;
    if (abs_dx < 0.0f) {
        abs_dx = -abs_dx;
    }
    if (abs_dx > 1e-6f) {
        t = (from[0] - near_z) / dx;
    } else {
        t = 1.0f;
    }

    record[0] = near_z;
    record[3] = inv_near_z;

    y_delta = to[1] * to[0] - from[1];
    z_delta = to[2] * to[0] - from[2];

    y = from[1] + t * y_delta;
    record[1] = y * inv_near_z;

    z = from[2] + t * z_delta;
    record[2] = z * inv_near_z;

    frame_t = t;
    fn_8c074e08((s32)cursor, param_r5, param_3, t);

    /* PVR vertex command word; overwrites the near_z written above */
    *(u32 *)record = 0xe0000000u;
    record[4] = g_vtxAlpha;

    sh4_set_r(14, cursor + 32u);
}
