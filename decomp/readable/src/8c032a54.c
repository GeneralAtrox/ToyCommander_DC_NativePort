#include "game.h"

/* Saves the settings block to the selected VMU. Returns 1 when building the settings fails. */
s32 Save_WriteSettings(void)
{
    if (Save_BuildSettings() != 0) {
        return 1;
    }

    return Vmu_SaveFile(g_vmuSelectedDrive,
                        g_strSettingsFileName,
                        g_strSettingsVmsDesc,
                        g_strSettingsBootDesc,
                        &g_settingsSave,
                        SAVE_SETTINGS_SIZE,
                        (VmuProgressFn)0,
                        (VmuDoneFn)Save_OnWriteDone,
                        g_vmuEyecatchPalette,
                        g_vmuEyecatchPixels);
}
