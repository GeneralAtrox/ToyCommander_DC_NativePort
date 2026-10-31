#include "game.h"

/* GameWorld words that game.h does not name: byte offsets from the world. */
static u32 world_u32(const GameWorld *world, u32 offset)
{
    return *(const u32 *)((const u8 *)world + offset);
}

static s32 world_s16(const GameWorld *world, u32 offset)
{
    return *(const s16 *)((const u8 *)world + offset);
}

static u8 world_u8(const GameWorld *world, u32 offset)
{
    return *((const u8 *)world + offset);
}

static void world_set_u32(GameWorld *world, u32 offset, u32 value)
{
    *(u32 *)((u8 *)world + offset) = value;
}

/* SH-4 shad: a positive count shifts left, a negative one shifts arithmetically right. */
static u32 shift_dyn(u32 value, u32 count)
{
    u32 amount = count & 0x1fu;

    if ((s32)count >= 0) {
        return value << amount;
    }
    if (amount == 0u) {
        return ((s32)value < 0) ? 0xffffffffu : 0u;
    }
    return (u32)(((s32)value) >> (32u - amount));
}

/* Builds the span table of one movie frame: clears the strip buffer for each pass, then for each row writes
 * the span records of its group rows from the two control streams. */
void Lib_MovieBuildSpans(void *world, s32 row_count, s32 group_row_count, s32 group_span_words, s32 group_count, s32 pass_rows, s32 base_offset, u32 shift_left_count, s32 shift_right_count, s32 list_advance_words)
{
    s32 param_1 = (s32)(uintptr_t)world;
    GameWorld *world_local = (GameWorld *)(uintptr_t)(u32)param_1;
    /* The stack words this function keeps: [0] is the half span count, [2] the strip cursor. The cursor's
     * address goes to Lib_MovieRunSteps, which reads and advances it. */
    u32 cursor_block[15];
    u32 *cursor = &cursor_block[2];
    u32 *half_words = &cursor_block[0];
    s32 rows_left = row_count;
    s32 group_rows = group_row_count;
    u32 rows_total;
    u32 strip_base;
    u32 total_words;
    u32 shifted;
    u32 list_mark;
    u32 list_head;
    u32 clear_index;
    u32 index;
    u32 step_x;
    u32 last_x;
    u32 row_back;
    u8 *out;
    u8 *out_end;
    s32 span_count;
    s32 dy;
    s32 first_index;
    s32 second_index;
    s32 ctl_a;
    s32 ctl_b;
    s32 selector;
    s32 pass;
    s32 row;
    s32 group_row;
    s32 col;
    const s8 *index_stream;
    const s8 *ctl_stream;

    index_stream = (const s8 *)(uintptr_t)sh4_r(9);
    ctl_stream = (const s8 *)(uintptr_t)sh4_r(10);
    list_mark = sh4_r(13);
    list_head = sh4_r(14);

    rows_total = world_u32(world_local, 0x2b0u);
    Fpu_SetTransferSize();
    strip_base = world_u32(world_local, 0x1088u);

    for (pass = 0; pass < group_count; pass++) {
        if (rows_left < group_rows) {
            group_rows = rows_left;
            group_span_words = (s32)((u32)rows_left * world_u32(world_local, 0x2a0u) * world_u32(world_local, 0x2b0u));
        }
        rows_left -= group_rows;

        /* Clear the strip buffer from its end down to strip_base, eight words per step. */
        *cursor = strip_base + ((world_u32(world_local, 0x2a0u) * (u32)group_rows) << 3);
        do {
            for (clear_index = 0u; clear_index < 8u; clear_index++) {
                *cursor -= 4u;
                *(u32 *)(uintptr_t)*cursor = 0u;
            }
        } while (*cursor != strip_base);

        for (row = 0; row < pass_rows; row++) {
            *cursor = strip_base;
            for (group_row = 0; group_row < group_rows; group_row++) {
                span_count = world_s16(world_local, 0x54u);
                out = (u8 *)(uintptr_t)world_u32(world_local, 0x105cu);
                out_end = out + ((u32)span_count << 3);
                last_x = 0xffffffffu;
                if (world_u32(world_local, 0x1098u) == (u32)row) {
                    span_count = (s32)(Shc_DivU32(world_u32(world_local, 0x2a0u), (u32)world_s16(world_local, 0x14u))
                                       - (u32)world_s16(world_local, 0x54u) * (u32)row);
                }

                for (col = 0; col < span_count; col++) {
                    ctl_a = *ctl_stream;
                    ctl_stream++;
                    step_x = (u32)(ctl_a >> 1) << 3;
                    if ((ctl_a & 1) != 0) {
                        selector = *index_stream;
                        index_stream++;
                        ctl_stream = (const s8 *)(uintptr_t)(world_u32(world_local, 0x2a4u) + ((u32)selector << 3));
                    }

                    dy = *ctl_stream >> 1;
                    ctl_b = *ctl_stream;
                    ctl_stream++;
                    if ((ctl_b & 1) != 0) {
                        selector = *index_stream;
                        index_stream++;
                        ctl_stream = (const s8 *)(uintptr_t)(world_u32(world_local, 0x2a4u) + ((u32)selector << 3));
                    }

                    if (dy == 0 && step_x == last_x && out[2] < 0xf0) {
                        /* Same step as the record before: extend that record's count. */
                        out -= 8;
                        out[2] = (u8)(out[2] + (world_u32(world_local, 0x2a0u) >> 2));
                    } else {
                        *(u16 *)out = (u16)step_x;
                        out[2] = (u8)(world_u32(world_local, 0x2a0u) >> 2);
                        last_x = step_x;
                        if (dy != 0) {
                            sh4_set_r(9, (u32)(uintptr_t)index_stream);
                            sh4_set_r(10, (u32)(uintptr_t)ctl_stream);
                            first_index = Lib_MovieDecodeValue((void *)(uintptr_t)((s32)param_1));
                            sh4_set_r(9, (u32)(uintptr_t)index_stream);
                            sh4_set_r(10, (u32)(uintptr_t)ctl_stream);
                            second_index = Lib_MovieDecodeValue((void *)(uintptr_t)((s32)param_1));
                            index = (u32)second_index - 1u;
                            if (dy == 2) {
                                index = index + 1u + world_u32(world_local, 0x1084u);
                            }
                            *(u16 *)out = (u16)(*(u16 *)out | 1u);
                            *(u32 *)(out + 4) = (world_u32(world_local, 0x2b0u) * index + (u32)(first_index >> 1)) << 2;
                        }
                    }
                    out += 8;
                }

                while (out != out_end) {
                    *(u16 *)out = (u16)(world_u8(world_local, 0x59u) << 3);
                    out += 8;
                }

                total_words = (u32)span_count * world_u32(world_local, 0x2a0u);
                shifted = shift_dyn(total_words, 0u - (u32)shift_right_count);
                shifted = shift_dyn(shifted, shift_left_count);
                *half_words = (u32)(((s32)total_words) >> 1);

                sh4_set_r(13, list_mark);
                sh4_set_r(14, list_head);
                Lib_MovieRunSteps((LibMoviePlayer *)(uintptr_t)param_1, (void *)cursor, (s32)(rows_total - *half_words), (s32)((u32)base_offset - shifted));
            }

            row_back = ((u32)group_span_words - *half_words) << 2;
            list_head -= row_back;
            list_mark -= row_back;
            world_set_u32(world_local, 0x1058u, list_head);
        }

        list_head += (u32)list_advance_words << 2;
        world_set_u32(world_local, 0x1058u, list_head);
        list_mark += (u32)list_advance_words << 2;
    }

    Fpu_SetTransferSize();
    sh4_set_r(9, (u32)(uintptr_t)index_stream);
    sh4_set_r(10, (u32)(uintptr_t)ctl_stream);
    sh4_set_r(13, list_mark);
    sh4_set_r(14, list_head);
}
