#include "game.h"

/* Reads one HQR entry's file bytes into dst: the stored size for HQR_MODE_STORED,
 * the packed size for the LZ modes. Returns the byte count, or 0 on an unknown mode or a short read. */
s32 Hqr_ReadEntryRaw(HqrFile *hqr, const HqrEntryHeader *h, void *dst)
{
    u32 size;
    s32 bytesRead;

    if (h->mode == HQR_MODE_STORED) {
        size = h->size;
    } else if (h->mode == HQR_MODE_LZ_SHORT || h->mode == HQR_MODE_LZ_LONG) {
        size = h->packed_size;
    } else {
        return 0;
    }

    bytesRead = File_Read(hqr->file, dst, size);
    if ((u32)bytesRead != size) {
        return 0;
    }
    return (s32)size;
}
