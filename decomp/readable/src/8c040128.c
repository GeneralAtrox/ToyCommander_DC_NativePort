#include "game.h"

/* Loads the entity a viewport watches onto the unit the viewport follows. */
void Player_LoadItem(s32 index)
{
    Viewport *vp = &g_viewports[index];

    Unit_LoadItem(vp->followed, vp->watched);
}
