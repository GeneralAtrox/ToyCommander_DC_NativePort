#include "game.h"

/* Sets up the entity camera's perspective projection for a screen rectangle, using the shared world's
 * clip planes and the pixel aspect, then makes it the current projection. */
void Menu_SetPerspective(s32 x, s32 y, s32 width, s32 height, s32 fov)
{
    Projection *proj = &g_entityCamProj;
    GameWorld *world = &g_sharedWorld;

    Projection_SetPerspective(g_pixelAspect, world->near_z, world->far_z, proj, x, y, width, height, fov);
    Projection_Apply(proj);
}
