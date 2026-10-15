#include "game.h"

/* Stops CD audio, then selects scene (group, number). A -1 group or number means no scene. */
void Scene_Select(s32 group, s32 number)
{
    Cdda_Stop();
    if (group == -1 || number == -1) {
        g_gameFlags = (g_gameFlags | GAME_FLAG_SCENE_NONE) & ~0x10u;
        return;
    }
    if (Scene_SetCurrent(group, number) != 0) {
        g_gameFlags = (g_gameFlags | GAME_FLAG_SCENE_SET) & ~0x10u;
    }
}
