#include "game.h"

/* Searches with the GDROM or the file-system directory calls, as g_fsUseGdrom selects. */
static u32 find_first(const char *spec, FindData *out)
{
    if (g_fsUseGdrom == 0) {
        return (u32)Fs_FindFirst(spec, out);
    }
    return (u32)Fs_DirFindFirst(spec, out);
}

static u32 find_next(u32 handle, FindData *out)
{
    if (g_fsUseGdrom == 0) {
        return (u32)Fs_FindNext((s32)handle, out);
    }
    return (u32)Fs_DirFindNext((void *)(uintptr_t)handle, out);
}

static void find_close(u32 handle)
{
    if (g_fsUseGdrom == 0) {
        Lib_HostFindClose(handle);
    } else {
        /* Fs_DirFindClose is declared without parameters, but the handle goes in r4. */
        ((void (*)(u32))Fs_DirFindClose)(handle);
    }
}

/* Lists the matching directory entries into the record at param_1 (count at +0x208), then, for each
 * entry of its table (+0x240, stride +0x244), builds a name and searches for it, growing the table
 * block (+0x24c, capacity +0x254) when the index runs past it and marking the slot. */
void Lib_FileBrowserScanDirs(LibFileBrowser *browser)
{
    s32 param_1 = (s32)(uintptr_t)browser;
    /* The record has no struct declared yet: its fields are read at their offsets. */
    u8 *rec = (u8 *)(uintptr_t)(u32)param_1;
    /* The string constants and the word after g_curListPtr have no names yet; they are reached
     * from the named globals next to them. */
    u8 *globals = (u8 *)&g_fsUseGdrom;
    u8 *cur_list_word = (u8 *)&g_curListPtr + 8;
    /* The scratch frame of this function. */
    struct ScanFrame {
        u32 slot;           /* 0x00: built path pointer, then the table index */
        u32 first_index;    /* 0x04: rec + 0x200 */
        u32 block;          /* 0x08: the new table block */
        u32 block_count;    /* 0x0c: the old capacity */
        FindData found;     /* 0x10: search of the entry's path */
        char item[0x100];   /* 0x124: list item */
        char path[0x100];   /* 0x224: path of the entry */
        FindData entry;     /* 0x324: directory scan */
        char built[0x100]; /* 0x438: name built for the entry */
    } frame;
    const char *spec;
    const char *list_pos;
    u32 handle;
    u32 status;
    u32 cmp;
    u32 hit;
    u32 found;
    u32 index;
    u32 entry_count;
    u32 entry_ptr;
    u32 value;
    u32 length;
    u32 use_block;
    u32 capacity;
    u32 elem_size;
    u32 bytes;
    u32 copy_count;
    u32 dst_addr;

    frame.first_index = *(u32 *)(rec + 0x200);
    *(u32 *)(rec + 0x208) = 0u;

    spec = (const char *)(globals - 0x4e1c);
    handle = find_first(spec, &frame.entry);
    if (handle != 0xffffffffu) {
        status = 0u;
        while (status == 0u) {
            if ((frame.entry.attrib & 0x10u) != 0u) {
                cmp = Str_CompareEntry(frame.entry.name, (const char *)(globals - 0x4e14));
                if (cmp != 0u) {
                    *(u16 *)frame.built = *(u16 *)(globals - 0x4e10);
                    strcat(frame.built, frame.entry.name);
                    strcat(frame.built, (const char *)(globals - 0x4e0c));
                    Lib_FileBrowserAddEntry((LibFileBrowser *)(uintptr_t)param_1, (const char *)frame.built, *(u32 *)(rec + 0x214));
                    *(u32 *)(rec + 0x208) += 1u;
                }
            }
            status = find_next(handle, &frame.entry);
        }
        find_close(handle);
    }

    if ((*(u32 *)(rec + 0x21c) & 0x10u) != 0u) {
        entry_count = *(u32 *)(rec + 0x208);
        if ((s32)entry_count > 1) {
            *(u32 *)cur_list_word = *(u32 *)(rec + 0x234);
            entry_ptr = *(u32 *)(rec + 0x240) + frame.first_index * *(u32 *)(rec + 0x244);
            qsort((void *)(uintptr_t)entry_ptr, entry_count, 4u, (ShcCompareFn)Lib_FileBrowserCompareNames);
        }
    }

    if ((*(u32 *)(rec + 0x21c) & 0x20u) != 0u) {
        *(u32 *)cur_list_word = *(u32 *)(rec + 0x234);
        for (index = frame.first_index;
             (s32)index < (s32)(frame.first_index + *(u32 *)(rec + 0x208));
             index = index + 1u) {
            entry_ptr = *(u32 *)(rec + 0x240) + index * *(u32 *)(rec + 0x244);
            value = *(u32 *)(uintptr_t)entry_ptr + *(u32 *)cur_list_word + 1u;
            Shc_StrCpyUnaligned(frame.built, (const char *)(uintptr_t)value,
                                (u32)(uintptr_t)(rec + 0x240));

            length = strlen(frame.built);
            frame.built[(s32)length - 1] = '\0';
            frame.slot = (u32)(uintptr_t)frame.built;

            list_pos = (const char *)(rec + 0x100);
            if (*list_pos == '\0') {
                *(u32 *)frame.item = *(const u32 *)spec;
            } else {
                list_pos = Str_NextListItem(list_pos, frame.item);
            }

            found = 0u;
            while (list_pos != NULL) {
                Path_Split(frame.item, NULL, NULL, NULL, frame.item);
                Path_Make(frame.path, NULL, (const char *)(uintptr_t)frame.slot,
                          (const char *)(globals - 0x4e18), frame.item);
                hit = find_first(frame.path, &frame.found);
                if (hit != 0xffffffffu) {
                    find_close(hit);
                    found = 1u;
                    break;
                }
                list_pos = Str_NextListItem(list_pos, frame.item);
            }

            if (found != 0u) {
                use_block = 1u;
                frame.slot = index;
                if ((s32)index >= (s32)*(u32 *)(rec + 0x254)) {
                    elem_size = *(u32 *)(rec + 0x250);
                    bytes = ((frame.slot + 1u) * elem_size + 0xfffu) & 0xfffff000u;
                    capacity = (u32)Shc_DivS32((s32)elem_size, (s32)bytes);
                    if (capacity == *(u32 *)(rec + 0x254)) {
                        use_block = (*(u32 *)(rec + 0x24c) != 0u) ? 1u : 0u;
                    } else {
                        frame.block = (u32)(uintptr_t)Mem_AllocAligned(capacity * elem_size);
                        if (frame.block != 0u) {
                            frame.block_count = *(u32 *)(rec + 0x254);
                            if ((s32)capacity >= (s32)frame.block_count) {
                                copy_count = frame.block_count;
                            } else {
                                copy_count = capacity;
                            }
                            Mem_Copy((void *)(uintptr_t)frame.block,
                                     (const void *)(uintptr_t)*(u32 *)(rec + 0x24c),
                                     copy_count * elem_size);
                            Mem_FreeAligned((void *)(uintptr_t)*(u32 *)(rec + 0x24c));
                            *(u32 *)(rec + 0x24c) = frame.block;
                            *(u32 *)(rec + 0x254) = capacity;
                            use_block = (*(u32 *)(rec + 0x24c) != 0u) ? 1u : 0u;
                        } else {
                            use_block = 0u;
                        }
                    }
                }

                if (use_block != 0u) {
                    dst_addr = *(u32 *)(rec + 0x24c) + frame.slot * *(u32 *)(rec + 0x250);
                } else {
                    dst_addr = 0u;
                }
                *(u32 *)(uintptr_t)dst_addr = 0xffffff57u;
            }
        }
    }
}
