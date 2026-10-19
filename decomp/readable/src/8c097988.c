#include "game.h"

/* Movie sound PCM decoder state (no declared struct; layout from the code). */
typedef struct MovieSndPcmState {
    u32 src;            /* 0x00: guest address of the next input byte */
    s32 pos;            /* 0x04: bytes consumed */
    s32 end;            /* 0x08: end of the data */
    u32 unknown_0c[3];
    s32 header_step;    /* 0x18: header size in words */
    u32 unknown_1c;
    s32 block_len;      /* 0x20: samples per block */
    s16 left_sample;    /* 0x24 */
    s16 right_sample;   /* 0x26 */
    u16 left_index;     /* 0x28 */
    u16 right_index;    /* 0x2a */
    s32 need_header;    /* 0x2c: a block header comes next */
    s32 block_pos;      /* 0x30: samples done in this block */
    s16 nibble;         /* 0x34: mono nibble phase */
    u16 unknown_36;     /* 0x36 */
} MovieSndPcmState;

/* Reads the next input byte and advances the source. */
static u32 MovieSnd_NextByte(MovieSndPcmState *state)
{
    u32 addr = state->src;
    state->src = addr + 1;
    return *(u8 *)(uintptr_t)addr;
}

/*
 * Decodes count samples of ADPCM sound into left (and right, if not 0), reading block headers as they come.
 * Returns the number of samples decoded.
 */
u32 Sdk_MovieSndDecodePcm(void *source, void *left, void *right, u32 count)
{
    MovieSndPcmState *state = (MovieSndPcmState *)source;
    u16 *out_left = (u16 *)left;
    u16 *out_right = (u16 *)right;
    s32 remaining = (s32)count;

    for (;;) {
        s32 run;

        if (state->need_header != 0) {
            u32 high;

            state->pos += state->header_step << 2;
            if (state->pos > state->end) {
                return count - (u32)remaining;
            }
            state->left_sample = (s16)MovieSnd_NextByte(state);
            high = MovieSnd_NextByte(state);
            state->left_sample = (s16)((u16)state->left_sample | (high << 8));
            state->left_index = (u16)MovieSnd_NextByte(state);
            state->src++;
            *out_left++ = (u16)state->left_sample;
            if (out_right != NULL) {
                state->right_sample = (s16)MovieSnd_NextByte(state);
                high = MovieSnd_NextByte(state);
                state->right_sample = (s16)((u16)state->right_sample | (high << 8));
                state->right_index = (u16)MovieSnd_NextByte(state);
                state->src++;
                *out_right++ = (u16)state->right_sample;
            } else {
                state->nibble = 1;
            }
            remaining--;
            state->need_header = 0;
            state->block_pos = 1;
            if (remaining <= 0) {
                return count;
            }
        }

        run = state->block_len - state->block_pos;
        if (remaining >= run) {
            state->need_header = 1;
        } else {
            run = remaining;
            state->block_pos += remaining;
        }
        remaining -= run;

        if (out_right == NULL) {
            s32 nibble = state->nibble;
            u32 src = state->src;
            u32 next_src;

            state->pos += (nibble + run) / 2;
            next_src = src + (u32)((nibble + run) / 2);
            fn_8c09ae88(run, src, (u32)(uintptr_t)out_left, (u32)nibble,
                        (u32)(uintptr_t)&state->left_sample, (u32)(uintptr_t)&state->left_index,
                        (u32)(uintptr_t)&state->unknown_36);
            if ((run & 1) != 0) {
                state->nibble ^= 1;
            }
            out_left += run;
            state->src = next_src;
        } else {
            state->pos += run;
            fn_8c09af40(run, state->src, (u32)(uintptr_t)out_left, (u32)(uintptr_t)out_right,
                        (u32)(uintptr_t)&state->left_sample, (u32)(uintptr_t)&state->left_index);
            state->src += (u32)run;
            out_right += run;
            out_left += run;
        }

        if (remaining <= 0) {
            return count;
        }
    }
}
