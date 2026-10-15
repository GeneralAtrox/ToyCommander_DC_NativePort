#include "game.h"

/* Copies the 6-character movie path prefix. */
static void copy_movie_prefix(char *dst, const char *src)
{
    s32 i;

    for (i = 0; i < 6; i++) {
        dst[i] = src[i];
    }
}

/* Plays cutscene movie 0 (bumper), 1 (intro) or 2 (final) and returns Movie_Play's result. Nothing plays
 * while g_launcherMode is set; otherwise the level memory is released, the heap is rebuilt around the
 * free buffers and the clock is restored afterwards. */
s32 Movie_PlayCutscene(s32 movie)
{
    char path[32] = {0};
    WorldMemory *levelMem;
    u32 start;
    s32 ret = 0;

    if (g_launcherMode != 0) {
        return 0;
    }

    Clock_Save();
    Snapshot_Free();
    Scene_UnloadLevel();

    start = ((u32)(uintptr_t)g_resBufCur + 3u) & 0xfffffffcu;
    Heap_AddRegion((HeapBlock *)(uintptr_t)start, (u32)(uintptr_t)g_resBufEnd - start);

    levelMem = WORLD_MEMORY(&g_levelWorld);
    start = ((u32)(uintptr_t)levelMem->grid + 3u) & 0xfffffffcu;
    Heap_AddRegion((HeapBlock *)(uintptr_t)start, levelMem->grid_size);

    start = ((u32)(uintptr_t)levelMem->buffer_d8 + 3u) & 0xfffffffcu;
    Heap_AddRegion((HeapBlock *)(uintptr_t)start, levelMem->buffer_d8_size);

    if (g_displayAltMode == 0) {
        copy_movie_prefix(path, g_strMovie50HzPrefix);
    } else {
        copy_movie_prefix(path, g_strMovie60HzPrefix);
    }
    Pvr_WaitRenderDone();

    if (movie == 0) {
        Ghq_FreeSysTextures();
        strcat(path, g_strMovieBumper);
        ret = Movie_Play(path);
        if (ret != 0) {
            Ghq_InitSysTextures();
        }
    } else if (movie == 1) {
        strcat(path, g_strMovieIntro);
        ret = Movie_Play(path);
        if (ret != 0) {
            Ghq_InitSysTextures();
        }
    } else if (movie == 2) {
        Ghq_FreeSysTextures();
        strcat(path, g_strMovieFinal);
        ret = Movie_Play(path);
        Ghq_InitSysTextures();
    }

    Heap_Init();
    Clock_Restore();
    return ret;
}
