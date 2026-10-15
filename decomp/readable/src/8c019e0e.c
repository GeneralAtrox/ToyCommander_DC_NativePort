#include "game.h"

/* Leaves the pause state: clears GAME_FLAG_CHEAT_10 and the pressed bit 0x2 of the active viewport's input map. */
void Game_Unpause(void)
{
    Viewport *viewport;
    InputMap *input_map;

    if ((g_gameFlags & GAME_FLAG_CHEAT_10) == 0u) {
        return;
    }
    g_gameFlags &= ~GAME_FLAG_CHEAT_10;

    viewport = g_activeViewport;
    if (viewport != NULL) {
        input_map = VIEWPORT_INPUT_MAP(viewport);
        input_map->pressed &= ~0x2u;
    }
}
