#include "game.h"

/* Swaps each pressed colour of a window item with its normal colour. */
void Lib_WinItemSwapColors(LibWinItem *item)
{
    u32 color;
    u32 color2;

    color = item->color;
    item->color = item->color_normal;
    item->color_normal = color;

    color2 = item->color2;
    item->color2 = item->color2_normal;
    item->color2_normal = color2;
}
