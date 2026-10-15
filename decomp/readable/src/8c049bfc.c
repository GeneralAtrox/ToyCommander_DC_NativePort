#include "game.h"

/* A TOC entry whose top byte is 1 is an audio track. */
static int is_audio_entry(u32 entry)
{
    return (entry >> 24) == 1u;
}

/* Reads the disc's table of contents until the drive is ready, then counts the audio tracks: the run of
 * audio entries from the first one, stopping at the first entry after it. Stores the count in g_cdda. */
s32 Cdda_ScanTracks(void)
{
    u32 toc[102];
    s32 index = 2;
    s32 result;
    s32 track_count;

    do {
        result = Gd_GetToc(1, toc);
    } while (result == CDDA_SDK_BUSY);

    while (!is_audio_entry(toc[index])) {
        index++;
    }

    g_cdda.track_base = 4;
    while (is_audio_entry(toc[index])) {
        index++;
    }

    track_count = index - g_cdda.track_base;
    g_cdda.track_count = track_count;
    return track_count;
}
