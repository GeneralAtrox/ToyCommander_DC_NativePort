#include "game.h"

/* Runs the movie step table. Each step passes a pair of running words to the handler that its table entry and
 * selector pick, and stores the words the handler leaves back into the pair. The step offsets come from the
 * patched pool at run time. */
void Lib_MovieRunSteps(LibMoviePlayer *player, void *cursor_slot, s32 stride_words, s32 arg_words)
{
    s32 param_1 = (s32)(uintptr_t)player;
    u32 param_2 = (u32)(uintptr_t)cursor_slot;
    u8 *state = (u8 *)(uintptr_t)(u32)param_1 + g_movieStepPoolOffsets[3];
    u32 *cursor_slot_local = (u32 *)(uintptr_t)param_2;
    u32 *cursor = (u32 *)(uintptr_t)*cursor_slot_local;
    u32 stride = (u32)stride_words << 2;
    u32 arg = (u32)arg_words << 2;
    s32 step_count = *(s32 *)(state - 4);
    u32 selector_addr = *(u32 *)(state + g_movieStepPoolOffsets[1]);
    u32 *table = (u32 *)(state + g_movieStepPoolOffsets[0]);
    u32 *pair;
    u32 *entry;
    u32 entry_value;
    u32 selector;
    u32 handler;
    u32 index = 0;
    u32 running_first = 0;
    u32 running_second = 0;
    u32 out_a = sh4_r(14);
    u32 out_b = sh4_r(13);

    *(u32 *)(state + 0x14) = index;
    do {
        entry = table + index;
        entry_value = *entry;
        pair = cursor;
        running_first = pair[0];
        running_second = pair[1];
        cursor += 2;

        selector = (u32)(s32)*(s16 *)(uintptr_t)selector_addr >> 1;
        *(u32 *)(state + 0x4) = selector_addr;
        *(u32 *)(state + 0x8) = entry_value;
        handler = *(u32 *)(uintptr_t)(entry_value + selector);
        *(u32 *)(state + 0x18) = *(u32 *)(state + 0x1c);

        sh4_set_r(11, running_second);
        sh4_set_r(12, running_first);
        sh4_set_r(13, out_b);
        sh4_set_r(14, out_a);
        ((void (*)(u32, u32, u32, u32))(uintptr_t)handler)((u32)(uintptr_t)state, (u32)(uintptr_t)entry, handler, arg);

        running_first = sh4_r(12);
        running_second = sh4_r(11);
        out_a = sh4_r(14) + stride;
        out_b = sh4_r(13) + stride;
        pair[1] = running_second;
        pair[0] = running_first;

        index = *(u32 *)(state + 0x14) + 1;
        *(u32 *)(state + 0x14) = index;
    } while ((s32)index < step_count);

    *cursor_slot_local = (u32)(uintptr_t)cursor;
    sh4_set_r(11, running_second);
    sh4_set_r(12, running_first);
    sh4_set_r(13, out_b);
    sh4_set_r(14, out_a);
}
