#include "game.h"

/* Sets the screen position of the two animated menu figures and flags the position as set. */
void Menu_SetActorPos(s32 x, s32 y)
{
    g_menuFlags |= MENU_FLAG_ACTOR_POS;
    g_menuActors.x = x;
    g_menuActors.y = y;
}
