#include "game.h"

/* Sets up an orthographic projection: the screen rectangle, and the scales that map the view size onto it. */
void Projection_SetOrtho(f32 view_width, f32 view_height, f32 near_z, f32 far_z, Projection *p, s32 x, s32 y, s32 width, s32 height)
{
    p->x = x;
    p->y = y;
    p->width = width;
    p->height = height;
    p->scale_x = (f32)width / view_width;
    p->scale_y = (f32)height / view_height;
    p->near_z = near_z;
    p->far_z = far_z;
}
