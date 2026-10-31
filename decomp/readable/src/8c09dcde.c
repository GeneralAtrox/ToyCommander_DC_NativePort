#include "game.h"

/* Sets up the block layout of a decoder state (row and column counts, the line buffers at 0x104c..0x1058)
 * and runs the block loop Lib_MovieBuildSpans over it. */
void Lib_MovieSetupBlockLayout(void *state)
{
    s32 param_1 = (s32)(uintptr_t)state;
    u8 *state_local = (u8 *)(uintptr_t)(u32)param_1;
    u32 block_size = *(u32 *)(state_local + 0x2a0);
    u32 components = *(u32 *)(state_local + 0x2b0);
    u32 v_factor = (u32)*(s16 *)(state_local + 0x56);
    u32 line_stride = v_factor * (block_size * components);
    u32 height = (u32)*(s16 *)(state_local + 0x16);
    s32 width;
    u32 start;
    u32 row_count;
    u32 width_blocks;
    u32 h_factor;
    u32 buffer;
    u32 line_end;
    u32 h_span;
    u32 v_span;
    u32 col_count;
    u32 row_blocks;

    row_count = Shc_DivU32(block_size, height);

    width = *(s16 *)(state_local + 0x14);
    start = line_stride - (u32)(width / 2);

    width_blocks = Shc_DivU32(*(u32 *)(state_local + 0x2a0), (u32)width);
    h_factor = (u32)*(s16 *)(state_local + 0x54);
    *(u32 *)(state_local + 0x1098) = Shc_DivU32(h_factor, width_blocks);

    buffer = *(u32 *)(state_local + 0x104c);
    line_end = (*(u32 *)(state_local + 0x2b0) << 2) + buffer;
    *(u32 *)(state_local + 0x1050) = line_end;
    *(u32 *)(state_local + 0x1058) = line_end;
    sh4_set_r(14, *(u32 *)(state_local + 0x1050));
    sh4_set_r(13, *(u32 *)(state_local + 0x104c));
    sh4_set_r(10, *(u32 *)(state_local + 0x1048));
    sh4_set_r(9, *(u32 *)(state_local + 0x1044));

    h_factor = (u32)*(s16 *)(state_local + 0x54);
    h_span = h_factor * *(u32 *)(state_local + 0x2a0);
    col_count = Shc_DivU32(h_span, h_span + (u32)width - 1u);

    block_size = *(u32 *)(state_local + 0x2a0);
    v_factor = (u32)*(s16 *)(state_local + 0x56);
    v_span = v_factor * block_size;
    row_blocks = Shc_DivU32(v_span, v_span + height - 1u);

    sh4_set_r(8, (u32)(uintptr_t)(state_local + 0x744));
    sh4_set_r(9, *(u32 *)(state_local + 0x1044));
    sh4_set_r(10, *(u32 *)(state_local + 0x1048));
    sh4_set_r(13, buffer);
    sh4_set_r(14, line_end);
    Lib_MovieBuildSpans((void *)(uintptr_t)param_1, (s32)row_count, (s32)v_factor, (s32)line_stride, (s32)row_blocks, (s32)col_count, 0, 0u, 1, (s32)start);
}
