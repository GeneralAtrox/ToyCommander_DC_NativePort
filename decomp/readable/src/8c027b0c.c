#include "game.h"

/* Stores the default near and far planes in the shared world, then sets up its projection to fill the screen
 * with the pixel aspect ratio and the default field of view. */
void World_SetupDefaultProjection(void)
{
    GameWorld *world = &g_sharedWorld;
    Projection *projection = (Projection *)((u8 *)world + 0x14);
    s32 height;
    s32 width;

    /* 0x70 and 0x6c are not declared in GameWorld yet. */
    *(f32 *)((u8 *)world + 0x70) = PROJ_DEFAULT_NEAR;
    *(f32 *)((u8 *)world + 0x6c) = PROJ_DEFAULT_FAR;

    height = sh4_ftrc(g_screenHeight);
    width = sh4_ftrc(g_screenWidth);

    Projection_SetPerspective(g_pixelAspect, PROJ_DEFAULT_NEAR, PROJ_DEFAULT_FAR, projection, 0, 0, width, height,
                              PROJ_DEFAULT_FOV);
}
