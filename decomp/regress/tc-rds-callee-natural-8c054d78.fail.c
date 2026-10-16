#include "game.h"

/* Control: x and y swapped. */
void fn_8c054d78(void)
{
    if (g_menu_up == 0) {
        return;
    }
    if (g_menu_busy != 0) {
        return;
    }
    Lib_SpriteDrawAt(&g_cursor_sprite, g_cursor_y, g_cursor_x, 0.99999988f);
}
