#include "game.h"

/* Front-end frame update: unless the cheat-menu pause state is set, hand over to the menu's update. */
void FrontEnd_Update(Entity *e)
{
    u32 flags;

    (void)e;
    flags = g_gameFlags;
    if ((flags & GAME_FLAG_CHEAT_08) != 0 && (flags & GAME_FLAG_CHEAT_10) == 0) {
        return;
    }
    Menu_HandleInput();
}
