#include "game.h"

/* Installs the movie frame hooks in the object the SDK passes to its movie event callback. */
s32 Movie_InstallHooks(MovieHooks *hooks)
{
    hooks->hook_28 = Movie_NopHook;
    hooks->draw_frame = Movie_DrawFrame;
    hooks->free_frames = Movie_FreeFrames;
    hooks->alloc_frames = Movie_AllocFrames;
    return 0;
}
