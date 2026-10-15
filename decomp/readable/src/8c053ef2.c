#include "game.h"

/* Sets the near range of a light. The range is stored as a squared distance, then the light's range is recomputed. */
void Light_SetNear(Light *light, f32 dist)
{
    light->near_sq = dist * dist;
    Light_UpdateRange(light);
}
