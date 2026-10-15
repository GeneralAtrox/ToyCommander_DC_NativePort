#include "game.h"

/* Reads the settings file's time stamp from the selected VMU into g_settingsFileTime.
 * On failure the save status becomes SAVE_STATUS_FAILED. */
void Save_ReadFileTime(void)
{
    BuFileInfo info;
    const char *fileName;
    s32 drive;

    /* The file name is the 4-byte literal 0x5f594f54 in the literal pool, 0x77cc bytes below g_vmuSelectedDrive. */
    fileName = (const char *)((u8 *)&g_vmuSelectedDrive - 0x77cc);
    drive = g_vmuSelectedDrive;

    if (Bu_GetFileInfo(drive, fileName, &info) == 0) {
        Mem_Copy(g_settingsFileTime, &info.time, (u32)sizeof(BUS_TIME));
        return;
    }
    g_saveStatus = SAVE_STATUS_FAILED;
}
