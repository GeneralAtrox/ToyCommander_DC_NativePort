#include "game.h"

/* Stores the squared near and far distances of a light, then updates its derived range. */
void Light_SetRange(Light *light, f32 near_dist, f32 far_dist)
{
    light->near_sq = near_dist * near_dist;
    light->far_sq = far_dist * far_dist;
    Light_UpdateRange(light);
}
