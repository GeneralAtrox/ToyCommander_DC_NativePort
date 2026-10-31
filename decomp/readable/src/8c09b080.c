#include "game.h"

/* Fills one column of an object's cell table: for each of its count rows, the cell gets a marker when the row is
 * a multiple of period, else a colour from the level table (row a multiple of level_period) or the default one.
 * Also lowers the object's minimum level / minimum period to these values. */
void Gfx_FillCellColumn(void *object, u32 cell, s32 column, s32 level, s32 level_period, u32 period)
{
    s32 param_1 = (s32)(uintptr_t)object;
    u32 param_r7 = level;
    s32 param_5 = period;
    u8 *obj = (u8 *)(uintptr_t)(u32)param_1;
    s32 level_local = level_period;
    s32 level_period_local = param_5;
    u32 period_local = param_r7;
    s32 column_offset = column * 4; /* kept in the frame by the original */
    const u32 *level_colors = (const u32 *)((const u8 *)g_hugeVal + 0x444);
    const u32 *alt_colors = (const u32 *)((const u8 *)g_hugeVal + 0x484);
    u32 *count = (u32 *)(obj + 0x2a0);
    s32 *min_level = (s32 *)(obj + 0x1090);
    s32 *min_period = (s32 *)(obj + 0x1094);
    /* The marker is the address of one of two literal words (both 0x84725741) placed before g_hugeVal, the first
     * one for an 8-row object. */
    u32 marker = (u32)(uintptr_t)g_hugeVal - (*count == 8 ? 0x6a1cu : 0x69ccu);
    u32 level_color;
    u32 alt_color;
    u32 row;

    (void)column_offset;

    if (level_local < *min_level) {
        *min_level = level_local;
    }
    if (level_period_local < *min_period) {
        *min_period = level_period_local;
    }

    level_color = level_colors[level_local * 4 + column];
    alt_color = alt_colors[column];

    for (row = 0; row < *count; row++) {
        u32 *cells = *(u32 **)(obj + 0x1080);

        if (Shc_ModU32(period_local, row) != 0) {
            cells[cell] = marker;
        } else if (Shc_ModU32((u32)level_period_local, row) != 0) {
            cells[cell] = alt_color;
        } else {
            cells[cell] = level_color;
        }
        cell += (u32)obj[0x59] + 1;
    }
}
