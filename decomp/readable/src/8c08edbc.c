#include "game.h"

/* Hands back T as the original leaves it, then returns the result. */
static s32 movie_return(s32 result, u32 t)
{
    sh4_set_t(t);
    return result;
}

/* Finds the chunk of a movie stream's track: request 2 rewinds the stream to the track's start, request 0 seeks
 * to chunk position `wait` of the track, 1 / -1 step forward / backward. Returns the chunk index (or an error
 * < 0) and gives the chunk's address in the ring buffer and its size.
 *
 * Stream words: 0x04 track, 0x0c byte offset of the stream, 0x10 chunk index, 0x14 chunk position.
 * Track words: 0x04 track id, 0x44 file, 0x4c first index, 0x64 first position.
 * File words: 0x10 kind, 0x14 ring buffer size, 0x1c ring buffer, 0x38 chunk table, 0x44 chunk count,
 * 0x1a8 chunks loaded. A chunk entry (12 bytes): 0x00 offset, 0x04 size, 0x08 track id (u8), 0x09 flags (u8). */
s32 Sdk_MovieStreamGetChunk(void *stream, void **data_out, u32 *size_out, s32 request, s32 wait)
{
    u8 *track = (u8 *)(uintptr_t)*(u32 *)((u8 *)stream + 0x04);
    u8 *file = (u8 *)(uintptr_t)*(u32 *)(track + 0x44);
    u32 track_id = *(u32 *)(track + 0x04);
    s32 *stream_index = (s32 *)((u8 *)stream + 0x10);
    s32 *stream_pos = (s32 *)((u8 *)stream + 0x14);
    s32 step = request;
    s32 count = wait;
    s32 index;
    s32 new_pos;
    s32 remaining;
    s32 loaded;
    u32 kind;
    u32 ring_size;
    u32 ring_offset;
    u8 *entry;
    u8 flags;

    if (request == 2) {
        *stream_index = *(s32 *)(track + 0x4c);
        *stream_pos = *(s32 *)(track + 0x64);
        return movie_return(*stream_index, 1);
    }

    if (request == 0) {
        if (wait < 0) {
            return movie_return(-1, 0);
        }
        if (*stream_pos < wait) {
            count = wait - *stream_pos;
            step = 1;
        } else if (*stream_pos > wait) {
            count = *stream_pos - wait;
            step = -1;
        } else {
            count = 0;
        }
    }

    if (!data_out) {
        return movie_return(-5, 1);
    }
    if (!size_out) {
        return movie_return(-5, 1);
    }
    if (*stream_index + step < 0) {
        return movie_return(-5, 0);
    }

    *(u32 *)data_out = 0;
    *size_out = 0;
    index = *stream_index + step;
    entry = (u8 *)(uintptr_t)*(u32 *)(file + 0x38) + index * 12;
    if (step == 1 || step == 0) {
        remaining = *(s32 *)(file + 0x44) - index;
    } else {
        remaining = index + 1;
    }
    new_pos = count * step + *stream_pos;

    while (remaining > 0) {
        remaining--;
        if ((u32)entry[8] == track_id) {
            count--;
            if (count <= 0) {
                break;
            }
        }
        index += step;
        entry += step * 12;
    }

    kind = *(u32 *)(file + 0x10);
    if (kind == 5 || kind == 7) {
        loaded = *(s32 *)(file + 0x1a8);
        if (index >= loaded) {
            return movie_return(-1, 1);
        }
        if (loaded == *(s32 *)(file + 0x44) && (u32)entry[8] != track_id) {
            return movie_return(-1, 0);
        }
    } else {
        if (index >= *(s32 *)(file + 0x44)) {
            return movie_return(-1, 1);
        }
        if ((u32)entry[8] != track_id) {
            return movie_return(-1, 0);
        }
    }

    if (index < 0) {
        return movie_return(index, 0);
    }
    *size_out = *(u32 *)(entry + 4);
    flags = entry[9];
    if (flags & 2) {
        return movie_return(-4, 0);
    }
    if (!(flags & 1)) {
        return movie_return(-2, 1);
    }
    *stream_index = index;
    *stream_pos = new_pos;
    if (*size_out == 0) {
        return movie_return(index, 1);
    }

    ring_size = *(u32 *)(file + 0x14);
    sh4_set_t(0);
    ring_offset = Shc_ModU32(ring_size, *(u32 *)entry + *(u32 *)((u8 *)stream + 0x0c));
    *(u32 *)data_out = ring_offset + *(u32 *)(file + 0x1c);
    if (entry[9] & 4) {
        *(u32 *)data_out += *(u32 *)(file + 0x14);
        return movie_return(index, 0);
    }
    return movie_return(index, 1);
}
