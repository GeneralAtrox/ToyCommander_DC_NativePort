#include "game.h"

/* Reports a failed load: the message names the file and the source line, and the error text repeats it. */
static void Anim_ReportFail(const char *path, u32 line, const char *fmt, s32 code, const char *errfmt)
{
    char message[PATH_MAX_LEN];
    char *name = Path_GetFileName(path);

    sprintf(message, fmt, name, g_strAnimSource, line);
    g_fileError = code;
    sprintf(g_fileErrorText, errfmt, message);
}

/* Reports an allocation failure of size bytes. */
static void Anim_ReportAllocFail(u32 size, u32 line)
{
    char message[PATH_MAX_LEN];

    sprintf(message, g_strAnimCantAlloc, size, g_strAnimSource, line);
    g_fileError = 1;
    sprintf(g_fileErrorText, g_strAnimNotEnoughMem, message);
}

/* Closes the stream and frees the track list (if built) on a failed load. */
static AnimFile *Anim_Abort(LibStream *stream, AnimTrackList *list)
{
    Lib_StreamClose(stream);
    if (list != NULL) {
        AnimTrackList_Free(list);
    }
    return NULL;
}

/* Loads an .A5D animation file. The CMDs chunk is read into an AnimFile; the PHI and FLOW chunks hold the event
 * names, which g_animEventResolver turns into ids for the tracks. Returns NULL on failure. */
