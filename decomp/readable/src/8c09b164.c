#include "game.h"

/* Writes one value per row into the object's u32 grid (word 0x1080), starting at index param_2 and stepping by
 * the row stride (byte 0x59, plus one), for the row count at word 0x2a0. Rows that are not a multiple of
 * param_r7 get one value, multiples of param_r7 but not of param_s1 another, the rest a value chosen by
 * param_3 and param_4; all three come from constant tables after g_hugeVal. */
void Shc_FillRowPattern(void *object, u32 start_index, u32 column, u32 table_row, u32 minor_period, u32 major_period)
{
    s32 param_1 = (s32)(uintptr_t)object;
    s32 param_3 = column;
    s32 param_4 = minor_period;
    u8 *obj = (u8 *)(uintptr_t)(u32)param_1;
    u32 index = start_index;
    const u32 *tables = (const u32 *)((const u8 *)g_hugeVal + 0x494);
    u32 plain_value = tables[param_4 * 4 + param_3];
    u32 minor_value = tables[0x10 + param_3];
    u32 major_value = tables[0x14 + param_3];
    u32 row;

    for (row = 0; row < *(u32 *)(obj + 0x2a0); row++) {
        u32 *grid;
        u32 value;

        if (Shc_ModU32(table_row, row) != 0) {
            value = major_value;
        } else if (Shc_ModU32(major_period, row) != 0) {
            value = minor_value;
        } else {
            value = plain_value;
        }
        grid = *(u32 **)(obj + 0x1080);
        grid[index] = value;
        index += (u32)obj[0x59] + 1u;
    }
}
