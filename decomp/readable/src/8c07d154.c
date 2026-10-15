#include "game.h"

/* Minimizes a window to a small title item: the client item's text (or "Untitled") and a close icon, sized to one
 * grid cell. Returns 1 when done; 0 when the window has no close box or an allocation fails. */
u32 Lib_WindowMinimize(LibWindow *window)
{
    LibWinItem *closeItem;
    LibWinItem *clientItem;
    LibWinItem *captionItem;
    char *title;
    LibWinItem *oldItems;
    LibWinItem *newItems;
    s32 oldItemCount;
    s32 savedLimits[4];
    u32 style;
    u32 titleColor;
    u32 focusColor;
    f32 *savedRect;
    f32 oldRight;
    f32 scale;
    f32 x;
    f32 y;
    u32 i;

    if (window == NULL) {
        return 0;
    }
    if ((window->style & LIB_WINDOW_STYLE_CLOSE_BOX) == 0) {
        return 0;
    }
    closeItem = Lib_WindowFindItem(window, LIB_WINDOW_ID_CLOSE);
    if (closeItem == NULL) {
        return 0;
    }
    title = (char *)Mem_AllocAligned(11);
    if (title == NULL) {
        return 0;
    }
    clientItem = Lib_WindowFindItem(window, LIB_WINDOW_ID_CLIENT);
    oldItemCount = window->item_count;
    oldItems = window->items;
    newItems = (LibWinItem *)Mem_AllocAligned(0xdc8);
    if (newItems == NULL) {
        return 0;
    }
    window->items = newItems;
    style = window->style;
    window->item_count = 0;

    if (clientItem == NULL) {
        title[0] = 'U';
        title[1] = 'n';
        title[2] = 't';
        title[3] = 'i';
        title[4] = 't';
        title[5] = 'l';
        title[6] = 'e';
        title[7] = 'd';
        titleColor = 0xffcfcf27u;
    } else {
        if (clientItem->data != NULL) {
            strncpy(title, (const char *)clientItem->data, 8);
        }
        titleColor = clientItem->color;
    }
    title[8] = '.';
    title[9] = '.';
    title[10] = '\0';

    window->style = 0;
    focusColor = window->color;
    Lib_WindowAddTextItem(window, LIB_WINDOW_ID_CLIENT, 0, 0, 6, 1, 0x20020240u, title, titleColor, focusColor);

    g_texImageInMemory = 1;
    Lib_WindowAddTextItem(window, 0x70000004u, 6, 0, 1, 1, 0x00040000u, (const char *)g_libCloseIconPvr,
                          titleColor, 0xffffff57u);
    g_texImageInMemory = 0;

    oldRight = window->rect[2];
    captionItem = Lib_WindowFindItem(window, LIB_WINDOW_ID_CLIENT);
    if (captionItem != NULL) {
        captionItem->texture = oldItems;
        captionItem->mask = (u32)oldItemCount;
        captionItem->extra = style & LIB_WINDOW_STYLE_SKIN;
        style = style & ~LIB_WINDOW_STYLE_SKIN;

        /* the saved rectangle: rect[4], then cols and rows (LibWinItemSavedRect words not declared) */
        savedRect = (f32 *)Mem_AllocAligned(0x18);
        if (savedRect != NULL) {
            for (i = 0; i < 4; i++) {
                savedRect[i] = window->rect[i];
            }
            *(s32 *)((u8 *)savedRect + 0x10) = window->cols;
            *(s32 *)((u8 *)savedRect + 0x14) = window->rows;
            captionItem->target = savedRect;
        }
    }

    /* size limits: the most cells the screen holds at the cell size (two glyphs) */
    scale = (f32)LIB_WINDOW_CELL_SCALE;
    for (i = 0; i < 4; i++) {
        savedLimits[i] = window->size_limits[i];
        window->size_limits[i] = 0;
    }
    window->size_limits[2] = (s32)sh4_ftrc(g_screenWidth / (g_defaultFont.glyph_w * scale));
    window->size_limits[3] = (s32)sh4_ftrc(g_screenHeight / (g_defaultFont.glyph_h * scale));

    Lib_WindowResize(window, 7, 1, 0);

    y = window->rect[1];
    x = (oldRight - window->rect[2]) + window->rect[0];
    Lib_WindowMoveTo(window, x, y);

    window->style = (style & ~LIB_WINDOW_STYLE_CLOSE_BOX) | LIB_WINDOW_STYLE_CLIENT;
    for (i = 0; i < 4; i++) {
        window->size_limits[i] = savedLimits[i];
    }

    g_fileDlgPreviewIndex = -1;
    g_libCaptureWindow = NULL;
    window->pressed_index = -1;
    g_libWindowsDirty = 1;
    return 1;
}
