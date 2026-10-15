/* S34: sound file loading (engine library): AIFF and WAV parsers into a LibSoundSample (sdk_lib.h).
 * Lib_SoundLoadAiff / Lib_SoundLoadWav take a file name, or the file already in memory when
 * g_libSoundFromMemory is set. Chunk ids are compared as little-endian words read from the file. */
#ifndef S34_H
#define S34_H

/* IFF / RIFF chunk ids as the loaders compare them (the bytes "FORM" read as a little-endian u32). */
#define LIB_FOURCC_FORM 0x4d524f46u /* "FORM" */
#define LIB_FOURCC_AIFF 0x46464941u /* "AIFF" */
#define LIB_FOURCC_COMM 0x4d4d4f43u /* "COMM": channels, frames, bits, 80-bit rate */
#define LIB_FOURCC_SSND 0x444e5353u /* "SSND": sample data */
#define LIB_FOURCC_MARK 0x4b52414du /* "MARK": loop markers */
#define LIB_FOURCC_INST 0x54534e49u /* "INST" */
#define LIB_FOURCC_RIFF 0x46464952u /* "RIFF" */
#define LIB_FOURCC_WAVE 0x45564157u /* "WAVE" */
#define LIB_FOURCC_FMT 0x20746d66u  /* "fmt " (the loader also accepts "FMT ") */
#define LIB_FOURCC_DATA 0x61746164u /* "data" (the loader also accepts "DATA") */

/* WAV fmt chunk format tags Lib_SoundParseWav accepts (mono only). */
#define LIB_WAV_FORMAT_PCM 0x1
#define LIB_WAV_FORMAT_ADPCM 0x20 /* Yamaha ADPCM: LibSoundSample.format 2 (4-bit) */

/* LibSoundSample.format values. */
#define LIB_SOUND_FORMAT_16BIT 0
#define LIB_SOUND_FORMAT_8BIT 1
#define LIB_SOUND_FORMAT_ADPCM 2

#endif
