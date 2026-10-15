#include "game.h"

/* Re-requests the drive status when the drive is busy, has no disc, is open,
   or reported an error. */
void Gd_RefreshDriveStatB(void)
{
    s32 status;

    status = gdFsGetDrvStat();
    if (status == GDD_DRVSTAT_ERROR || status == GDD_DRVSTAT_NODISC ||
        status == GDD_DRVSTAT_BUSY || status == GDD_DRVSTAT_OPEN) {
        gdFsReqDrvStat();
    }
}
