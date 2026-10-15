#include "game.h"

// Makes group/number the current scene: stores the scene globals, looks up the scene's file entry and
// builds g_scenePath from the directory prefix and the file name. Returns 0 when the scene has no entry.
s32 Scene_SetCurrent(s32 group, s32 number)
{
    s32 tableIndex;
    const void *entry;
    char *fileName;
    s32 i;

    g_sceneNumber = number;
    g_sceneGroup = group;
    g_sceneMarked = (group == 8 && number == 1) || number == 7;
    g_sceneIndex = group * 8 + number - 1;

    tableIndex = (group - 1) * 8 + number;
    if (tableIndex < 1 || tableIndex >= SCENE_TABLE_SIZE) {
        return 0;
    }

    entry = g_sceneTable[tableIndex];
    if (entry == 0) {
        return 0;
    }

    g_sceneIsGroup9 = (tableIndex >= 65 && tableIndex <= 72);

    for (i = 0; i < 8; i++) {
        g_scenePath[i] = g_sceneDirPrefix[i];
    }
    fileName = Path_GetFileName((const char *)entry);
    strcat(g_scenePath, fileName);

    return 1;
}
