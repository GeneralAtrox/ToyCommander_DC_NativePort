#include "game.h"

/* Frees the text file read for the name list, then returns result. */
static u32 free_text_and_return(void *text, u32 result)
{
    Mem_FreeAligned(text);
    return result;
}

/* Seeks an open pack file to offset, through whichever back end is in use. */
static void hqr_seek(FileHandle file, s32 offset)
{
    if (g_fileFromHqr != 0) {
        Lib_StreamSeek((LibStream *)(uintptr_t)(u32)file, offset, FILE_SEEK_SET);
    } else if (g_fsUseGdrom != 0) {
        Fs_Seek(file, offset, FILE_SEEK_SET);
    } else {
        HostFile_Seek(file, offset, FILE_SEEK_SET);
    }
}

/* Mounts the HQR pack named by path: its offset table comes from <path>.HQR and its entry names from
 * <path>.LST. Returns 1 when mounted, 0 otherwise. */
u32 HqrFs_Mount(const char *path)
{
    char path_buf[0x100];
    void *text;
    FileHandle file;
    u32 header_word;
    u32 entry_count;
    u32 *offsets;
    u32 record[3];
    s16 kind;
    LibTokenList *names;
    HqrFsEntry *entries;
    HqrFsEntry *entry;
    u32 offset_index;
    u32 offset;
    u32 i;
    s8 first;
    char *name;
    u32 r8_entry = sh4_r(8);

    if (path == NULL || path[0] == '\0') {
        return 0;
    }

    sh4_set_r(8, r8_entry);
    HqrFs_Unmount();
    Shc_StrCpyUnaligned(g_hqrPath, path, (u32)(uintptr_t)path);
    Path_AddDefaultExt(g_hqrPath, g_strHqrExt);
    Shc_StrCpyUnaligned(path_buf, path, (u32)(uintptr_t)g_hqrPath);
    Path_SetExt(path_buf, g_strLstExt);

    sh4_set_r(8, r8_entry);
    text = File_LoadMalloc(path_buf);
    if (text == NULL) {
        return 0;
    }

    sh4_set_r(8, r8_entry);
    file = File_Open(g_hqrPath, FILE_MODE_READ);
    g_hqrFile = file;
    if (file == 0) {
        return free_text_and_return(text, 0);
    }

    File_Read(file, &header_word, 4);
    entry_count = ((header_word >> 2) & 0xffffu) - 1u;
    g_hqrCount = (s32)entry_count;
    offsets = Mem_AllocAligned(entry_count << 2);
    g_hqrOffsets = offsets;
    if (offsets == NULL) {
        return free_text_and_return(text, 0);
    }

    hqr_seek(file, 0);
    File_Read(file, offsets, entry_count << 2);

    names = Lib_TokenListCreate(text, g_strLineDelims, HQR_LIST_MAX_LINES);
    g_hqrNames = names;
    if (names == NULL) {
        sh4_set_r(8, r8_entry);
        HqrFs_Unmount();
        return free_text_and_return(text, 0);
    }

    entries = Mem_AllocAligned((u32)names->count << 3);
    g_hqrEntries = entries;
    if (entries == NULL) {
        sh4_set_r(8, r8_entry);
        HqrFs_Unmount();
        return free_text_and_return(text, 0);
    }
    Mem_Zero(entries, (u32)names->count << 3);

    /* One entry per name line that is kept; a kept line is dropped from the name list when it is not usable. */
    offset_index = 0;
    entry = entries;
    for (i = 0; i < (u32)names->count; i++) {
        name = names->tokens[i];
        Str_ToUpper(name);
        first = (s8)name[0];
        if ((first == '#' && strncmp(name, g_strEmptyMarker, 6) != 0) || first <= 0x20) {
            names->tokens[i] = NULL;
            continue;
        }

        offset = offsets[offset_index];
        offset_index++;
        hqr_seek(file, (s32)offset);
        File_Read(file, record, 12);
        kind = (s16)(record[2] & 0xffffu);
        if (kind == 0 || kind == 1 || kind == 2) {
            entry->size = record[0];
        }
        entry++;
    }

    g_hqrMounted = 1;
    return free_text_and_return(text, 1);
}
