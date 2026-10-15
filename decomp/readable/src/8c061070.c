#include "game.h"

/* Fills p with a perspective projection for the screen rectangle (x, y, width, height). The vertical scale is
   2 * tan(fov / 2); the horizontal scale is that times aspect * width / height. fov is a 16-bit angle. */
void Projection_SetPerspective(f32 aspect, f32 near_z, f32 far_z, Projection *p, s32 x, s32 y, s32 width, s32 height, s32 fov)
{
    f32 tangent;
    f32 scale_y;
    f32 scale_x;

    p->x = x;
    p->y = y;
    p->width = width;
    p->height = height;

    tangent = Math_Tan((u32)(fov >> 1));
    scale_y = tangent * 2.0f;
    scale_x = ((scale_y * aspect) * (f32)width) / (f32)height;

    p->scale_y = scale_y;
    p->scale_x = scale_x;
    p->near_z = near_z;
    p->far_z = far_z;
}
