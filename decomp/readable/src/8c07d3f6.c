#include "game.h"

/* Puts a client window back from the state its client item saved: the frame rectangle and grid size, then lays
 * it out again. Returns 0 when the window is not a client window. */
u32 Lib_WindowRestore(LibWindow *window)
{
    LibWinItem *client;
    LibWinItemSavedRect *saved;
    void *texture;
    u32 childCount;
    u32 savedStyle;
    u32 style;
    f32 oldY;
    f32 x;
    f32 savedLeft;
    f32 savedRight;
    s32 cols;
    s32 rows;

    if (window == NULL) {
        return 0u;
    }

    if (window == g_libCaptureWindow) {
        g_fileDlgPreviewIndex = -1;
        g_libCaptureWindow = NULL;
    }
    window->style &= ~(u32)LIB_WINDOW_STYLE_CLOSED;
    g_libWindowsDirty = 1u;
    if ((window->style & LIB_WINDOW_STYLE_CLIENT) == 0u) {
        return 0u;
    }
    if (Lib_WindowFindItem(window, 0x70000004) == NULL) {
        return 0u;
    }

    client = Lib_WindowFindItem(window, LIB_WINDOW_ID_CLIENT);
    if (client->data != NULL) {
        Mem_FreeAligned(client->data);
        client->data = NULL;
    }

    texture = client->texture;
    childCount = client->mask;
    savedStyle = client->extra & LIB_WINDOW_STYLE_SKIN;
    saved = (LibWinItemSavedRect *)client->target;
    if (window->items != NULL) {
        Mem_FreeAligned(window->items);
    }

    oldY = window->rect[1];
    if (saved != NULL) {
        /* Saved rectangle: x0, y0, x1, y1 at 0x00..0x0c; cols and rows at 0x10 and 0x14. */
        savedLeft = *(f32 *)((u8 *)saved + 0x00);
        savedRight = *(f32 *)((u8 *)saved + 0x08);
        x = window->rect[2] - savedRight;
        x = x + savedLeft;
        window->rect[0] = savedLeft;
        window->rect[1] = *(f32 *)((u8 *)saved + 0x04);
        window->rect[2] = *(f32 *)((u8 *)saved + 0x08);
        window->rect[3] = *(f32 *)((u8 *)saved + 0x0c);
        cols = *(s32 *)((u8 *)saved + 0x10);
        rows = *(s32 *)((u8 *)saved + 0x14);
        Mem_FreeAligned(saved);
    } else {
        x = window->rect[0];
        cols = window->cols;
        rows = window->rows;
    }

    style = window->style;
    window->style = 0u;
    window->items = texture;
    window->item_count = (s32)childCount;

    Lib_WindowMoveTo(window, x, oldY);
    Lib_WindowResize(window, cols, rows, 1);

    window->style = (savedStyle | style) & ~(u32)LIB_WINDOW_STYLE_CLIENT;
    window->style |= LIB_WINDOW_STYLE_CLOSE_BOX;
    g_fileDlgPreviewIndex = -1;
    g_libCaptureWindow = NULL;
    window->pressed_index = -1;
    g_libWindowsDirty = 1u;
    return 1u;
}
