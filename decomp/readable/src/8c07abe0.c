#include "game.h"

/* Destroys a window: clears the globals that point at it, unlinks it, and frees what its items and key handlers
 * own. */
void Lib_WindowDestroy(LibWindow *window)
{
    LibWinItem *items;
    s32 item_count;
    s32 i;

    if (window == NULL) {
        return;
    }

    if (g_libDragWindow == window) {
        g_libDragWindow = NULL;
    }
    if (g_libResizeWindow == window) {
        g_libResizeWindow = NULL;
    }
    if (g_libActiveWindow == window) {
        g_libActiveWindow = NULL;
        g_libPressedItemId = LIB_WINDOW_HIT_OUTSIDE;
        g_libPressedItem = NULL;
        g_fileDlgPreviewIndex = -1;
        g_libCaptureWindow = NULL;
    }

    Lib_WindowUnlink(window);

    items = window->items;
    if (items != NULL) {
        item_count = window->item_count;
        for (i = 0; i < item_count; i++) {
            LibWinItem *item = &items[i];

            /* The texture is released even when it is NULL. */
            if ((item->style & LIB_ITEM_STYLE_TEXTURED) != 0) {
                Texture_Release((SpriteTexture *)item->texture);
            }
            if (item->type == LIB_ITEM_LISTBOX) {
                if (item->data != NULL) {
                    Mem_FreeAligned(item->data);
                    item->data = NULL;
                }
            } else if (item->type == LIB_ITEM_FIELD) {
                if (item->texture != NULL) {
                    Mem_FreeAligned(item->texture);
                    item->texture = NULL;
                }
            }
        }
        Mem_FreeAligned(window->items);
        window->items = NULL;
    }

    window->item_count = 0;
    if (window->key_handlers != NULL) {
        Mem_FreeAligned(window->key_handlers);
        window->key_handlers = NULL;
    }
    window->key_handler_count = 0;
}
