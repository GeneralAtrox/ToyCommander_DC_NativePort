#include "game.h"

/* Frees the movie system state (its buffer first, then the state block itself) and clears the pointer. */
void Sdk_MovieSystemShutdown(void)
{
    /* The movie state pointer lives just past g_libGripIconPvr. */
    void **movieSlot = (void **)(g_libGripIconPvr + 0x288);
    void **movie = (void **)*movieSlot;

    if (movie != NULL) {
        if (movie[0] != NULL) {
            Mem_Free(movie[0]);
        }
        Mem_Free(*movieSlot);
    }
    *movieSlot = NULL;
}
