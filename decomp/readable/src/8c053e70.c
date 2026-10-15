#include "game.h"

/* Sets the inner cone angle from its half-angle tangent. Stores the squared
 * value and updates the cone range (outer squared minus inner squared). */
void Light_SetConeInner(Light *light, f32 tan_half_angle)
{
    f32 inner_sq;

    inner_sq = tan_half_angle * tan_half_angle;
    light->cone_inner_sq = inner_sq;
    light->cone_range = light->cone_outer_sq - inner_sq;
}
