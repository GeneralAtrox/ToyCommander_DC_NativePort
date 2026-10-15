#include "game.h"

/* Runs the main menu: waits for a choice among MENU_MAIN_ENTRIES, keeping the cursor in g_mainMenuCursor. */
s32 Menu_RunMainMenu(void)
{
    u32 flags = MENU_FLAG_MAIN_MENU | MENU_FLAG_OVERLAY;

    return Menu_WaitChoice(flags, MENU_MAIN_ENTRIES, &g_mainMenuCursor);
}
