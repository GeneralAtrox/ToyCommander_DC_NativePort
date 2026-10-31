#include "game.h"

/* A chunk table entry of the stream (12 bytes). */
typedef struct StreamChunk {
    u32 start;   /* 0x00: stream offset of the chunk data; 0 = not seen yet */
    u32 size;    /* 0x04 */
    u8 kind;     /* 0x08: two decimal digits of the chunk tag */
    u8 flags;    /* 0x09: 0x1 complete, 0x4 wrapped in the ring */
    u8 pad[2];
} StreamChunk;

/* This function's stack frame (0x34 bytes). */
typedef struct StreamFrame {
    u32 header;         /* 0x00: address of header_buf */
    u32 offset;         /* 0x04: stream offset of the next chunk header */
    u32 wrap;           /* 0x08: stream offset where the ring wrapped, 0 = none */
    u32 movie_kind;     /* 0x0c: the movie's flags word */
    u32 pos;            /* 0x10 */
    u32 table_bytes;    /* 0x14 */
    u32 prev_start;     /* 0x18 */
    u32 prev_size;      /* 0x1c */
    u32 unused[2];
    u8 header_buf[0x10]; /* 0x24 */
} StreamFrame;

enum { CHUNK_TAG_REC = 0x20636572 };

static int is_digit(u32 c)
{
    return (s32)c >= '0' && c <= '9';
}

/* Updates the stream's data rate from a chunk's arrival. */
static void stream_update_rate(u8 *s, u8 *movie, StreamChunk *chunk)
{
    u32 count;
    u32 size;

    if (*(u32 *)(s + 0x74) == 0) {
        *(u32 *)(s + 0x74) = 1;
    }
    count = *(u32 *)(s + 0x74);
    *(u32 *)(s + 0x74) = count - 1;
    size = (Shc_DivU32(count, *(u32 *)movie - chunk->start) + 0x7ff) & ~0x7ffu;
    if ((s32)size > *(s32 *)(s + 0x58)) {
        *(u32 *)(s + 0x58) = size;
    }
}

static void chunk_mark_complete(u8 *s, StreamFrame *frame, StreamChunk *chunk)
{
    chunk->flags |= 1;
    if (frame->wrap != 0 && chunk->start + *(u32 *)(s + 0x20) >= frame->wrap) {
        chunk->flags |= 4;
    }
    *(u32 *)(s + 0x48) += 1;
}

