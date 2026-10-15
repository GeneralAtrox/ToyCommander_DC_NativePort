#include "game.h"

/* Flags the actor-info screen, then runs the save update unless the VMU player drive is missing. */
s32 Save_RunActorInfo(void)
{
    g_menuFlags |= MENU_FLAG_ACTOR_INFO;
    if (g_vmuPlayerDrive < 0) {
        return 1;
    }
    return Save_Update();
}
