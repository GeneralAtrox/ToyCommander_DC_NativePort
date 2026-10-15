#include "game.h"

/* Builds the VMS file for a save and writes it to the drive's memory card. Without a done callback the call
 * waits for the card to finish and returns whether the card reported success. */
s32 Vmu_SaveFile(s32 drive, const char *name, const char *vms_desc, const char *boot_desc, const void *data, u32 size, VmuProgressFn progress, VmuDoneFn done, const void *eyecatch_palette, const void *eyecatch_pixels)
{
    VmuDrive *vmu;
    u32 file_size;
    void *file_data;
    s32 card_drive;
    s32 busy;
    s32 save_status;
    SYS_RTC_DATE rtc_date;
    BUS_TIME file_time;
    s32 success = 0;

    /* The tray hook is set aside while the save runs and restored at the end (only when waiting). */
    if (g_fsTrayHook != NULL) {
        g_fsTrayHookSaved = g_fsTrayHook;
        g_fsTrayHook = NULL;
    }

    file_size = size;
    file_data = Vms_BuildFile(vms_desc, boot_desc, data, &file_size, eyecatch_palette, eyecatch_pixels);
    if (file_data != NULL) {
        vmu = &g_vmuDrives[drive];
        vmu->buffer = file_data;
        vmu->done_fn = done;
        vmu->progress_fn = progress;
        card_drive = vmu->drive;

        Sy_RtcUpdate();
        syRtcGetDate(&rtc_date);
        file_time.year = rtc_date.year;
        file_time.month = rtc_date.month;
        file_time.day = rtc_date.day;
        file_time.hour = rtc_date.hour;
        file_time.minute = rtc_date.minute;
        file_time.second = rtc_date.second;
        file_time.dayOfWeek = rtc_date.dayOfWeek;

        save_status = buSaveFile(card_drive, name, file_data, file_size / VMS_BLOCK_SIZE, &file_time, 0);
        if (save_status == 0) {
            if (done == NULL) {
                busy = Bu_CheckBusy(card_drive);
                while (busy != 0) {
                    busy = Bu_CheckBusy(card_drive);
                }
                if (vmu->result == 0) {
                    success = 1;
                }
            } else {
                success = 1;
            }
        }
    }

    if (done == NULL && g_fsTrayHook == NULL) {
        if (g_fsTrayHookSaved != NULL) {
            g_fsTrayHook = g_fsTrayHookSaved;
            g_fsTrayHookSaved = NULL;
        }
    }
    return success;
}
