#include "game.h"

/* Stops rumble, sound and backup services, then frees the world. */
u32 Game_Shutdown(void)
{
    Rumble_StopAll();
    Sound_Shutdown();
    Backup_Shutdown();
    World_FreeAll();
    return 1;
}
