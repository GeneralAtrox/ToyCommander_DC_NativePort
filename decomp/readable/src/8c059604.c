#include "game.h"

/* Moves the popup next to the rect of the file list's item 0x7000000d, offset 3 units left and 3 units below it. */
void FileDlg_PlacePopup(FileDialog *dlg)
{
    f32 itemLeft = 0.0f;
    f32 itemTop = 0.0f;
    f32 itemRight = 0.0f;
    f32 itemBottom = 0.0f;
    f32 x;
    f32 y;

    if (dlg->list == NULL) {
        return;
    }

    Lib_WindowGetItemRectById(dlg->window, 0x7000000d, &itemLeft, &itemTop, &itemRight, &itemBottom);
    x = itemLeft - 3.0f;
    y = itemBottom + 3.0f;
    Lib_WindowMoveTo(dlg->popup, x, y);
}
