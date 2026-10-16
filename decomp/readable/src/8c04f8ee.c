#include "game.h"

/* Reports a failed load: the message names the file and the source line, and g_fileErrorText gets the reason. */
static void Anim_Fail(const char *path, char *message, u32 line, const char *fmt, s32 code, const char *errfmt)
{
    char *name = Path_GetFileName(path);

    sprintf(message, fmt, name, g_strAnimSource, line);
    g_fileError = code;
    sprintf(g_fileErrorText, errfmt, message);
}

/* Reports an allocation of size bytes that failed. */
static void Anim_AllocFail(char *message, u32 size, u32 line)
{
    sprintf(message, g_strAnimCantAlloc, size, g_strAnimSource, line);
    g_fileError = FILE_ERR_NO_MEMORY;
    sprintf(g_fileErrorText, g_strAnimNotEnoughMem, message);
}

/* Loads an .A5D chunk file into one block (the CMDs chunk, which is the AnimFile). The PHI chunk holds sound names
 * and the FLOW chunk effect names; each track key is resolved through g_animEventResolver and stored into the
 * words its track lists. Returns NULL, with g_fileError set, when the file is bad. */
AnimFile *Anim_LoadA5D(const char *path)
{
    char message[0x400];
    LibStream *stream = NULL;
    AnimFile *anim = NULL;
    AnimFile *result = NULL;
    AnimTrackList *tracks = NULL;
    void *sound_block = NULL;
    void *effect_block = NULL;
    char *sound_names = NULL;
    char *effect_names = g_fileErrorText;
    AnimEventResolveFn resolver;
    u32 entry_r8 = sh4_r(8);
    u32 r8 = entry_r8;
    u32 file_size;
    u32 failed = 0;
    u32 loaded = 0;
    u32 chunk_id = 0;
    u32 chunk_size = 0;
    u32 chunk_start = 0;
    u32 version = 0;
    u32 cmd_size = 0;
    u32 cmd_start = 0;
    u32 sound_size = 0;
    u32 sound_start = 0;
    u32 effect_size = 0;
    u32 effect_start = 0;
    u32 len;
    u32 i;
    u32 j;

    sh4_set_r(8, r8);
    for (;;) {
        file_size = File_GetSize(path);
        r8 = (u32)(uintptr_t)Path_GetFileName;
        sh4_set_r(8, r8);
        if (file_size == 0) {
            Anim_Fail(path, message, 0x36u, g_strAnimNotFound, FILE_ERR_NOT_FOUND, g_strAnimFileNotFound);
            break;
        }

        stream = Lib_StreamOpen(path, LIB_STREAM_READ, NULL, 0);
        if (stream == NULL) {
            Anim_Fail(path, message, 0x3bu, g_strAnimCantOpen, FILE_ERR_NOT_FOUND, g_strAnimFileNotFound);
            break;
        }

        if (Lib_StreamRead(stream, &chunk_id, 4) != 4) {
            Anim_Fail(path, message, 0x3fu, g_strAnimCantRead, FILE_ERR_READ, g_strAnimReadError);
            break;
        }
        /* File magic "A5D!" */
        if (chunk_id != 0x21443541u) {
            Anim_Fail(path, message, 0x42u, g_strAnimNoChunkId, 9, g_strAnimUnknownFormat);
            break;
        }

        /* Each chunk: a 4-byte id, a 4-byte size, then the payload. */
        for (;;) {
            if (Lib_StreamRead(stream, &chunk_id, 4) != 4) {
                /* No chunk id: this must be the end of the file. */
                chunk_start = (u32)(stream->cur - stream->data);
                if ((u32)Lib_StreamSeek(stream, 0, 1) != chunk_start) {
                    Anim_Fail(path, message, 0x4du, g_strAnimSeekFailed, FILE_ERR_READ, g_strAnimReadError);
                    failed = 1;
                }
                break;
            }
            if (Lib_StreamRead(stream, &chunk_size, 4) != 4) {
                Anim_Fail(path, message, 0x52u, g_strAnimCantRead, FILE_ERR_READ, g_strAnimReadError);
                failed = 1;
                break;
            }
            chunk_start = (u32)Lib_StreamSeek(stream, 0, 1);

            if (chunk_id == 0x21524448u) {
                /* "HDR!": the format version */
                if (Lib_StreamRead(stream, &version, 4) != 4) {
                    Anim_Fail(path, message, 0x5cu, g_strAnimCantRead, FILE_ERR_READ, g_strAnimReadError);
                    failed = 1;
                    break;
                }
                if (version != 0x64u) {
                    Anim_Fail(path, message, 0x5eu, g_strAnimBadVersion, 9, g_strAnimUnknownFormat);
                    failed = 1;
                    break;
                }
            } else if (chunk_id == 0x73444d43u) {
                /* "CMDs": the animation data, read into the AnimFile */
                cmd_size = chunk_size;
                cmd_start = (u32)Lib_StreamSeek(stream, 0, 1);
            } else if (chunk_id == 0x21494850u) {
                /* "PHI!": sound names */
                sound_size = chunk_size;
                sound_start = (u32)Lib_StreamSeek(stream, 0, 1);
            } else if (chunk_id == 0x574f4c46u) {
                /* "FLOW": effect names */
                effect_size = chunk_size;
                effect_start = (u32)Lib_StreamSeek(stream, 0, 1);
            }

            Lib_StreamSeek(stream, (s32)(chunk_start + chunk_size), 0);
        }
        if (failed) {
            break;
        }

        anim = Mem_AllocAligned(cmd_size);
        if (anim == NULL) {
            Anim_AllocFail(message, cmd_size, 0x7du);
            break;
        }
        Lib_StreamSeek(stream, (s32)cmd_start, 0);
        if (Lib_StreamRead(stream, anim, cmd_size) != cmd_size) {
            Anim_Fail(path, message, 0x82u, g_strAnimCantRead, FILE_ERR_READ, g_strAnimReadError);
            break;
        }
        if (effect_size == 0 && sound_size == 0) {
            loaded = 1;
            break;
        }

        tracks = Anim_BuildTrackList(anim);
        if (tracks == NULL) {
            Anim_Fail(path, message, 0x8au, g_strAnimNoReloc, FILE_ERR_NO_MEMORY, g_strAnimNotEnoughMem);
            break;
        }
        if (tracks->count == 0) {
            loaded = 1;
            break;
        }

        if (sound_size != 0) {
            Lib_StreamSeek(stream, (s32)sound_start, 0);
            sound_block = Mem_AllocAligned(sound_size);
            if (sound_block == NULL) {
                Anim_AllocFail(message, sound_size, 0x97u);
                break;
            }
            if (Lib_StreamRead(stream, sound_block, sound_size) != sound_size) {
                Anim_Fail(path, message, 0x9au, g_strAnimCantRead, FILE_ERR_READ, g_strAnimReadError);
                break;
            }
            sound_names = sound_block;
        }

        if (effect_size != 0) {
            Lib_StreamSeek(stream, (s32)effect_start, 0);
            effect_block = Mem_AllocAligned(effect_size);
            if (effect_block == NULL) {
                if (sound_block != NULL) {
                    Mem_FreeAligned(sound_block);
                }
                Anim_AllocFail(message, effect_size, 0xa5u);
                break;
            }
            if (Lib_StreamRead(stream, effect_block, effect_size) != effect_size) {
                Anim_Fail(path, message, 0xa8u, g_strAnimCantRead, FILE_ERR_READ, g_strAnimReadError);
                break;
            }
            effect_names = effect_block;
        }

        for (i = 0; i < tracks->count; i++) {
            AnimTrack *track = &tracks->items[i];

            if (track->key1 == 0) {
                /* Sound track: the name comes from the sound names. */
                resolver = g_animEventResolver;
                if (resolver != NULL) {
                    track->key0 = resolver(ANIM_EVENT_SOUND, sound_names);
                }
                len = strlen(sound_names);
                sound_names = sound_names + len + 1;
            } else {
                /* Effect track: the name comes from the effect names. */
                resolver = g_animEventResolver;
                r8 = (u32)(uintptr_t)resolver;
                sh4_set_r(8, r8);
                if (resolver != NULL) {
                    track->key0 = resolver(ANIM_EVENT_EFFECT, effect_names);
                }
                len = strlen(effect_names);
                effect_names = effect_names + len + 1;
            }

            for (j = 0; j < track->count; j++) {
                *(u32 *)(uintptr_t)track->values[j] = track->key0;
            }
        }

        loaded = 1;
        break;
    }

    if (loaded) {
        if (effect_block != NULL) {
            Mem_FreeAligned(effect_block);
        }
        if (sound_block != NULL) {
            Mem_FreeAligned(sound_block);
        }
        if (tracks != NULL) {
            AnimTrackList_Free(tracks);
        }
        sh4_set_r(8, r8);
        Lib_StreamClose(stream);
        result = anim;
    } else {
        if (stream != NULL) {
            sh4_set_r(8, r8);
            Lib_StreamClose(stream);
        }
        if (tracks != NULL) {
            AnimTrackList_Free(tracks);
        }
    }
    sh4_set_r(8, entry_r8);
    return result;
}
