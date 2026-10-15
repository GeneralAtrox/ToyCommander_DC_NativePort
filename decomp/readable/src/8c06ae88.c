#include "game.h"

/* A guest address kept as a u32 (the loader's frame and chunk walk store addresses as words). */
static u8 *bytesAt(u32 addr)
{
    return (u8 *)(uintptr_t)addr;
}

static u32 addressOf(const u8 *p)
{
    return (u32)(uintptr_t)p;
}

/* AIFF fields are big-endian. */
static u32 readBe16(const u8 *p)
{
    return ((u32)p[0] << 8) | (u32)p[1];
}

static u32 readBe32(const u8 *p)
{
    return ((u32)p[0] << 24) | ((u32)p[1] << 16) | ((u32)p[2] << 8) | (u32)p[3];
}

/* Chunk ids are compared as little-endian words. */
static u32 readLe32(const u8 *p)
{
    return (u32)p[0] | ((u32)p[1] << 8) | ((u32)p[2] << 16) | ((u32)p[3] << 24);
}

/* A file read by File_LoadMalloc is freed here; a file already in memory belongs to the caller. */
static void freeFileIfOwned(u8 *file)
{
    if (g_libSoundFromMemory == 0u) {
        Mem_FreeAligned(file);
    }
}

/* Loads an AIFF file (a name, or the file itself when g_libSoundFromMemory is set) into out.
 * Returns 1 when out holds a 16-bit or 8-bit mono sample. */
