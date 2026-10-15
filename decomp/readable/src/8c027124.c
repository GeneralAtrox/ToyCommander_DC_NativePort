#include "game.h"

/* Copies the last mission's scene path (from the config) into g_scenePath, if the config has one. */
void Scene_LoadLastMission(void)
{
    const char *lastMission;
    u32 length;

    lastMission = Config_GetString(g_strLastMissionKey);
    length = strlen(lastMission);
    if (length != 0u) {
        Shc_StrCpyUnaligned(g_scenePath, lastMission, length);
    }
}
