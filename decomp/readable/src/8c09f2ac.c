#include "game.h"

/* A step handler: the state block, its handler table slot, the handler itself and the argument stride. */
typedef void (*StepHandler)(u32 state, u32 slot, u32 handler, u32 arg_stride);

/*
 * Runs one step per channel of the state block at param_1 + 0x2a4: each channel takes the next two words of
 * the stream *stream_out (passed to its handler in r12 and r11) and calls the handler its table holds for the
 * current selector. r13 and r14 advance by `stride` words per channel. *stream_out is left past the words used.
 */
void fn_8c09f2ac(s32 param_1, u32 param_2, s32 param_3, s32 param_4)
{
    u8 *base = (u8 *)(uintptr_t)(u32)param_1;
    u8 *state = base + 0x2a4;
    u32 *stream_out = (u32 *)(uintptr_t)param_2;
    u32 stride = (u32)param_3 << 2;
    u32 arg_stride = (u32)param_4 << 2;
    s32 count = *(s32 *)(base + 0x2a0);
    s32 *channel = (s32 *)(state + 0x14);
    u32 *tables = (u32 *)(state + 0xe1c);
    u32 *stream = (u32 *)(uintptr_t)*stream_out;
    u32 selector = *(u32 *)(state + 0xe18);
    u32 r13_value = sh4_r(13);
    u32 r14_value = sh4_r(14);
    u32 first = 0u;
    u32 second = 0u;
    s32 next;

    *channel = 0;
    next = 0;
    do {
        u32 *slot = &tables[next];
        u32 table = *slot;
        u32 offset = (u32)(s32)*(const s16 *)(uintptr_t)selector >> 1;
        u32 handler;

        first = stream[0];
        second = stream[1];
        stream += 2;
        *(u32 *)(state + 0x4) = selector;
        *(u32 *)(state + 0x8) = table;
        handler = *(u32 *)(uintptr_t)(table + offset);
        *(u32 *)(state + 0x18) = *(u32 *)(state + 0x1c);

        sh4_set_r(11, second);
        sh4_set_r(12, first);
        sh4_set_r(13, r13_value);
        sh4_set_r(14, r14_value);
        ((StepHandler)(uintptr_t)handler)((u32)(uintptr_t)state, (u32)(uintptr_t)slot, handler, arg_stride);

        stream[-1] = second;
        stream[-2] = first;
        r14_value += stride;
        r13_value += stride;
        next = *channel + 1;
        *channel = next;
    } while (next < count);

    *stream_out = (u32)(uintptr_t)stream;

    sh4_set_r(11, second);
    sh4_set_r(12, first);
    sh4_set_r(13, r13_value);
    sh4_set_r(14, r14_value);
}
