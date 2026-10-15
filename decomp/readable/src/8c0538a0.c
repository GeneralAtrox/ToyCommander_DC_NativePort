#include "game.h"

/* Reads the display settings from the config file into the display globals. */
void Display_LoadSettings(void)
{
    Config_OpenSection(g_strCfgSystem);

    g_displayDevice = Config_GetInt(g_strCfgNumDevice, -1);
    g_displayModeIndex = Config_GetInt(g_strCfgNumMode, -1);

    if (g_displayBppUnset != 0u) {
        g_displayDesiredBpp = Config_GetInt(g_strCfgModeDesiredBpp, 0);
    }

    g_clsMode = (u8)Config_GetInt(g_strCfgClsMode, 0);
    g_displayFullScreen = Config_GetInt(g_strCfgFullScreen, 1);

    Config_OpenSection(g_strConfigNoSection);
}
