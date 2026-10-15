#include "game.h"

/* Binds the bodies of the current level record to the entities id0..id3 in order; the first failed bind stops it. */
void Record_BindBodies(s32 id0, s32 id1, s32 id2, s32 id3)
{
    if (MenuObj_Bind(id0, &g_levelRecords[g_currentRecord].bodies[0]) == 0) {
        return;
    }
    if (MenuObj_Bind(id1, &g_levelRecords[g_currentRecord].bodies[1]) == 0) {
        return;
    }
    if (MenuObj_Bind(id2, &g_levelRecords[g_currentRecord].bodies[2]) == 0) {
        return;
    }
    MenuObj_Bind(id3, &g_levelRecords[g_currentRecord].bodies[3]);
}
