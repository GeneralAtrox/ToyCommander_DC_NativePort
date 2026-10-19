#include "game.h"

typedef void (*CellHandler)(s32 param_1, s32 param_2);

/* Sets column `column` of every row of the object's handler table to one of two
 * handlers, chosen by the low two mode bits (mode 2 selects fn_8c09cf44). */
void fn_8c09b040(s32 param_1, s32 param_2)
{
    u8 *object = (u8 *)(uintptr_t)param_1;
    u32 column = (u32)param_2;
    u16 mode = *(u16 *)(object + 0x1104);
    u32 *table;
    u32 stride;
    u32 row;
    CellHandler handler;

    handler = fn_8c09cf44;
    if ((mode & 3u) != 2u) {
        handler = fn_8c09cf04;
    }

    for (row = 0; row < *(u32 *)(object + 0x2a0); row++) {
        stride = (u32)*(u8 *)(object + 0x59) + 1u;
        table = *(u32 **)(object + 0x1080);
        table[stride * row + column] = (u32)(uintptr_t)handler;
    }
}
