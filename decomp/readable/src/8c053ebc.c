#include "game.h"

/* Recomputes inv_depth_range = 1 / (far_sq - near_sq). A range under 0.001 collapses the light onto
 * its far distance and clears the inverse instead of dividing by a tiny number. */
void Light_UpdateRange(Light *light)
{
    f32 depth_range;

    depth_range = light->far_sq - light->near_sq;
    light->inv_depth_range = depth_range;
    if (0.0009999999f > depth_range) {
        light->near_sq = light->far_sq;
        light->inv_depth_range = 0.0f;
    } else {
        light->inv_depth_range = 1.0f / depth_range;
    }
}
