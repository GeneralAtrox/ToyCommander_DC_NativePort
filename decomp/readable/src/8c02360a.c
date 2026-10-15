#include "game.h"

/* Runs the level select menu for a group. Restarting the cursor when the group changes; returns the
 * Menu_WaitChoice result. */
s32 Menu_RunLevelSelect(s32 group)
{
    s32 previous_group;

    g_menuFlags &= ~MENU_FLAG_MAIN_MENU;
    previous_group = g_menuRecordGroup;
    if (previous_group != group) {
        g_menuRecordIndex = 0;
    }
    g_menuRecordGroup = group;
    return Menu_WaitChoice(MENU_FLAG_OVERLAY | MENU_FLAG_LEVEL_SELECT, MENU_LEVEL_ENTRIES, &g_menuRecordIndex);
}
