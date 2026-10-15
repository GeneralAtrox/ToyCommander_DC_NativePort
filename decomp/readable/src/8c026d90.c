#include "game.h"

/* Starts a level: sets up the world's grid, scratch heap and entities, then restores the clock and fades in.
 * Returns the buffer World_InitGridObjects returned. */
u8 *Level_Begin(void)
{
    GameWorld *world;
    u32 *world_words;
    u32 first_word;
    u32 second_word;
    u8 *spawn_buffer;
    u8 *grid_buffer;
    u32 saved_game_time;
    s32 mode;

    Clock_Pause();

    saved_game_time = g_gameTime;
    g_frameTicks = 8;
    g_timeStep = 8.0f;
    g_worldSoundsMuted = 5;
    g_parTimeBeaten = 0;

    /* The first three words of the world are kept in g_sharedWorldHead. */
    world = g_world;
    world_words = (u32 *)world;
    first_word = world_words[0];
    second_word = world_words[1];
    g_sharedWorldHead[0] = first_word;
    g_sharedWorldHead[1] = second_word;
    g_sharedWorldHead[2] = world_words[2];

    Viewports_Reset();

    mode = g_gameMode;
    if (mode > 0) {
        srand(13);
        Demo_Rewind();
        if (g_gameMode == 2) {
            Demo_PlayFrame();
        }
        saved_game_time = g_gameTime;
    } else {
        Random_SeedFromRtc();
    }

    spawn_buffer = World_SpawnEntities(0.0f, 0.0f, 0.0f);
    grid_buffer = World_InitGridObjects(spawn_buffer);
    Physics_ResetListA();

    world = g_world;
    world->mem.heap_mark = world->mem.heap;
    world->mem.heap_cur = world->mem.heap;

    world = g_world;
    g_scratchCur = world->mem.heap;
    g_scratchBase = world->mem.heap;

    Grid_Init();
    World_UpdateGridList();
    World_AllocMeshScratch();
    World_UpdateGridObjects();
    Grid_LinkOccluders();
    Viewports_Layout();
    World_UpdateListBViews();
    Viewports_UpdateAll();
    Scripts_StartAll();

    Clock_Resume();
    Clock_Save();
    if (g_useFirstViewport == 0) {
        Menu_FadeOutLoadingScreen();
    }
    Clock_Restore();

    g_gameTime = saved_game_time;
    g_frameTicks = 8;
    g_timeStep = 8.0f;

    if (g_gameMode != 0) {
        Screen_FadeIn(0xff000000u, 2000);
    } else if (g_useFirstViewport == 0 && g_sceneIsGroup9 == 0) {
        Screen_FadeIn(0xff000000u, 1000);
    }

    return grid_buffer;
}
