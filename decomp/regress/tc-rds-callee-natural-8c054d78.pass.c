#include "game.h"

/* Draws the cursor sprite at its position when the menu is up and not busy. Lib_SpriteDrawAt's raw signature is
 * (u32 param_1, u32 param_2, u32 param_3, u32 param_r4); the callee record compares fr4, fr5, fr6 and r4, so the
 * three u32 are the floats in fr4..fr6 (readable_abi.name_storage) and the natural prototype fits by storage. */
void fn_8c054d78(void)
{
    if (g_menu_up == 0) {
        return;
    }
    if (g_menu_busy != 0) {
        return;
    }
    Lib_SpriteDrawAt(&g_cursor_sprite, g_cursor_x, g_cursor_y, 0.99999988f);
}
