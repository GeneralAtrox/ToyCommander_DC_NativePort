#include "game.h"

/* Address of element `index` of a growable buffer. An index past the end grows the buffer in 4 KB steps first.
 * Returns NULL when the buffer could not grow. */
static u8 *LibGrowBuf_Slot(LibGrowBuf *buf, u32 index)
{
    u32 elem_size = (u32)buf->elem_size;
    u32 wanted_bytes;
    s32 new_capacity;
    s32 old_capacity;
    s32 copy_count;
    void *new_data;

    if ((s32)index < buf->capacity) {
        return (u8 *)buf->data + index * elem_size;
    }

    wanted_bytes = ((index + 1u) * elem_size + (LIB_GROWBUF_STEP - 1u)) & ~(LIB_GROWBUF_STEP - 1u);
    new_capacity = Shc_DivS32((s32)elem_size, (s32)wanted_bytes);
    if (new_capacity == buf->capacity) {
        if (buf->data == NULL) {
            return NULL;
        }
        return (u8 *)buf->data + index * elem_size;
    }

    new_data = Mem_AllocAligned((u32)new_capacity * elem_size);
    if (new_data == NULL) {
        return NULL;
    }
    old_capacity = buf->capacity;
    copy_count = (new_capacity >= old_capacity) ? old_capacity : new_capacity;
    (void)Mem_Copy(new_data, buf->data, (u32)copy_count * elem_size);
    Mem_FreeAligned(buf->data);
    buf->data = new_data;
    buf->capacity = new_capacity;
    return (u8 *)new_data + index * elem_size;
}

/* Appends an entry to the browser's list: the name goes into the names buffer, its offset into the entries and
 * its colour into the colours. */
void Lib_FileBrowserAddEntry(LibFileBrowser *browser, const char *name, u32 color)
{
    u32 name_len = (u32)strlen(name);
    LibGrowBuf *names = &browser->names;
    LibGrowBuf *colors = &browser->colors;
    LibGrowBuf *entries = &browser->entries;
    u32 item_index;
    u8 *slot;

    (void)LibGrowBuf_Slot(names, browser->names_used + name_len);
    Shc_StrCpyUnaligned((char *)((u8 *)names->data + (u32)names->elem_size * browser->names_used),
                        name,
                        (u32)(uintptr_t)names);

    item_index = (u32)browser->item_count;
    slot = LibGrowBuf_Slot(colors, item_index);
    *(u32 *)slot = color;

    browser->item_count = (s32)(item_index + 1u);
    slot = LibGrowBuf_Slot(entries, item_index);
    *(u32 *)slot = browser->names_used;

    browser->names_used += name_len + 1u;
}
