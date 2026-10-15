#include "game.h"

/* Selects the next item for the unit that the viewport at index follows. */
void Player_SelectNextItem(s32 index)
{
    Viewport *viewport = &g_viewports[index];

    Unit_SelectNextItem(viewport->followed);
}
