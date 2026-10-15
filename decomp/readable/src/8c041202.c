#include "game.h"

/* Reads the 10-byte header of entry `index` of an HQR file into *out and returns its unpacked size,
 * or 0 if the index is out of range or the file cannot be read. */
u32 Hqr_ReadEntryHeader(HqrFile *hqr, s32 index, HqrEntryHeader *out)
{
    FileHandle file;
    u32 entry_offset;
    s32 seek_result;
    s32 read_count;

    if (index >= hqr->count) {
        return 0;
    }

    file = hqr->file;
    entry_offset = hqr->offsets[index];

    if (g_fileFromHqr != 0) {
        seek_result = HqrFs_Seek(file, (s32)entry_offset, FILE_SEEK_SET);
    } else if (g_fsUseGdrom != 0) {
        seek_result = Fs_Seek(file, (s32)entry_offset, FILE_SEEK_SET);
    } else {
        seek_result = HostFile_Seek(file, (s32)entry_offset, FILE_SEEK_SET);
    }

    if (seek_result == 0) {
        return 0;
    }

    read_count = File_Read(file, out, HQR_HEADER_READ_SIZE);
    if (read_count != HQR_HEADER_READ_SIZE) {
        return 0;
    }

    return out->size;
}
