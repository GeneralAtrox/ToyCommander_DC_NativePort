#include "game.h"

/* Stores the squared far distance and lets the light recompute its range. */
void Light_SetFar(Light *light, f32 dist)
{
    light->far_sq = dist * dist;
    Light_UpdateRange(light);
}
