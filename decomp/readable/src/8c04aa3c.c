#include "game.h"

/* Loads a sample from a file name: tries WAV first, then AIFF.
   Returns 1 when the WAV loader succeeds, otherwise the AIFF loader's result. */
s32 SoundSample_LoadFile(LibSoundSample *out, const char *name)
{
    u32 wavResult;

    wavResult = Lib_SoundLoadWav(name, out);
    if (wavResult != 0) {
        return 1;
    }
    return (s32)Lib_SoundLoadAiff(name, out);
}
