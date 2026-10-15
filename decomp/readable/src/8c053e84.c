#include "game.h"

/* Sets the outer cone angle from its tangent. The cone values are squared tangents, and the cone range
 * is the outer value minus the inner one. */
void Light_SetConeOuter(Light *light, f32 tan_half_angle)
{
    light->cone_outer_sq = tan_half_angle * tan_half_angle;
    light->cone_range = light->cone_outer_sq - light->cone_inner_sq;
}
