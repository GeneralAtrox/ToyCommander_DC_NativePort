#include "game.h"

/* Runs the movie step table. Each step takes a word pair from the stream, calls the handler that the table entry
 * and the selector word pick (the state block is its first argument), and stores the pair back. */
void fn_8c09f2ac(s32 param_1, u32 param_2, s32 param_3, s32 param_4)
{
    u8 *state = (u8 *)(uintptr_t)((u32)param_1 + g_movieStepPoolOffsets[3]);
    u32 *cursor_slot = (u32 *)(uintptr_t)param_2;
    u32 *stream = (u32 *)(uintptr_t)*cursor_slot;
    s32 step_count = *(s32 *)(state - 4);
    s32 *step_index = (s32 *)(state + 0x14);
    u32 stride = (u32)param_3 << 2;
    u32 handler_arg = (u32)param_4 << 2;
    u32 selector_ptr = *(u32 *)(state + g_movieStepPoolOffsets[1]);
    u32 pair_first = 0u;
    u32 pair_second = 0u;
    u32 offset_a = sh4_r(13);
    u32 offset_b = sh4_r(14);

    *step_index = 0;
    for (;;) {
        u32 *pair = stream;
        u32 *table_entry = (u32 *)(state + g_movieStepPoolOffsets[0] + (u32)*step_index * 4u);
        u32 handler_table;
        u32 selector_offset;
        u32 handler;

        pair_first = pair[0];
        pair_second = pair[1];
        stream += 2;

        handler_table = *table_entry;
        selector_offset = (u32)*(u16 *)(uintptr_t)selector_ptr >> 1;
        *(u32 *)(state + 0x4) = selector_ptr;
        *(u32 *)(state + 0x8) = handler_table;
        handler = *(u32 *)(uintptr_t)(handler_table + selector_offset);
        *(u32 *)(state + 0x18) = *(u32 *)(state + 0x1c);

        sh4_set_r(11, pair_second);
        sh4_set_r(12, pair_first);
        sh4_set_r(13, offset_a);
        sh4_set_r(14, offset_b);
        ((void (*)(u32, u32, u32, u32))(uintptr_t)handler)((u32)(uintptr_t)state,
                                                          (u32)(uintptr_t)table_entry,
                                                          handler,
                                                          handler_arg);

        pair[0] = pair_first;
        pair[1] = pair_second;
        offset_b += stride;
        offset_a += stride;

        *step_index = *step_index + 1;
        if (*step_index >= step_count) {
            break;
        }
    }

    *cursor_slot = (u32)(uintptr_t)stream;
    sh4_set_r(11, pair_second);
    sh4_set_r(12, pair_first);
    sh4_set_r(13, offset_a);
    sh4_set_r(14, offset_b);
}
