#include "game.h"

/* Resets a light, copies its transform and colour, and sets its cone and range. */
void Light_Init(Light *light, const Transform *xf, u32 flags, const ColorRgbF *color, f32 near_dist, f32 far_dist, f32 tan_inner, f32 tan_outer)
{
    Mem_Zero(light, 0x100);
    light->xform = *xf;
    light->flags = flags;
    light->color = *color;
    Light_SetCone(light, tan_inner, tan_outer);
    Light_SetRange(light, near_dist, far_dist);
}
