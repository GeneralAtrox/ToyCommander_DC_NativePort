#include "game.h"

/* Stores the path of the scene being played as the "LastMission" config string. */
void Scene_SaveLastMission(void)
{
    (void)Config_SetString(g_strLastMissionKey, g_scenePath);
}
