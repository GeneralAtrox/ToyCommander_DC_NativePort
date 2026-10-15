#include "game.h"

/* Stores the error code and formats the message for the last file error. */
static void report_error(s32 code, const char *msg, const char *arg)
{
    g_fileError = code;
    sprintf(g_fileErrorText, msg, arg);
}

/* Reads the chunk tagged name (or chunk->tag when name is empty) from the .O5D file at path into chunk.
 * The file is a list of {u32 tag; u32 size; data} records. */
static s32 load_chunk(const char *path, ObjectChunk *chunk, const char *name)
{
    char file_path[PATH_MAX_LEN];
    const char *tag;
    u8 *file;
    u8 *file_end;
    u8 *entry;
    u8 *data;
    u32 key;
    u32 entry_key;
    u32 size = 0;
    s32 found = 0;
    s32 loaded = 0;

    if (name != NULL && name[0] != '\0') {
        Shc_StrCpyUnaligned(chunk->tag, name, (u32)(uintptr_t)path);
        tag = name;
    } else if (chunk->tag[0] != '\0') {
        tag = chunk->tag;
    } else {
        return 0;
    }

    Shc_StrCpyUnaligned(file_path, path, (u32)(uintptr_t)path);
    Path_AddDefaultExt(file_path, g_strO5dExt);
    if (Str_CompareNoCase(Path_GetExt(file_path), g_strO5dExt) != 0) {
        report_error(FILE_ERR_NOT_OBJECT, g_strObjNotObjectFile, file_path);
        return 0;
    }

    sh4_set_r(8, 0);
    file = (u8 *)File_LoadMalloc(file_path);
    if (file == NULL) {
        sh4_set_r(8, 0);
        if (File_GetSize(file_path) == 0) {
            report_error(FILE_ERR_NOT_FOUND, g_strObjFileNotFound, file_path);
        } else {
            report_error(FILE_ERR_NO_MEMORY, g_strObjNotEnoughMem, file_path);
        }
        return 0;
    }

    key = *(const u32 *)tag;
    file_end = file + g_fileLoadSize;
    entry = file;
    while (entry < file_end) {
        entry_key = *(const u32 *)entry;
        size = *(const u32 *)(entry + 4);
        if (entry_key == key) {
            found = 1;
            break;
        }
        entry += 8 + size;
    }

    if (found) {
        data = entry + 8;
        if (chunk->data == NULL) {
            chunk->data = Mem_AllocAligned(size);
            if (chunk->data != NULL) {
                Mem_Copy(chunk->data, data, size);
                chunk->size = size;
                loaded = 1;
            }
        } else if (size <= chunk->size) {
            Mem_Copy(chunk->data, data, size);
            loaded = 1;
        }
    }

    Mem_FreeAligned(file);
    return loaded;
}

/* Loads the chunk named name (or the tag already in chunk) from the .O5D file at path into chunk->data.
 * Returns 1 when loaded; otherwise 0 and the reason is in g_fileError. */
s32 Object_LoadMalloc(const char *path, ObjectChunk *chunk, const char *name)
{
    if (path == NULL || path[0] == '\0' || chunk == NULL) {
        report_error(FILE_ERR_BAD_ARGUMENTS, g_strObjBadArguments, g_strObjLoadMallocName);
        return 0;
    }
    return load_chunk(path, chunk, name);
}