/* Scans newly read stream data for chunk headers and requests the next read; returns the bytes requested. */
u32 Lib_MovieScanStream(void *stream, u32 read_size)
{
    u32 param_1 = (u32)(uintptr_t)stream;
    u8 *s = (u8 *)(uintptr_t)param_1;
    u32 *repeat_count = (u32 *)(g_libGripIconPvr + 0x27c);
    u32 *toggle = (u32 *)(g_libGripIconPvr + 0x280);
    StreamFrame frame = {0};
    u8 *movie;
    u32 type;
    u32 pending;
    s32 want = (s32)read_size;
    s32 size;
    s32 result;
    u32 room;
    int is_movie;

    Span_AdvanceCursor((void *)(uintptr_t)((s32)param_1));
    movie = (u8 *)(uintptr_t)*(u32 *)s;
    frame.movie_kind = *LIB_MOVIE_FLAGS_WORD(movie);
    if (*(u32 *)(s + 0x17c) != 0) {
        return 0;
    }
    if (want >= 0x800) {
        if (want & 0x400) {
            want -= 0x400;
            *toggle = (*toggle == 0) ? 1u : 0u;
            if (*toggle == 0) {
                want -= 0x400;
            } else {
                want += 0x400;
            }
        }
    } else {
        u32 n;
        if (want != 0) {
            return 0;
        }
        want = *(s32 *)(s + 0x58);
        if (*(u32 *)(s + 0x5c) != 0) {
            n = *repeat_count;
            *repeat_count = n + 1;
            if ((s32)n >= *(s32 *)(s + 0x5c)) {
                want += 0x800;
                *repeat_count = 0;
            }
        }
    }

    type = *(u32 *)(s + 0x10);
    is_movie = (type == 5 || type == 7);
    pending = *(u32 *)(s + 0x180);
    if (pending != 0) {
        StreamChunk *chunk;
        u32 count;

        if (is_movie) {
            frame.header = (u32)(uintptr_t)frame.header_buf;
            if (*(u32 *)(s + 0x48) == 0) {
                frame.offset = 0;
            }
        }
        *(u32 *)(s + 0x68) += pending;
        if (pending + *(u32 *)(s + 0x60) > *(u32 *)(s + 0x14)) {
            u32 total = *(u32 *)(s + 0x68);
            frame.wrap = total - Shc_ModU32(*(u32 *)(s + 0x14), total);
        } else {
            frame.wrap = 0;
        }
        *(u32 *)(s + 0x60) = Shc_ModU32(*(u32 *)(s + 0x14), *(u32 *)(s + 0x68));
        if (is_movie) {
            frame.prev_start = 0;
            frame.prev_size = 0;
            count = *(u32 *)(s + 0x1a8);
        } else {
            count = *(u32 *)(s + 0x44);
        }
        chunk = (StreamChunk *)(uintptr_t)*(u32 *)(s + 0x38) + *(u32 *)(s + 0x48);
        frame.table_bytes = count * 12;

        for (; (u32)(uintptr_t)chunk <= *(u32 *)(s + 0x38) + frame.table_bytes; chunk++) {
            u32 margin;
            u32 start;
            u32 base;
            u32 ring;

            if (is_movie && chunk->start == 0 && chunk->size == 0) {
                const u32 *header;

                if (frame.prev_start != 0 && frame.prev_size != 0) {
                    frame.offset = frame.prev_start + frame.prev_size + (frame.prev_size & 1) + 4;
                }
                if (*(u32 *)(s + 0x1a8) == *(u32 *)(s + 0x44)) {
                    *(u32 *)(s + 0x1a8) = *(u32 *)(s + 0x44);
                    *(u32 *)(s + 0x48) += 1;
                    return 0;
                }
                do {
                    u32 at = frame.offset + *(u32 *)(s + 0x20);
                    u32 pos;
                    if (frame.wrap != 0 && at >= frame.wrap) {
                        ring = *(u32 *)(s + 0x14);
                        pos = Shc_ModU32(ring, at) + *(u32 *)(s + 0x1c) + ring;
                    } else {
                        pos = Shc_ModU32(*(u32 *)(s + 0x14), at) + *(u32 *)(s + 0x1c);
                    }
                    frame.pos = pos;
                    Sdk_MemCpyDuck((void *)(uintptr_t)frame.header, (const void *)(uintptr_t)(pos - 4), 0x10);
                    header = (const u32 *)(uintptr_t)frame.header;
                    if (header[2] == CHUNK_TAG_REC) {
                        if (*(u32 *)(s + 0x1a0) != 0) {
                            frame.offset = *(u32 *)(s + 0x1a4) + *(u32 *)(s + 0x194) + 8;
                            *(u32 *)(s + 0x1a0) = 0;
                        } else {
                            Sdk_MemCpyDuck(s + 0x190, header, 0x10);
                            *(u32 *)(s + 0x1a0) = 1;
                            *(u32 *)(s + 0x1a4) = frame.offset;
                            frame.offset += 0xc;
                        }
                        *(u32 *)(s + 0x1ac) = header[2];
                    } else if (is_digit(header[0] & 0xff)) {
                        u32 tag;
                        chunk->size = header[1];
                        if (chunk->start == 0) {
                            chunk->start = frame.offset + 4;
                        }
                        if (chunk->size > *(u32 *)(s + 0x50)) {
                            *(u32 *)(s + 0x50) = chunk->size;
                        }
                        tag = header[0];
                        chunk->kind = (u8)(((tag & 0xff) - '0') * 10 + ((tag >> 8) & 0xff) - '0');
                        *(u32 *)(s + 0x1ac) = header[0];
                        *(u32 *)(s + 0x188) += chunk->size;
                        if (chunk->kind == frame.movie_kind) {
                            *(u32 *)(s + 0x18c) += 1;
                        }
                    } else {
                        chunk->size = header[1];
                        chunk->start = frame.offset + 4;
                        *(u32 *)(s + 0x1ac) = header[0];
                    }
                } while (*(u32 *)(s + 0x1ac) == CHUNK_TAG_REC);
                if (is_digit(*(u8 *)(s + 0x1ac))) {
                    *(u32 *)(s + 0x44) += 1;
                }
            }

            if (chunk->start + *(u32 *)(s + 0x20) > *(u32 *)(s + 0x68)) {
                break;
            }
            margin = is_movie ? 0x16u : 0u;
            if (chunk->start + *(u32 *)(s + 0x20) + chunk->size >= *(u32 *)(s + 0x68) - margin) {
                /* the chunk is not complete yet */
                start = chunk->start;
                base = *(u32 *)(s + 0x20);
                ring = *(u32 *)(s + 0x14);
                if (Shc_ModU32(ring, start + base) + chunk->size >= ring) {
                    ring = *(u32 *)(s + 0x14);
                    if (Shc_ModU32(ring, start + base) + *(u32 *)(s + 0x68) - start - base >= ring) {
                        *(u32 *)(s + 0x60) += *(u32 *)(s + 0x14);
                    }
                } else if (frame.wrap != 0 && start + base >= frame.wrap) {
                    u32 tail = *(u32 *)(s + 0x68) - start - base;
                    u32 dst;
                    ring = *(u32 *)(s + 0x14);
                    dst = *(u32 *)(s + 0x1c) + Shc_ModU32(ring, start + base);
                    Lib_MemCopy((void *)(uintptr_t)dst, (void *)(uintptr_t)(ring + dst), tail);
                }
                break;
            }
            if (is_movie) {
                if (!is_digit(*(u8 *)(s + 0x1ac))) {
                    frame.prev_start = chunk->start;
                    frame.prev_size = chunk->size;
                    chunk->size = 0;
                    chunk->start = 0;
                    chunk--;
                    continue;
                }
                if (chunk->kind == *LIB_MOVIE_FLAGS_WORD(movie)) {
                    stream_update_rate(s, movie, chunk);
                }
                chunk_mark_complete(s, &frame, chunk);
                frame.prev_start = chunk->start;
                frame.prev_size = chunk->size;
            } else {
                if (chunk->kind == *LIB_MOVIE_FLAGS_WORD(movie)) {
                    stream_update_rate(s, movie, chunk);
                }
                chunk_mark_complete(s, &frame, chunk);
            }
        }

        if (*(s32 *)(s + 0x48) >= *(s32 *)(s + 0x44)) {
            if (is_movie) {
                if (is_digit(*(u8 *)(s + 0x1ac))) {
                    return 0;
                }
            } else {
                if (type != 1) {
                    return 0;
                }
                frame.movie_kind = (u32)(uintptr_t)movie;
                Gd_StreamSeek((void *)(uintptr_t)*(u32 *)(movie + 0x6c), (*(u32 *)(movie + 0xc4) + *(u32 *)(uintptr_t)*(u32 *)(s + 0x38)) & ~0x7ffu, 0);
                *(u32 *)(s + 0x17c) = 1;
                return 0;
            }
        }
    }

    if (is_movie) {
        if (*(u32 *)(s + 0x18c) != 0) {
            *(u32 *)(s + 0x54) = (Shc_DivU32(*(u32 *)(s + 0x18c), *(u32 *)(s + 0x188)) + 0x7ff) & ~0x7ffu;
        }
        *(u32 *)(s + 0x58) = *(u32 *)(s + 0x54);
    }

    room = *(u32 *)(s + 0x14) - *(u32 *)(s + 0x68) + *(u32 *)(s + 0x64);
    if (*(u32 *)(s + 0x60) + room > *(u32 *)(s + 0x18)) {
        room = *(u32 *)(s + 0x18) - *(u32 *)(s + 0x60);
    }
    if ((s32)room > want) {
        size = want;
    } else {
        size = (s32)(room & ~0x7ffu);
    }
    if (size > want) {
        size = want;
    }
    if (size > 0) {
        u32 stream_local;
        if ((u32)size + *(u32 *)(s + 0x60) > *(u32 *)(s + 0x18)) {
            return 0xffffff9du;
        }
        if (type == 6 || type == 7) {
            Lib_MovieDrainStream((void *)(uintptr_t)*(u32 *)(movie + 0x6c), 1);
        }
        stream_local = *(u32 *)(movie + 0x6c);
        result = Lib_MovieReadStream((void *)(uintptr_t)stream_local, (void *)(uintptr_t)(*(u32 *)(s + 0x1c) + *(u32 *)(s + 0x60)), size);
        if (result < 0) {
            return (u32)result;
        }
        size = result;
    }
    *(u32 *)(s + 0x180) = (u32)size;
    return (u32)size;
}
