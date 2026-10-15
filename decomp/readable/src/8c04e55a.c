#include "game.h"

/* The 10-byte header that starts each HQR entry (HQR_HEADER_READ_SIZE bytes are read into it). */
typedef struct HqrLoadHeader {
    u32 size;                /* 0x00: unpacked bytes (Hqr_Expand's size) */
    u32 packed_size;         /* 0x04: bytes of LZ data that follow the header */
    s16 mode;                /* 0x08: HQR_MODE_*; the shortest match is mode + 1 */
} HqrLoadHeader;

/* Stores msg, with the entry name, as the load error text. */
static void report_load_error(const char *name, const char *msg)
{
    sprintf(g_fileErrorText, msg, name);
}

/* Loads the named entry of the open HQR file into a new buffer (stored or LZ packed) and returns it.
 * Returns NULL and sets g_fileError when the entry is missing, too big for memory or cannot be read. */
void *HqrFs_LoadMalloc(const char *name)
{
    HqrLoadHeader header;
    s32 entry;
    u8 *data;
    u8 *src;
    u32 fromHqr;
    u32 offset;
    u32 bytesRead;

    if (g_hqrFile == 0) {
        return NULL;
    }
    entry = HqrFs_FindEntry(name);
    if (entry == -1) {
        g_fileError = FILE_ERR_NOT_FOUND;
        report_load_error(name, g_strHqrFsFileNotFound);
        g_fileLoadSize = 0;
        return NULL;
    }

    g_fileLoadSize = g_hqrEntries[entry].size;
    if (g_fileLoadSize == 0) {
        g_fileError = FILE_ERR_NOT_FOUND;
        report_load_error(name, g_strHqrFsFileNotFound);
        return NULL;
    }

    data = Mem_AllocAligned(HQR_STREAM_SLACK + g_fileLoadSize);
    if (data == NULL) {
        g_fileError = FILE_ERR_NO_MEMORY;
        report_load_error(name, g_strHqrFsNotEnoughMem);
        g_fileLoadSize = 0;
        return NULL;
    }

    /* g_fileFromHqr is cleared for the load and put back after the reads. */
    fromHqr = g_fileFromHqr;
    g_fileFromHqr = 0;

    offset = g_hqrOffsets[entry];
    if (g_fsUseGdrom != 0) {
        Fs_Seek(g_hqrFile, (s32)offset, FILE_SEEK_SET);
    } else {
        HostFile_Seek(g_hqrFile, (s32)offset, FILE_SEEK_SET);
    }
    File_Read(g_hqrFile, &header, HQR_HEADER_READ_SIZE);

    if (header.mode == HQR_MODE_STORED) {
        bytesRead = (u32)File_Read(g_hqrFile, data, g_fileLoadSize);
        g_fileFromHqr = fromHqr;
        if (bytesRead == g_fileLoadSize) {
            return data;
        }
        g_fileError = FILE_ERR_READ;
        report_load_error(name, g_strHqrFsReadError);
    } else if (header.mode == HQR_MODE_LZ_SHORT || header.mode == HQR_MODE_LZ_LONG) {
        /* The packed data is read to the end of the buffer, 4-byte aligned, and expanded into the start. */
        src = (u8 *)(uintptr_t)((((u32)(uintptr_t)data + header.size) - header.packed_size + 0x803u) & ~3u);
        bytesRead = (u32)File_Read(g_hqrFile, src, header.packed_size);
        g_fileFromHqr = fromHqr;
        if (bytesRead == header.packed_size) {
            Hqr_Expand(data, src, (s32)header.size, header.mode + 1);
            return data;
        }
        g_fileError = FILE_ERR_READ;
        report_load_error(name, g_strHqrFsReadError);
    }

    Mem_FreeAligned(data);
    g_fileLoadSize = 0;
    return NULL;
}
