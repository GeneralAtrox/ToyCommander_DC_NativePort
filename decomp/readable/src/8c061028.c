#include "game.h"

/* Fills a projection's screen rectangle and its frustum values. */
void Projection_SetRaw(f32 scale_x, f32 scale_y, f32 near_z, f32 far_z, Projection *p, s32 x, s32 y, s32 width, s32 height)
{
    p->x = x;
    p->y = y;
    p->width = width;
    p->height = height;
    p->scale_x = scale_x;
    p->scale_y = scale_y;
    p->near_z = near_z;
    p->far_z = far_z;
}
