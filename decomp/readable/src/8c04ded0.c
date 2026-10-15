#include "game.h"

/* Polls the GD-ROM drive status and requests a fresh status when the drive
   is in a state that needs one (busy, no disc, error, or retry). */
void Gd_RefreshDriveStat(void)
{
    s32 status = gdFsGetDrvStat();

    if (status == GDD_DRVSTAT_BUSY ||
        status == GDD_DRVSTAT_OPEN ||
        status == GDD_DRVSTAT_NODISC ||
        status == GDD_DRVSTAT_ERROR) {
        gdFsReqDrvStat();
    }
}
