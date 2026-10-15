#include "game.h"

/* Writes the display settings to the config file, one string key per setting. */
static void Display_SaveIntSetting(const char *key, s32 value)
{
    char *text;

    text = Text_FormatInt(value);
    Config_SetString(key, text);
}

void Display_SaveSettings(void)
{
    Config_OpenSection(g_strCfgSystem);

    Display_SaveIntSetting(g_strCfgNumDevice, g_displayDevice);
    Display_SaveIntSetting(g_strCfgNumMode, g_displayModeIndex);
    Display_SaveIntSetting(g_strCfgModeDesiredBpp, g_displayDesiredBpp);
    Display_SaveIntSetting(g_strCfgClsMode, g_clsMode);
    Display_SaveIntSetting(g_strCfgFullScreen, (s32)g_displayFullScreen);

    Config_OpenSection(g_strConfigNoSection);
}
