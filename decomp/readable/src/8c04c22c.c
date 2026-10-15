#include "game.h"

/* Frame hook slot 0x28 in the movie object: does nothing and reports success. */
s32 Movie_NopHook(MovieHooks *hooks)
{
    (void)hooks;
    return 0;
}
