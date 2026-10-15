#include "game.h"

/* Reads entry h of hqr into dst and returns its unpacked size, or 0 on failure. A stored entry is read straight
 * into dst. A packed entry is read to the free end of the resource buffer and expanded into dst; that read area
 * must not overlap dst, or the error is reported. */
u32 Hqr_ReadEntryData(HqrFile *hqr, const HqrEntryHeader *h, void *dst)
{
    u32 packed_addr;
    u32 dst_end;

    if (h->mode == HQR_MODE_STORED) {
        u32 bytes_read = (u32)File_Read(hqr->file, dst, h->size);

        if (bytes_read == h->size) {
            return h->size;
        }
        return 0;
    }

    if (h->mode != HQR_MODE_LZ_SHORT && h->mode != HQR_MODE_LZ_LONG) {
        return 0;
    }

    /* The packed data goes just below the free end of the buffer, rounded down to a word. */
    packed_addr = ((u32)(uintptr_t)g_resBufEnd - h->packed_size - 0x801u) & 0xfffffffcu;
    dst_end = (u32)(uintptr_t)dst + (h->size >> 2);

    if (packed_addr < dst_end) {
        Debug_Fatalf(g_strRessGhqSource, 0x1e2, g_strErrRecoverAreaGhq);
        return 0;
    }

    if ((u32)File_Read(hqr->file, (void *)(uintptr_t)packed_addr, h->packed_size) != h->packed_size) {
        return 0;
    }

    Hqr_Expand((u8 *)dst, (const u8 *)(uintptr_t)packed_addr, (s32)h->size, h->mode + 1);
    return h->size;
}