u32 Lib_SoundLoadAiff(const char *nameOrData, LibSoundSample *out)
{
    struct {
        u32 chunk;               /* 0x00: address of the chunk being walked */
        u32 chunkSize;           /* 0x04: its size; while the rate is decoded, the rate exponent */
        u32 loopEnd;             /* 0x08: INST end marker id, -1 = none */
        u32 loopBegin;           /* 0x0c: INST begin marker id, -1 = none */
        f32 rate;                /* 0x10: sample rate as a float */
        u16 markerCount;         /* 0x14 */
        u32 mantissaHigh;        /* 0x18: the 80-bit rate's mantissa, high word */
        u32 mantissaLow;         /* 0x1c: its low word */
        u32 commSize;            /* 0x20 */
        u32 end;                 /* 0x24: end of the FORM chunk */
        u16 channelCount;        /* 0x28 */
        struct {
            u32 markerId;        /* 0x00 of the slot */
            u32 markerPos;       /* 0x04 of the slot */
        } markers[8];            /* 0x2c */
    } state;
    u8 *file;
    u32 expo;
    u32 frames;
    u32 bits;
    u32 prod;
    f32 val;

    state.markerCount = 0u;
    state.loopEnd = 0xffffffffu;
    state.loopBegin = 0xffffffffu;
    if (nameOrData == 0 || out == 0) {
        return 0u;
    }

    if (g_libSoundFromMemory != 0u) {
        file = (u8 *)nameOrData;
    } else {
        if (nameOrData[0] == 0) {
            return 0u;
        }
        file = (u8 *)File_LoadMalloc(nameOrData);
        if (file == 0) {
            return 0u;
        }
    }

    if (readLe32(file) != LIB_FOURCC_FORM || readBe32(file + 4) == 0u || readLe32(file + 8) != LIB_FOURCC_AIFF) {
        freeFileIfOwned(file);
        return 0u;
    }

    state.end = addressOf(file) + readBe32(file + 4) + 8u;
    state.chunk = addressOf(file) + 12u;
    state.commSize = readBe32(file + 16);
    if (readLe32(file + 12) != LIB_FOURCC_COMM || state.commSize != 0x12u) {
        freeFileIfOwned(file);
        return 0u;
    }

    /* COMM: channels, frames, sample size, then the 80-bit sample rate. */
    state.channelCount = (u16)readBe16(file + 20);
    frames = readBe32(file + 22);
    out->sampleCount = ((s32)frames >= 65532) ? 65532u : frames;
    bits = readBe16(file + 26);
    out->bitsPerSample = (s32)bits;
    prod = (u32)out->bitsPerSample * out->sampleCount;
    if ((s32)prod < 0) {
        prod = prod + 7u;
    }
    out->dataBytes = (u32)((s32)prod >> 3);

    expo = (((u32)file[28] & 0x7fu) << 8) | (u32)file[29];
    state.chunkSize = expo;
    state.mantissaHigh = readBe32(file + 30);
    state.mantissaLow = readBe32(file + 34);

    if (expo == 0u && state.mantissaHigh == 0u && state.mantissaLow == 0u) {
        state.rate = 0.0f;
    } else if (expo == 0x7fffu) {
        /* infinity: a float constant stored after the image string */
        state.rate = *(const f32 *)((const u8 *)g_strImageDecodeNoName + 0xbcu);
    } else {
        f32 two31 = 2147483648.0f;
        f32 hi;
        f32 lo;
        f32 v1;
        f32 v2;
        u32 exponent = expo - 16414u;

        state.chunkSize = exponent;
        hi = (f32)(s32)(state.mantissaHigh + 0x80000000u);
        hi = hi + two31;
        v1 = fn_8c094800(hi, exponent);
        state.rate = v1;

        lo = (f32)(s32)(state.mantissaLow + 0x80000000u);
        lo = lo + two31;
        v2 = fn_8c094800(lo, exponent - 32u);
        state.rate = v1 + v2;
    }

    val = state.rate;
    if (((u32)file[28] & 0x80u) != 0u) {
        val = -val;
    }
    out->sampleRate = sh4_ftrc(val);

    if (state.channelCount != 1u || (bits != 16u && bits != 8u)) {
        freeFileIfOwned(file);
        return 0u;
    }

    /* Walk the chunks after COMM up to the end of the FORM chunk. */
    state.chunk = state.chunk + state.commSize + 8u;
    state.chunkSize = readBe32(bytesAt(state.chunk) + 4);
    for (;;) {
        u8 *chunk = bytesAt(state.chunk);
        u32 nextChunk;

        if (state.chunkSize != 0u) {
            u32 id = readLe32(chunk);
            u8 *body = chunk + 8;

            if (id == LIB_FOURCC_SSND) {
                u8 *soundData = body + 8;

                if (readBe32(body) != 0u || readBe32(body + 4) != 0u) {
                    freeFileIfOwned(file);
                    return 0u;
                }
                out->data = soundData;
                SoundRam_Upload(&out->data, &out->dataBytes);
                if (out->dataBytes == 0u) {
                    freeFileIfOwned(file);
                    return 0u;
                }
                if (out->bitsPerSample == 16) {
                    const u8 *src = soundData;
                    u16 *dst = (u16 *)out->data;
                    s32 remaining = (s32)out->sampleCount;

                    out->format = LIB_SOUND_FORMAT_16BIT;
                    while (remaining > 0) {
                        remaining = remaining - 1;
                        *dst = (u16)readBe16(src);
                        dst = dst + 1;
                        src = src + 2;
                    }
                } else {
                    out->format = LIB_SOUND_FORMAT_8BIT;
                    Mem_Copy(out->data, soundData, out->sampleCount);
                }
            } else if (id == LIB_FOURCC_MARK) {
                u32 count = readBe16(body);
                const u8 *marker = body + 2;
                u32 i;

                if (count > 8u) {
                    count = 8u;
                }
                state.markerCount = (u16)count;
                for (i = 0u; i < count; i++) {
                    u32 nameLen;

                    state.markers[i].markerId = readBe16(marker);
                    marker = marker + 2;
                    state.markers[i].markerPos = readBe32(marker);
                    if (out->bitsPerSample == 16) {
                        state.markers[i].markerPos = state.markers[i].markerPos << 1;
                    }
                    marker = marker + 4;
                    /* a Pascal string, padded to an even length */
                    nameLen = (u32)marker[0] + 1u;
                    if ((nameLen & 1u) != 0u) {
                        nameLen = nameLen + 1u;
                    }
                    marker = marker + (nameLen & 0xffu);
                }
            } else if (id == LIB_FOURCC_INST) {
                if (readBe16(body + 8) != 0u) {
                    state.loopBegin = readBe16(body + 10);
                    state.loopEnd = readBe16(body + 12);
                }
            }
        }

        nextChunk = state.chunk + state.chunkSize + 8u;
        state.chunk = nextChunk;
        state.chunkSize = readBe32(bytesAt(nextChunk) + 4);
        if (nextChunk >= state.end) {
            break;
        }
    }

    freeFileIfOwned(file);
    return 1u;
}
