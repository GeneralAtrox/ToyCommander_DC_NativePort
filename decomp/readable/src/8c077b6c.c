#include "game.h"

/* Moves the mouse to the centre of the focused item, or of the window rectangle when no item has focus.
 * The centre is rounded to whole pixels: floor(c + 0.5). */
void Lib_WindowCenterMouse(LibWindow *window)
{
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    f32 centre_x;
    f32 centre_y;
    f32 mouse_x;
    f32 mouse_y;

    if (window->focus_id >= 0) {
        Lib_WindowGetItemRectById(window, window->focus_id, &x0, &y0, &x1, &y1);
        centre_x = (x0 + x1) * 0.5f;
        centre_y = (y0 + y1) * 0.5f;
    } else {
        centre_x = (window->rect[0] + window->rect[2]) * 0.5f;
        centre_y = (window->rect[1] + window->rect[3]) * 0.5f;
    }

    mouse_y = floorf(centre_y + 0.5f);
    mouse_x = floorf(centre_x + 0.5f);
    Mouse_SetPos(mouse_x, mouse_y);
}
