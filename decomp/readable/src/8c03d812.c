#include "game.h"

/* Updates the input map of each viewport, in viewport order. */
void Input_UpdatePlayerMaps(void)
{
    s32 index;

    for (index = 0; index < VIEWPORT_COUNT; index++) {
        (void)InputMap_Update(VIEWPORT_INPUT_MAP(&g_viewports[index]));
    }
}
