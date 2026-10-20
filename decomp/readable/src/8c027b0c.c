#include "game.h"

/* Sets the shared world's camera to the default perspective, sized to the screen. */
void World_SetupDefaultProjection(void)
{
    GameWorld *world = &g_sharedWorld;
    s32 screen_height;
    s32 screen_width;

    world->near_z = PROJ_DEFAULT_NEAR;
    world->far_z = PROJ_DEFAULT_FAR;
    screen_height = sh4_ftrc(g_screenHeight);
    screen_width = sh4_ftrc(g_screenWidth);
    Projection_SetPerspective(g_pixelAspect, world->near_z, world->far_z, &world->proj, 0, 0, screen_width, screen_height, PROJ_DEFAULT_FOV);
}
