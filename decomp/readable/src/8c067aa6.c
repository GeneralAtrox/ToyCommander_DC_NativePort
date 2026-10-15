#include "game.h"

/* Builds a VMS file in one heap block: the header, the icons, the eyecatch, then the data. The block is rounded up
 * to whole VMS blocks and the rounded size is returned through size. Returns 0 when the template has no icons or
 * the allocation fails. */
void *Vms_BuildFile(const char *vms_desc, const char *boot_desc, const void *data, u32 *size, const void *eyecatch_palette, const void *eyecatch_pixels)
{
    s32 icon_count;
    u32 total;
    void *block;
    VmsHeader *header;
    u8 *cursor;
    s32 i;

    icon_count = (s32)(s16)g_vmsHeaderTemplate.icon_count;
    if (icon_count == 0) {
        return 0;
    }

    total = *size + (u32)icon_count * VMS_ICON_SIZE + VMS_HEADER_SIZE;
    if (eyecatch_palette != 0 && eyecatch_pixels != 0) {
        total = total + VMS_PALETTE_SIZE + VMS_EYECATCH_16_PIXELS;
    }
    if ((total & (VMS_BLOCK_SIZE - 1)) != 0) {
        total = ((total / VMS_BLOCK_SIZE) + 1) * VMS_BLOCK_SIZE;
    }

    block = Mem_AllocAligned(total);
    if (block == 0) {
        return 0;
    }

    header = (VmsHeader *)block;
    Mem_Copy(header, &g_vmsHeaderTemplate, VMS_HEADER_SIZE);
    strncpy(header->vms_desc, vms_desc, VMS_DESC_LEN);
    strncpy(header->boot_desc, boot_desc, VMS_BOOT_DESC_LEN);
    header->data_size = *size;
    if (eyecatch_palette != 0 && eyecatch_pixels != 0) {
        header->eyecatch_type = VMS_EYECATCH_16;
    }

    cursor = (u8 *)block + VMS_HEADER_SIZE;
    for (i = 0; i < header->icon_count; i++) {
        Mem_Copy(cursor, g_vmsIcons[i], VMS_ICON_SIZE);
        cursor += VMS_ICON_SIZE;
    }

    if (eyecatch_palette != 0 && eyecatch_pixels != 0) {
        Mem_Copy(cursor, eyecatch_palette, VMS_PALETTE_SIZE);
        cursor += VMS_PALETTE_SIZE;
        Mem_Copy(cursor, eyecatch_pixels, VMS_EYECATCH_16_PIXELS);
        cursor += VMS_EYECATCH_16_PIXELS;
    }

    Mem_Copy(cursor, data, *size);

    *size = total;
    return block;
}
