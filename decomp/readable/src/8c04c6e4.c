#include "game.h"

/* Installs the movie frame hooks in the object the SDK passes to its movie event callback. */
s32 Movie_InstallHooks(MovieHooks *hooks)
{
    hooks->frame_begin = Movie_NopHook;
    hooks->draw_frame = Movie_DrawFrame;
    hooks->close = Movie_FreeFrames;
    hooks->start = Movie_AllocFrames;
    return 0;
}
