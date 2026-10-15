#include "game.h"

/* Sets a spot light's cone from the tangents of its inner and outer half angles. The cone fields hold squared
 * tangents, and cone_range is the difference between them. */
void Light_SetCone(Light *light, f32 tan_inner, f32 tan_outer)
{
    light->cone_inner_sq = tan_inner * tan_inner;
    light->cone_outer_sq = tan_outer * tan_outer;
    light->cone_range = light->cone_outer_sq - light->cone_inner_sq;
}
