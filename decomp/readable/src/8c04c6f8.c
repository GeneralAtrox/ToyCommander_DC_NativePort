#include "game.h"

/* Plays a movie file with the clock paused. Returns the abort flag the movie hooks set. */
s32 Movie_Play(const char *path)
{
    LibMoviePlayer player;

    Clock_Pause();
    g_movieAborted = 0;
    Lib_MovieInit(&player, (SdkProc)Movie_InstallHooks, (SdkProc)Lib_MovieInstallUserHooks);
    Shc_StrCpyUnaligned(player.path, path, 0u);
    player.buffer_bytes = 0x100000u;
    player.value_214 = 6u;
    Lib_MoviePlay(&player);
    Clock_Resume();
    return (s32)g_movieAborted;
}