AnimFile *Anim_LoadA5D(const char *path)
{
    LibStream *stream;
    AnimTrackList *list = NULL;
    AnimFile *anim;
    AnimTrack *track;
    AnimEventResolveFn resolve;
    u32 magic;
    u32 chunk_id;
    u32 chunk_size;
    u32 version;
    s32 data_pos;
    s32 pos;
    u32 cmd_size = 0;
    s32 cmd_pos = 0;
    u32 phi_size = 0;
    s32 phi_pos = 0;
    u8 *phi_data = NULL;
    char *effect_names = NULL;
    u32 flow_size = 0;
    s32 flow_pos = 0;
    u8 *flow_data = NULL;
    char *sound_names = g_fileErrorText;
    u32 i;
    u32 j;

    if (File_GetSize(path) == 0) {
        Anim_ReportFail(path, 0x36u, g_strAnimNotFound, 2, g_strAnimFileNotFound);
        return NULL;
    }
    stream = Lib_StreamOpen(path, 0, NULL, 0);
    if (stream == NULL) {
        Anim_ReportFail(path, 0x3bu, g_strAnimCantOpen, 2, g_strAnimFileNotFound);
        return NULL;
    }
    if (Lib_StreamRead(stream, &magic, 4) != 4) {
        Anim_ReportFail(path, 0x3fu, g_strAnimCantRead, 7, g_strAnimReadError);
        return Anim_Abort(stream, list);
    }
    if (magic != 0x21443541u) {
        Anim_ReportFail(path, 0x42u, g_strAnimNoChunkId, 9, g_strAnimUnknownFormat);
        return Anim_Abort(stream, list);
    }

    /* Chunks: a 4-byte id and a 4-byte size, then the data. The loop ends at the end of the file. */
    for (;;) {
        if (Lib_StreamRead(stream, &chunk_id, 4) != 4) {
            pos = (s32)(stream->cur - stream->data);
            if (Lib_StreamSeek(stream, 0, 1) == pos) {
                break;
            }
            Anim_ReportFail(path, 0x4du, g_strAnimSeekFailed, 7, g_strAnimReadError);
            return Anim_Abort(stream, list);
        }
        if (Lib_StreamRead(stream, &chunk_size, 4) != 4) {
            Anim_ReportFail(path, 0x52u, g_strAnimCantRead, 7, g_strAnimReadError);
            return Anim_Abort(stream, list);
        }
        data_pos = Lib_StreamSeek(stream, 0, 1);

        if (chunk_id == 0x21524448u) {                 /* "HDR!" */
            if (Lib_StreamRead(stream, &version, 4) != 4) {
                Anim_ReportFail(path, 0x5cu, g_strAnimCantRead, 7, g_strAnimReadError);
                return Anim_Abort(stream, list);
            }
            if (version != 0x64u) {
                Anim_ReportFail(path, 0x5eu, g_strAnimBadVersion, 9, g_strAnimUnknownFormat);
                return Anim_Abort(stream, list);
            }
        } else if (chunk_id == 0x73444d43u) {          /* "CMDs" */
            cmd_size = chunk_size;
            cmd_pos = Lib_StreamSeek(stream, 0, 1);
        } else if (chunk_id == 0x21494850u) {          /* "PHI!" */
            phi_size = chunk_size;
            phi_pos = Lib_StreamSeek(stream, 0, 1);
        } else if (chunk_id == 0x574f4c46u) {          /* "FLOW" */
            flow_size = chunk_size;
            flow_pos = Lib_StreamSeek(stream, 0, 1);
        }
        Lib_StreamSeek(stream, data_pos + (s32)chunk_size, 0);
    }

    anim = Mem_AllocAligned(cmd_size);
    if (anim == NULL) {
        Anim_ReportAllocFail(cmd_size, 0x7du);
        return Anim_Abort(stream, list);
    }
    Lib_StreamSeek(stream, cmd_pos, 0);
    if (Lib_StreamRead(stream, anim, cmd_size) != cmd_size) {
        Anim_ReportFail(path, 0x82u, g_strAnimCantRead, 7, g_strAnimReadError);
        return Anim_Abort(stream, list);
    }
    if (flow_size == 0 && phi_size == 0) {
        Lib_StreamClose(stream);
        return anim;
    }

    list = Anim_BuildTrackList(anim);
    if (list == NULL) {
        Anim_ReportFail(path, 0x8au, g_strAnimNoReloc, 1, g_strAnimNotEnoughMem);
        return Anim_Abort(stream, list);
    }
    if (list->count == 0) {
        AnimTrackList_Free(list);
        Lib_StreamClose(stream);
        return anim;
    }

    if (phi_size != 0) {
        Lib_StreamSeek(stream, phi_pos, 0);
        phi_data = Mem_AllocAligned(phi_size);
        if (phi_data == NULL) {
            Anim_ReportAllocFail(phi_size, 0x97u);
            return Anim_Abort(stream, list);
        }
        if (Lib_StreamRead(stream, phi_data, phi_size) != phi_size) {
            Anim_ReportFail(path, 0x9au, g_strAnimCantRead, 7, g_strAnimReadError);
            return Anim_Abort(stream, list);
        }
        effect_names = (char *)phi_data;
    }
    if (flow_size != 0) {
        Lib_StreamSeek(stream, flow_pos, 0);
        flow_data = Mem_AllocAligned(flow_size);
        if (flow_data == NULL) {
            if (phi_data != NULL) {
                Mem_FreeAligned(phi_data);
            }
            Anim_ReportAllocFail(flow_size, 0xa5u);
            return Anim_Abort(stream, list);
        }
        if (Lib_StreamRead(stream, flow_data, flow_size) != flow_size) {
            Anim_ReportFail(path, 0xa8u, g_strAnimCantRead, 7, g_strAnimReadError);
            return Anim_Abort(stream, list);
        }
        sound_names = (char *)flow_data;
    }

    /* Each track gets its id from its name (key1 set: a sound, else an effect), and the id is stored into
     * every word the track points at. */
    for (i = 0; i < list->count; i++) {
        track = &list->items[i];
        resolve = g_animEventResolver;
        if (track->key1 == 0) {
            if (resolve != NULL) {
                track->key0 = resolve(0xca, effect_names);  /* ANIM_EVENT_EFFECT */
            }
            effect_names += strlen(effect_names) + 1;
        } else {
            if (resolve != NULL) {
                track->key0 = resolve(0xc8, sound_names);   /* ANIM_EVENT_SOUND */
            }
            sound_names += strlen(sound_names) + 1;
        }
        for (j = 0; j < track->count; j++) {
            *(u32 *)(uintptr_t)track->values[j] = track->key0;
        }
    }

    if (flow_data != NULL) {
        Mem_FreeAligned(flow_data);
    }
    if (phi_data != NULL) {
        Mem_FreeAligned(phi_data);
    }
    AnimTrackList_Free(list);
    Lib_StreamClose(stream);
    return anim;
}
