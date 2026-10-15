#include "game.h"

/* Bytes of eyecatch image data after the icons, by VMS_EYECATCH_* type (none for type 0 or an unknown type). */
static u32 Vms_EyecatchSize(s16 type)
{
    switch (type) {
    case VMS_EYECATCH_TRUECOLOR:
        return 0x1f80;
    case VMS_EYECATCH_256:
        return 0x11c0;
    case VMS_EYECATCH_16:
        return VMS_PALETTE_SIZE + VMS_EYECATCH_16_PIXELS;
    default:
        return 0;
    }
}

/* The data of a VMS file: it follows the header, the icons and the eyecatch. */
void *Vms_GetData(const VmsHeader *file)
{
    u32 offset = VMS_HEADER_SIZE;

    offset += (u32)file->icon_count * VMS_ICON_SIZE;
    offset += Vms_EyecatchSize(file->eyecatch_type);
    return (u8 *)file + offset;
}
