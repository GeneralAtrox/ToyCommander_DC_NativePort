#include "game.h"

/* Loads a WAV sample from a file name (or from data already in memory when g_libSoundFromMemory is set)
 * into out. Returns 1 on success; the sample's data is uploaded to sound RAM. */
u32 Lib_SoundLoadWav(const char *nameOrData, LibSoundSample *out)
{
    u8 *file = 0;
    u32 parsed;

    if (nameOrData == 0) {
        return 0;
    }

    if (g_libSoundFromMemory != 0) {
        file = (u8 *)nameOrData;
    } else {
        if (nameOrData[0] == 0) {
            return 0;
        }
        file = File_LoadMalloc(nameOrData);
        if (file == 0) {
            const char *fileName = Lib_PathFileName(nameOrData);

            file = File_LoadMalloc(fileName);
            if (file == 0) {
                return 0;
            }
        }
    }

    parsed = Lib_SoundParseWav(file, out);
    if (parsed != 0) {
        SoundRam_Upload(&out->data, &out->dataBytes);
        if (out->dataBytes != 0) {
            if (g_libSoundFromMemory == 0) {
                Mem_FreeAligned(file);
            }
            return 1;
        }
    }

    if (g_libSoundFromMemory == 0) {
        Mem_FreeAligned(file);
    }
    return 0;
}
