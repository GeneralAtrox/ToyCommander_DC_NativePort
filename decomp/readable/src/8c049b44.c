#include "game.h"

/* Makes the CD audio track the drive plays (g_cdda.current) follow the track the game asked for (g_cdda.request):
 * pauses, resumes or stops the drive as needed, then starts the requested track. */
void Cdda_Update(void)
{
    CddaTrack *current = &g_cdda.current;
    CddaTrack *request = &g_cdda.request;
    u8 track;

    if (current->id == request->id) {
        if (current->paused == request->paused) {
            gdFsReqDrvStat();
            if (current->paused != 0) {
                return;
            }
            if (request->id == CDDA_NO_TRACK) {
                return;
            }
            if (gdFsGetDrvStat() != GDD_DRVSTAT_PAUSE) {
                return;
            }
            request->id = CDDA_NO_TRACK;
            current->id = CDDA_NO_TRACK;
            request->paused = 0;
            current->paused = 0;
        } else if (request->paused == 0) {
            if (Gd_DaResume() != 0) {
                return;
            }
            current->paused = 0;
        } else {
            if (Gd_DaPause() != 0) {
                return;
            }
            current->paused = 1;
        }
        return;
    }

    if (current->id != CDDA_NO_TRACK) {
        if (Gd_DaStop() != 0) {
            return;
        }
        current->id = CDDA_NO_TRACK;
        current->paused = 0;
    }

    if (request->id == CDDA_NO_TRACK) {
        return;
    }
    if (request->paused != 0) {
        return;
    }

    /* The drive takes the track number as one byte. */
    track = (u8)request->id;
    if (gdFsDaPlay(track, track, 0) != 0) {
        return;
    }
    current->id = request->id;
    current->paused = 0;
}
