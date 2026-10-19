#include "game.h"

/* Decodes up to count packed sound samples from the movie sound stream into the left and right sample buffers,
 * one block at a time (a 0x10-byte block header followed by the packed data). Returns the samples decoded:
 * fewer than count when the stream ends. */
s32 Sdk_MovieSndDecodePacked(void *source, void *left, void *right, s32 count)
{
    u8 *stream = (u8 *)source;
    u8 **data = (u8 **)stream;                     /* 0x00: read pointer */
    s32 *position = (s32 *)(stream + 0x4);         /* 0x04: bytes consumed */
    s32 *end = (s32 *)(stream + 0x8);              /* 0x08: stream size */
    u32 *block_samples = (u32 *)(stream + 0x20);
    u32 *block_done = (u32 *)(stream + 0x2c);      /* nonzero: the next block header comes next */
    u32 *block_pos = (u32 *)(stream + 0x30);       /* samples of the block already decoded */
    u16 *decode_state = (u16 *)(stream + 0x34);
    s16 *left_out = (s16 *)left;
    s16 *right_out = (s16 *)right;
    s32 remaining = count;
    u32 header[3] = { 0, 0, 0 };

    for (;;) {
        u32 start;
        u32 avail;
        s32 chunk;
        u8 *block_data;

        if (*block_done != 0) {
            u8 *fields = (u8 *)header;
            u16 first;
            u16 second;

            *position += 0x10;
            if (*position > *end) {
                return count - remaining;
            }
            Sdk_MemCpyDuck(header, *data + 6, 0xc);
            first = *(u16 *)(fields + 4);
            *(u16 *)(stream + 0x38) = first;
            *(u16 *)(stream + 0x24) = first;
            second = *(u16 *)(fields + 6);
            *(u16 *)(stream + 0x3c) = second;
            *(u16 *)(stream + 0x3a) = second;
            *(u16 *)(stream + 0x26) = second;
            *(u16 *)(stream + 0x28) = fields[8];
            *(u16 *)(stream + 0x2a) = fields[9];
            *block_samples = header[0];
            *data += 0x10;
            *decode_state = 1;
            *block_done = 0;
            *block_pos = 0;
        }

        start = *block_pos;
        avail = *block_samples - start;
        if (remaining >= (s32)(s16)avail) {
            *block_done = 1;
        } else {
            avail = (u32)remaining;
        }
        chunk = (s32)(s16)avail;
        *block_pos += (u32)chunk;
        block_data = *data;
        remaining -= chunk;

        *decode_state = (u16)fn_8c09acc4(chunk, (u32)(uintptr_t)block_data, (u32)(uintptr_t)left_out,
                                         (u32)(uintptr_t)right_out, (u32)(uintptr_t)(stream + 0x24),
                                         (u32)(uintptr_t)(stream + 0x28), (u32)(uintptr_t)(stream + 0x36),
                                         (s32)(s16)*decode_state, start, (u32)(uintptr_t)stream,
                                         (u32)(uintptr_t)(stream + 0x3a));
        left_out += chunk;
        right_out += chunk;

        *position += (s32)(*data - block_data);
        if (*block_done != 0) {
            *position += 1;
            *data += 1;
        }
        if (remaining <= 0) {
            return count;
        }
    }
}
