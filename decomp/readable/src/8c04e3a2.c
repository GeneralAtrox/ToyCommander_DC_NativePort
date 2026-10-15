#include "game.h"

/* Opens an entry of the HQR archive by name into a new LibStream and returns it as the file handle, or 0.
 * A stored entry is read straight into the stream's buffer. A packed entry is read to the end of the buffer
 * and expanded from there, so the expansion can run forward over the packed bytes it has already used. */
FileHandle HqrFs_Open(const char *name)
{
    FileHandle archive;
    s32 index;
    u32 offset;
    u32 header[3] = { 0u, 0u, 0u };
    u32 size;
    u32 packed_size;
    s32 mode;
    LibStream *stream;
    u8 *data;
    u8 *packed;

    if (g_hqrFile == 0) {
        return 0;
    }

    index = HqrFs_FindEntry(name);
    if (index == -1) {
        return 0;
    }

    offset = g_hqrOffsets[index];
    archive = g_hqrFile;
    if (g_fileFromHqr != 0) {
        Lib_StreamSeek((LibStream *)(uintptr_t)(u32)archive, (s32)offset, FILE_SEEK_SET);
    } else if (g_fsUseGdrom != 0) {
        Fs_Seek(archive, (s32)offset, FILE_SEEK_SET);
    } else {
        HostFile_Seek(archive, (s32)offset, FILE_SEEK_SET);
    }

    /* Entry header: u32 size, u32 packed size, s16 mode (the low half of header[2]). */
    File_Read(g_hqrFile, header, HQR_HEADER_READ_SIZE);

    stream = (LibStream *)Mem_AllocAligned(sizeof(LibStream));
    if (stream == NULL) {
        return 0;
    }

    Shc_StrCpyUnaligned(stream->name, name, (u32)(uintptr_t)name);
    size = header[0];
    stream->size = size;
    data = (u8 *)Mem_AllocAligned(size + HQR_STREAM_SLACK);
    stream->data = data;

    if (data != NULL) {
        stream->flag_10c = 1;
        stream->pos_110 = 0;
        stream->cur = data;
        packed_size = header[1];
        mode = (s16)header[2];

        if (mode == HQR_MODE_STORED) {
            File_Read(g_hqrFile, data, size);
            return (FileHandle)(uintptr_t)stream;
        }

        if (mode == HQR_MODE_LZ_SHORT || mode == HQR_MODE_LZ_LONG) {
            packed = (u8 *)(uintptr_t)((((u32)(uintptr_t)data) + size - packed_size + FS_SECTOR_SIZE + 3u) & ~3u);
            File_Read(g_hqrFile, packed, packed_size);

            sh4_set_r(8, sh4_r(8));
            Hqr_Expand(stream->data, packed, (s32)size, mode + 1);
            return (FileHandle)(uintptr_t)stream;
        }

        Mem_FreeAligned(data);
    }

    Mem_FreeAligned(stream);
    return 0;
}
