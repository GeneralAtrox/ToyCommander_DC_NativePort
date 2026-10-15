#include "game.h"

/* Runs the name entry screen; alt_title selects the alternate title text. Returns the Menu_WaitChoice result. */
s32 Menu_RunNameEntry(s32 alt_title)
{
    u32 flags = MENU_FLAG_NAME_ENTRY | MENU_FLAG_OVERLAY;

    if (alt_title != 0) {
        flags |= MENU_FLAG_NAME_ALT_TEXT;
    }
    return Menu_WaitChoice(flags, 0, &g_nameEntrySlot);
}
