#include "game.h"

/* Reads a whole file into a block from Mem_AllocAligned. Returns the block, or 0 with g_fileError set. */
void *File_LoadMalloc(const char *path)
{
    u32 savedR8;
    u32 size;
    void *buffer;
    FileHandle file;
    u32 bytesRead;

    savedR8 = sh4_r(8);
    if (g_hqrMounted != 0) {
        return HqrFs_LoadMalloc(path);
    }

    size = File_GetSize(path);
    g_fileLoadSize = size;
    sh4_set_r(8, (u32)(uintptr_t)sprintf);
    if (size == 0) {
        g_fileError = FILE_ERR_NOT_FOUND;
        sprintf(g_fileErrorText, g_strFileFileNotFound, (u32)(uintptr_t)path);
        sh4_set_r(8, savedR8);
        return 0;
    }

    buffer = Mem_AllocAligned(size);
    if (buffer == 0) {
        g_fileError = FILE_ERR_NO_MEMORY;
        sprintf(g_fileErrorText, g_strFileNotEnoughMem, (u32)(uintptr_t)path);
        g_fileLoadSize = 0;
        sh4_set_r(8, savedR8);
        return 0;
    }

    file = File_Open(path, FILE_MODE_READ);
    if (file == 0) {
        g_fileError = FILE_ERR_NOT_FOUND;
        sprintf(g_fileErrorText, g_strFileFileNotFound, (u32)(uintptr_t)path);
        Mem_FreeAligned(buffer);
        g_fileLoadSize = 0;
        sh4_set_r(8, savedR8);
        return 0;
    }

    bytesRead = (u32)File_Read(file, buffer, g_fileLoadSize);
    if (g_fileFromHqr != 0) {
        HqrFs_Close(file);
        g_fileFromHqr = 0;
    } else if (g_fsUseGdrom != 0) {
        Fs_Close(file);
    } else {
        HostFile_Close(file);
    }

    if (bytesRead == g_fileLoadSize) {
        sh4_set_r(8, savedR8);
        return buffer;
    }

    g_fileError = FILE_ERR_READ;
    sprintf(g_fileErrorText, g_strFileReadError, (u32)(uintptr_t)path);
    Mem_FreeAligned(buffer);
    g_fileLoadSize = 0;
    sh4_set_r(8, savedR8);
    return 0;
}
