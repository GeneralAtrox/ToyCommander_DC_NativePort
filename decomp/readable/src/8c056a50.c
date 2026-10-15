#include "game.h"

/* Finds the Kamui display mode code for a width, height and cable. Sets g_displayAltMode for the
 * alt-mode cable, and then matches the mode table with the modifier bits of the display config.
 * Returns DISPLAY_MODE_NONE when no table entry matches. */
u32 Display_FindModeCode(s32 width, s32 height, s32 alt)
{
    DisplayConfig *config;
    s32 cable;
    u32 modeFlag;
    s32 index;
    u32 code;

    cable = g_videoCable;
    if (cable == VIDEO_CABLE_ALT && alt != 0) {
        cable = 0;
    }
    g_displayAltMode = (cable == VIDEO_CABLE_ALT) ? 0u : 1u;

    config = g_displayConfig;
    modeFlag = ((config->flags & DISPLAY_CFG_MODE_FLAG) != 0) ? 1u : 0u;

    for (index = 0; index < DISPLAY_MODE_TABLE_SIZE; index++) {
        const DisplayModeEntry *entry = &g_displayModeTable[index];

        if (entry->cable != cable || entry->width != width || entry->height != height) {
            continue;
        }
        if (cable != 1 && entry->flag != modeFlag) {
            continue;
        }

        code = entry->km_mode;
        /* Modes 0x32, 0x36 and 0x3a get bit 0x40 when any of the OR_40 config bits is set. */
        if ((config->flags & DISPLAY_CFG_MODE_OR_40) != 0) {
            if (code == 0x32u || code == 0x36u || code == 0x3au) {
                code |= 0x40u;
            }
        }
        if ((config->flags & DISPLAY_CFG_MODE_CLEAR_8) != 0 && modeFlag == 0) {
            code &= ~0x8u;
        }
        return code;
    }

    return DISPLAY_MODE_NONE;
}
