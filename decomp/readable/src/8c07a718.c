#include "game.h"

/* How many windows already show this title: the number the new window's title gets (1 = none). */
static s32 Window_CountTitleUses(const char *title, u32 len)
{
    s32 count = 1;
    LibWindow *other = g_libWindowList;

    while (other != NULL) {
        LibWinItem *client = Lib_WindowFindClientItem(other, LIB_WINDOW_ID_CLIENT);

        /* The original passes (data, title, len) in this order. */
        if (client != NULL && Str_CompareNoCaseN((u32)(uintptr_t)client->data, title, (const char *)(uintptr_t)len) == 0) {
            const char *suffix = (const char *)client->data + len;

            if (suffix[0] == ' ' && suffix[1] == '(') {
                s32 number = atoi(suffix + 2);

                if (number > count) {
                    count = number;
                }
                count++;
            } else if (suffix[0] == '\0') {
                count++;
            }
        }
        other = other->next;
    }
    return count;
}

/* A title already in use gets " (n)" appended; returns the title itself when no suffix is needed. */
static const char *Window_NumberTitle(const char *title)
{
    u32 len = strlen(title);
    s32 count = Window_CountTitleUses(title, len);
    char *numbered;

    if (count <= 1) {
        return title;
    }
    numbered = (char *)Mem_AllocAligned(len + 8u);
    if (numbered == NULL) {
        return title;
    }
    sprintf(numbered, g_strWindowTitleCount, title, count);
    return numbered;
}

/* Loads the texture of every skin frame that does not have one yet. */
static void Window_LoadSkins(void)
{
    s32 i;

    for (i = 0; i < LIB_WINDOW_SKIN_COUNT; i++) {
        StripHead *head = &g_libWindowSkinHeads[i];

        if (head->texture != NULL || g_libWindowSkinLoaded[i] != 0) {
            continue;
        }
        g_libWindowSkinLoaded[i] = 1;
        if (StripHead_LoadTexture((const char *)g_libWindowSkinPvrs[i], head) != 0) {
            StripHead_Use(head, 3u, 0.0f, 0.0f);
        }
    }
}

/* Sets up a window of cols x rows cells: its item array, its title, close and grip items, and its place in
 * the window list. Returns 1, or 0 when an allocation failed. */
s32 Lib_WindowCreate(LibWindow *window, s32 cols, s32 rows, u32 style, const char *title, u32 color, u32 focusColor)
{
    u32 savedTexImageInMemory = g_texImageInMemory;
    const char *text = title;
    s32 itemCols = cols;
    s32 titleRow = 0;
    u32 hasItem6;

    g_texImageInMemory = 1;
    g_libWindowsDirty = 1;

    if ((style & LIB_WINDOW_STYLE_NUMBERED) != 0 && title != NULL && title[0] != '\0') {
        text = Window_NumberTitle(title);
    }

    window->pressed_index = -1;
    window->dragging = 0;
    window->item_count = 0;
    window->cols = cols;
    window->rows = rows;
    Lib_WindowPlace(window, 1.0f, 1.0f);

    window->color = color;
    window->items = (LibWinItem *)Mem_AllocAligned(0xdc8u);
    if (window->items == NULL) {
        g_texImageInMemory = savedTexImageInMemory;
        return 0;
    }

    window->next = NULL;
    if (g_libWindowList == NULL) {
        g_libWindowList = window;
        window->depth[0] = g_libWindowDepthBase;
    } else {
        LibWindow *last = g_libWindowList;

        while (last->next != NULL) {
            last = last->next;
        }
        last->next = window;
        window->depth[0] = last->depth[1] + g_libWindowDepthStep;
    }
    window->depth[1] = window->depth[0] + g_libWindowDepthStep;
    g_libWindowTop = window;

    window->style = 0u;
    if ((style & 0x400u) == 0) {
        window->state = LIB_WINDOW_STATE_VISIBLE;
    } else {
        window->state = 0u;
    }

    window->key_handler_count = 0;
    window->key_handlers = (LibWindowKeyHandler *)Mem_AllocAligned(8u);
    if (window->key_handlers == NULL) {
        g_texImageInMemory = savedTexImageInMemory;
        return 0;
    }

    window->move_fn = NULL;
    window->resize_fn = NULL;
    window->event_fn = NULL;
    window->unknown_80[0] = 0u;
    window->unknown_80[1] = 0u;
    window->focus_id = -1;
    window->unknown_80[2] = 0u;

    /* Skinned and gripped windows also get the 0x200 style bit. */
    if ((style & 0x20100u) != 0) {
        style |= 0x200u;
    }

    if ((style & LIB_WINDOW_STYLE_TITLE) != 0) {
        Lib_WindowAddTextItem(window, LIB_WINDOW_ID_TITLE, 0, 0, 1, 1, 0x10800000u, g_strWindowEmptyText,
                              focusColor, color);
    }

    if ((style & LIB_WINDOW_STYLE_GRIP) != 0) {
        Lib_WindowAddTextItem(window, LIB_WINDOW_ID_GRIP, cols - 1, rows - 1, 1, 1, 0x61200u,
                              (const char *)g_libGripIconPvr, 0xff7b7bdbu, 0xffffff57u);
    }

    hasItem6 = style & 0x200u;
    if (hasItem6 != 0) {
        itemCols--;
    }

    if ((style & LIB_WINDOW_STYLE_NUMBERED) != 0 && itemCols > 1) {
        if ((style & LIB_WINDOW_STYLE_TITLE) != 0) {
            itemCols--;
            titleRow = 1;
        }
        if ((style & LIB_WINDOW_STYLE_CLOSE_BOX) != 0) {
            itemCols--;
        }
        Lib_WindowAddTextItem(window, LIB_WINDOW_ID_CLIENT, titleRow, 0, itemCols, 1, 0x20020240u, text,
                              focusColor, (focusColor == 0xffcfcf27u) ? 0xff000000u : color);
    }

    if (hasItem6 != 0) {
        Lib_WindowAddTextItem(window, LIB_WINDOW_ID_6, titleRow + itemCols, 0, 1, 1, 0x04000010u,
                              g_strWindowEmptyText, focusColor, color);
    }

    if ((style & LIB_WINDOW_STYLE_CLOSE_BOX) != 0) {
        Lib_WindowAddTextItem(window, LIB_WINDOW_ID_CLOSE, window->cols - 1, 0, 1, 1, 0x40000u,
                              (const char *)g_libCloseIconPvr, focusColor, color);
    }

    window->style = style & 0xffffbfffu;
    window->size_limits[0] = 1;
    window->size_limits[1] = 1;
    window->size_limits[2] = window->cols;
    window->size_limits[3] = window->rows;

    if (g_libWindowTextBuf == NULL) {
        g_libWindowTextBuf = (char *)Mem_AllocAligned(LIB_WINDOW_TEXT_BUF_BYTES);
        if (g_libWindowTextBuf == NULL) {
            g_texImageInMemory = savedTexImageInMemory;
            return 0;
        }
    }

    if ((style & LIB_WINDOW_STYLE_SKIN) != 0) {
        Window_LoadSkins();
    }
    if (g_libWindowCursorHead.texture == NULL) {
        (void)StripHead_LoadTexture((const char *)g_libCursorPvr, &g_libWindowCursorHead);
    }

    g_texImageInMemory = savedTexImageInMemory;
    return 1;
}
