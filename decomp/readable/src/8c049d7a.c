#include "game.h"

/* Queues a track for the CD drive. The request gets the next sequence number, and Cdda_Update makes the
 * drive follow it. */
void Cdda_Play(s32 track)
{
    s32 disc_track;

    if (g_cdda.enabled == 0) {
        return;
    }

    disc_track = track + g_cdda.track_base;
    if (g_cdda.map_track != NULL) {
        disc_track = g_cdda.map_track(disc_track);
    }

    g_cdda.request.id = disc_track | g_cdda.sequence;
    g_cdda.sequence = g_cdda.sequence + CDDA_SEQUENCE_STEP;
    g_cdda.request.paused = 0;
}
