#include "game.h"

/* Sets up the main projection of the current world for the screen size and makes it current. */
void World_InitDefaultProjection(void)
{
    GameWorld *world;
    Projection *proj;
    s32 screen_height;
    s32 screen_width;

    world = g_world;
    *(f32 *)((u8 *)world + 0x70) = PROJ_DEFAULT_NEAR;
    *(f32 *)((u8 *)world + 0x6c) = PROJ_DEFAULT_FAR;

    screen_height = (s32)sh4_ftrc(g_screenHeight);
    screen_width = (s32)sh4_ftrc(g_screenWidth);
    proj = (Projection *)((u8 *)world + 0x14);
    Projection_SetPerspective(g_pixelAspect, PROJ_DEFAULT_NEAR, PROJ_DEFAULT_FAR, proj,
                              0, 0, screen_width, screen_height, PROJ_DEFAULT_FOV);

    world = g_world;
    proj = (Projection *)((u8 *)world + 0x14);
    Projection_Apply(proj);

    Mat3_SetRotY((Mat3 *)((u8 *)&g_world + 4), ANGLE_QUARTER_TURN);

    *(f32 *)((u8 *)&g_world + 0x30) = 0.0f;
    *(f32 *)((u8 *)&g_world + 0x2c) = 1000.0f;
    *(f32 *)((u8 *)&g_world + 0x28) = 0.0f;
}
