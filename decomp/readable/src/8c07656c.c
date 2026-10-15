#include "game.h"

/* Allocates a grow buffer's data (elem_size * capacity bytes); the sizes are kept only when it succeeds. */
static void file_browser_grow_alloc(LibGrowBuf *buf, s32 elem_size, s32 capacity)
{
    buf->data = Mem_AllocAligned((u32)elem_size * (u32)capacity);
    if (buf->data != NULL) {
        buf->elem_size = elem_size;
        buf->capacity = capacity;
    }
}

static void file_browser_grow_free(LibGrowBuf *buf)
{
    if (buf->data != NULL) {
        Mem_FreeAligned(buf->data);
        buf->data = NULL;
    }
}

/* Creates a file browser: a list box of the directory's entries, with its three entry buffers. On any
 * allocation failure everything made so far is freed and NULL is returned. */
LibFileBrowser *Lib_FileBrowserCreate(LibWindow *window, s32 id, s32 x, s32 y, s32 w, s32 h, u32 style, const char *dir, const char *pattern, u32 flags, u32 color1, u32 color2)
{
    LibFileBrowser *browser;
    LibListView *list;

    /* sizeof(LibFileBrowser) on the guest */
    browser = Mem_AllocAligned(0x258u);
    if (browser == NULL) {
        return NULL;
    }
    Mem_Zero(browser, 0x258u);

    file_browser_grow_alloc(&browser->names, 1, LIB_FILEBROWSER_NAMES_BYTES);
    if (browser->names.data == NULL) {
        Mem_FreeAligned(browser);
        return NULL;
    }

    /* entries and colours hold guest words (4 bytes each) */
    file_browser_grow_alloc(&browser->entries, sizeof(u32), LIB_FILEBROWSER_ENTRY_SLOTS);
    if (browser->entries.data == NULL) {
        file_browser_grow_free(&browser->names);
        Mem_FreeAligned(browser);
        return NULL;
    }

    file_browser_grow_alloc(&browser->colors, sizeof(u32), LIB_FILEBROWSER_ENTRY_SLOTS);
    if (browser->colors.data == NULL) {
        file_browser_grow_free(&browser->entries);
        file_browser_grow_free(&browser->names);
        Mem_FreeAligned(browser);
        return NULL;
    }

    browser->color_210 = LIB_FILEBROWSER_COLOR_210;
    browser->dir_color = color2;
    browser->file_color = LIB_FILEBROWSER_FILE_COLOR;
    browser->flags = flags;

    list = Lib_ListBoxCreate(window, id, x, y, w, h, style, g_strFileBrowserEmpty, NULL, 0, color1, color2);
    browser->list = list;
    if (list == NULL) {
        file_browser_grow_free(&browser->names);
        file_browser_grow_free(&browser->entries);
        file_browser_grow_free(&browser->colors);
        Mem_FreeAligned(browser);
        return NULL;
    }

    list->owner = browser;
    browser->id = id;
    browser->window = window;
    Lib_WindowAddKeyHandler(window, id, Lib_FileBrowserOnEvent);
    Lib_FileBrowserSetPath(browser, dir, pattern);
    return browser;
}
