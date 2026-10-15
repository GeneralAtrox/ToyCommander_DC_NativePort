#include "game.h"

/* Saves the progress file "TOY_COMM." + player name to the selected VMU. Unless forced, it first runs
 * Save_BuildProgress and returns 1 when that succeeds. */
s32 Save_WriteProgress(s32 force)
{
    char fileName[VMU_FILE_NAME_LEN] = { 'T', 'O', 'Y', '_', 'C', 'O', 'M', 'M', '.', 0 };

    if (Save_BuildProgress() != 0 && force == 0) {
        return 1;
    }

    strcat(fileName, g_vmuPlayerName);
    return Vmu_SaveFile(g_vmuSelectedDrive, fileName, g_strProgressVmsDesc, g_strProgressBootDesc,
                        &g_progressSave, SAVE_PROGRESS_SIZE, NULL, (VmuDoneFn)Save_OnWriteDone, NULL,
                        NULL);
}
