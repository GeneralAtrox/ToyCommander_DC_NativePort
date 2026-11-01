#include "game.h"

/* Opens a stream on one track of a movie file: the track is chosen by name (arg1), else by index (arg2, 1-based)
 * when kind is 0, else as the arg2-th track of that kind. The stream record comes from the preallocated pool
 * (g_cdSkipEntries[4]) when there is one, else from Mem_Calloc. Returns the record, or NULL. */
void *Sdk_MovieStreamOpen(void *file, s32 arg1, s32 arg2, s32 kind)
{
    typedef struct MovieTrack {
        s32 kind;                /* 0x00 */
        u8 unknown_04[0x10];
        u8 name[0x48];           /* 0x14 */
        void *stream;            /* 0x5c: the open stream record */
        u32 open;                /* 0x60 */
        u8 unknown_64[0xc];
    } MovieTrack; /* 0x70 bytes */

    typedef struct MovieFile {
        u32 unknown_00;
        s32 track_count;         /* 0x04 */
        u8 unknown_08[0xc8];
        MovieTrack tracks[1];    /* 0xd0: track_count tracks */
    } MovieFile;

    typedef struct StreamRecord {
        s32 kind;                /* 0x00: the track's kind */
        MovieTrack *track;       /* 0x04 */
        void *prev_stream;       /* 0x08: the track's stream before this one */
        u8 unknown_0c[0xc];
    } StreamRecord; /* 0x18 bytes */

    typedef struct StreamPool {
        u32 unknown_00;
        StreamRecord *records;   /* 0x04 */
        u32 unknown_08;
        s32 count;               /* 0x0c */
    } StreamPool;

    MovieFile *movie = (MovieFile *)file;
    StreamPool *pool = (StreamPool *)(uintptr_t)g_cdSkipEntries[4];
    StreamRecord *record;
    MovieTrack *track = NULL;
    s32 i;

    if (pool != NULL && pool->records != NULL) {
        /* take the first free record of the pool */
        record = pool->records;
        i = 0;
        while (i < pool->count && record->kind != 0) {
            i++;
            record++;
        }
        if (i == pool->count) {
            return NULL;
        }
    } else {
        record = (StreamRecord *)Mem_Calloc(1, sizeof(StreamRecord), 0);
        if (record == NULL) {
            return NULL;
        }
    }

    if (arg1 != 0) {
        for (i = 0; i < movie->track_count; i++) {
            if (Str_CompareNames((u32)(uintptr_t)movie->tracks[i].name, (u32)arg1) == 0) {
                track = &movie->tracks[i];
                break;
            }
        }
    } else if (arg2 != -1 && kind == 0) {
        track = &movie->tracks[arg2 - 1];
    } else if (kind != 0) {
        s32 wanted = arg2 >= 1 ? arg2 : 1;
        s32 found = 0;

        for (i = 0; i < movie->track_count; i++) {
            if (movie->tracks[i].kind == kind) {
                found++;
                if (found == wanted) {
                    track = &movie->tracks[i];
                    break;
                }
            }
        }
    }

    if (track == NULL) {
        pool = (StreamPool *)(uintptr_t)g_cdSkipEntries[4];
        if (pool == NULL || pool->records == NULL) {
            Mem_Free(record);
        }
        return NULL;
    }

    record->track = track;
    record->kind = track->kind;
    record->prev_stream = track->stream;
    Lib_MovieFillStreamRecord(record);
    track->stream = record;
    track->open = 1;
    return record;
}
