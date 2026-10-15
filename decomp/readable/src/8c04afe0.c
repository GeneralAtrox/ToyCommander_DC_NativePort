#include "game.h"

/* Loads a sound file: a PHI chunk of parts, then a WAVE chunk of sample names. Each part's sample is resolved
 * against the names. Returns NULL (and frees everything) when the file or a sample is bad. */
SoundDef *SoundDef_Load(const char *name)
{
    SoundDef *def;
    u8 *file;
    SoundPart *parts;
    u8 *names_chunk;
    u32 phi_size;
    u32 part_count;
    u32 names_size;
    struct {
        const char *data;
        s32 count;
    } names;

    def = (SoundDef *)Mem_AllocAligned(sizeof(SoundDef));
    if (def == NULL) {
        return NULL;
    }
    file = (u8 *)File_LoadMalloc(name);
    if (file == NULL) {
        Mem_FreeAligned(def);
        return NULL;
    }

    /* File header: tag at 0, PHI chunk size at 4, version at 8, part count at 12, parts from 24. */
    phi_size = *(u32 *)(file + 4);
    if (*(u32 *)file != SOUND_FILE_TAG || phi_size == 0 || *(u32 *)(file + 8) != SOUND_FILE_VERSION) {
        Mem_FreeAligned(file);
        Mem_FreeAligned(def);
        return NULL;
    }
    part_count = *(u32 *)(file + 12);
    parts = (SoundPart *)Mem_AllocAligned(part_count * (u32)sizeof(SoundPart));
    if (parts == NULL) {
        Mem_FreeAligned(file);
        Mem_FreeAligned(def);
        return NULL;
    }
    Mem_Copy(parts, file + 24, part_count * (u32)sizeof(SoundPart));

    /* The WAVE chunk follows the PHI chunk: its tag, then its size, then the names. */
    names_chunk = file + phi_size + 8;
    if (*(u32 *)names_chunk != SOUND_NAMES_TAG) {
        Mem_FreeAligned(parts);
        Mem_FreeAligned(file);
        Mem_FreeAligned(def);
        return NULL;
    }
    names_size = *(u32 *)(names_chunk + 4);
    names.data = (const char *)(names_chunk + 8);
    names.count = StrList_CountSeparators(names.data, names_size);

    Mem_Zero(def, sizeof(SoundDef));
    def->count = (s32)part_count;
    def->parts = parts;
    if (SoundDef_ResolveSamples(def, (SoundSampleResolveFn)StrList_FindFile, &names,
                                SoundDef_ReleaseSamples) != 0) {
        return def;
    }

    Mem_FreeAligned(parts);
    Mem_FreeAligned(file);
    Mem_FreeAligned(def);
    return NULL;
}
