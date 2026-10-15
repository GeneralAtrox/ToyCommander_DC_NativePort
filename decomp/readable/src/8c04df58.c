#include "game.h"

/* Closes the mounted HQR file (through the stream, GDFS or host back end that opened it), frees the
 * entry, offset and name tables, and clears the mounted flag. */
void HqrFs_Unmount(void)
{
    FileHandle file;
    LibStream *stream;
    HqrFsEntry *entries;
    LibTokenList *names;
    u32 *offsets;

    file = g_hqrFile;
    if (file != 0) {
        if (g_fileFromHqr != 0) {
            stream = (LibStream *)(uintptr_t)(u32)file;
            Lib_StreamClose(stream);
            g_fileFromHqr = 0;
        } else if (g_fsUseGdrom != 0) {
            Fs_Close(file);
        } else {
            HostFile_Close(file);
        }
        g_hqrFile = 0;
    }

    entries = g_hqrEntries;
    if (entries != 0) {
        Mem_FreeAligned(entries);
        g_hqrEntries = 0;
    }

    names = g_hqrNames;
    if (names != 0) {
        Lib_TokenListFree(names);
        g_hqrNames = 0;
    }

    offsets = g_hqrOffsets;
    if (offsets != 0) {
        Mem_FreeAligned(offsets);
        g_hqrOffsets = 0;
    }

    g_hqrMounted = 0;
}
