#include "game.h"

/* Sets the default perspective projection for the current world and the screen size, applies it, then points the
 * default view transform a quarter turn about Y, at (0, 1000, 0). */
void World_InitDefaultProjection(void)
{
    GameWorld *world;
    s32 width;
    s32 height;

    world = g_world;
    world->near_z = PROJ_DEFAULT_NEAR;
    world->far_z = PROJ_DEFAULT_FAR;

    width = (s32)sh4_ftrc(g_screenWidth);
    height = (s32)sh4_ftrc(g_screenHeight);
    Projection_SetPerspective(g_pixelAspect, PROJ_DEFAULT_NEAR, PROJ_DEFAULT_FAR, &world->proj,
                              0, 0, width, height, PROJ_DEFAULT_FOV);
    Projection_Apply(&g_world->proj);

    Mat3_SetRotY(&g_defaultViewXform.rot, ANGLE_QUARTER_TURN);
    g_defaultViewXform.pos.x = 0.0f;
    g_defaultViewXform.pos.y = 1000.0f;
    g_defaultViewXform.pos.z = 0.0f;
}
