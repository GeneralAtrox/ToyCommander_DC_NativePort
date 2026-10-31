#include "game.h"

/* Str_CompareNames is registered as void, but it returns 0 when the name matches (a string compare). */
typedef s32 (*NameCompareFn)(u32 param_r4, u32 param_r5);

/*
 * Opens a stream on one track of a movie file. The track is picked by name (arg1 != 0), by 1-based index
 * (arg2, kind 0), or as the arg2-th track of the given kind. Returns the 0x18-byte stream handle (from the
 * shared handle table when there is one, else allocated), or NULL.
 */
void *Sdk_MovieStreamOpen(void *file, s32 arg1, s32 arg2, s32 kind)
{
    u8 *movie = (u8 *)file;
    u8 *table = *(u8 **)(g_libGripIconPvr + 0x288);
    u32 *stream;
    u8 *track = NULL;
    s32 i;

    if (table != NULL && *(u32 **)(table + 4) != NULL) {
        /* Take the first free handle of the table. */
        stream = *(u32 **)(table + 4);
        for (i = 0; i < *(s32 *)(table + 0xc); i++) {
            if (stream[0] == 0)
                break;
            stream += 6;
        }
        if (*(s32 *)(table + 0xc) == i)
            return NULL;
    } else {
        stream = (u32 *)Mem_Calloc(1, 0x18, 0);
        if (stream == NULL)
            return NULL;
    }

    if (arg1 != 0) {
        for (i = 0; i < *(s32 *)(movie + 4); i++) {
            u8 *entry = movie + 0xd0 + 0x70 * i;
            if (((NameCompareFn)Str_CompareNames)((u32)(uintptr_t)(entry + 0x14), (u32)arg1) == 0) {
                track = entry;
                break;
            }
        }
    } else if (arg2 != -1 && kind == 0) {
        track = movie + 0xd0 + 0x70 * (arg2 - 1);
    } else if (kind != 0) {
        s32 wanted = arg2 >= 1 ? arg2 : 1;
        s32 found = 0;
        for (i = 0; i < *(s32 *)(movie + 4); i++) {
            u8 *entry = movie + 0xd0 + 0x70 * i;
            if (*(s32 *)entry == kind) {
                found++;
                if (found == wanted) {
                    track = entry;
                    break;
                }
            }
        }
    }

    if (track == NULL) {
        table = *(u8 **)(g_libGripIconPvr + 0x288);
        if (table == NULL || *(u32 *)(table + 4) == 0)
            Mem_Free(stream);
        return NULL;
    }

    stream[1] = (u32)(uintptr_t)track;
    stream[0] = *(u32 *)track;
    stream[2] = *(u32 *)(track + 0x5c);
    Lib_MovieFillStreamRecord((void *)(uintptr_t)((s32)(uintptr_t)stream));
    *(u32 **)(track + 0x5c) = stream;
    *(u32 *)(track + 0x60) = 1;
    return stream;
}
