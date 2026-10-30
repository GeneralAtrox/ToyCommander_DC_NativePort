#include "game.h"

/* Runs the input update with the menu flags as its argument (r4); the other argument words are zero. */
static void Menu_UpdateInput(u32 flags)
{
    sh4_set_r(4, flags);
    ((void (*)(u32, u32, u32, u32))Input_UpdatePlayerMaps)(flags, 0u, 0u, 0u);
}

/* Waits for the menu to choose an entry. Returns MENU_WAIT_NONE while nothing is chosen, a MENU_WAIT_* result
 * for a timeout, abort or cancel, or the chosen index + 1 (the index is stored in *cursor). */
s32 Menu_WaitChoice(u32 flags, s32 count, s32 *cursor)
{
    u32 now;
    u32 flagsNow;
    s32 choice;
    s32 result;
    Viewport *viewport;

    if (g_menuRestoreCursor != 0) {
        g_menuRestoreCursor = 0;
        g_overlaySelectedButton = *cursor;
    }

    g_menuFlags = (g_menuFlags | flags) & ~MENU_FLAG_ANIMS_WAITING;
    g_overlayButtonCount = count;

    now = g_gameTime;
    flagsNow = g_menuFlags;
    if ((flagsNow & MENU_FLAG_TIMEOUT_START) != 0) {
        now = g_menuTimeout + now;
        g_menuTimeoutAt = now;
        g_menuFlags = (g_menuFlags & ~MENU_FLAG_TIMEOUT_START) | MENU_FLAG_TIMEOUT_RUNNING;
    } else if ((flagsNow & MENU_FLAG_TIMEOUT_RUNNING) != 0 && now > g_menuTimeoutAt) {
        sh4_set_r(4, flagsNow);
        return MENU_WAIT_TIMEOUT;
    }

    choice = g_menuChoice;
    if (choice == MENU_CHOICE_ABORT) {
        sh4_set_r(4, flagsNow);
        return MENU_WAIT_ABORT;
    }
    if (choice == MENU_CHOICE_CANCEL) {
        Menu_UpdateInput(flagsNow);
        g_overlaySelectedButton = MENU_CHOICE_NONE;
        g_menuChoice = MENU_CHOICE_NONE;
        g_menuRestoreCursor = 1;
        sh4_set_r(4, flagsNow);
        return MENU_WAIT_CANCEL;
    }
    if (choice == MENU_CHOICE_NONE) {
        sh4_set_r(4, flagsNow);
        return MENU_WAIT_NONE;
    }

    g_menuRestoreCursor = 1;
    Menu_UpdateInput(flagsNow);
    *cursor = g_menuChoice;
    result = g_menuChoice + 1;
    g_menuChoice = MENU_CHOICE_NONE;

    viewport = g_activeViewport;
    if (viewport != NULL) {
        viewport->input_map->pressed = 0;
    }
    sh4_set_r(4, (u32)(uintptr_t)viewport);
    return result;
}
