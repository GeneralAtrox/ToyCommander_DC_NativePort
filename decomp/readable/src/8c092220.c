#include "game.h"

/* Sets the alpha and the three colour channel widths of a decoded PVRT image. */
static void set_channel_bits(LibImageInfo *info, s32 alpha, s32 red, s32 green, s32 blue)
{
    info->punchThrough = alpha;
    info->redBits = red;
    info->greenBits = green;
    info->blueBits = blue;
}

/* Reads the header of a PVRT texture (optionally behind a GBIX chunk) into info and returns data. The pixels
 * stay in the file: info->rawFlag points at them. Returns 0 when data is not a PVRT texture this decoder takes. */
u32 *Lib_ImageDecodePvr(u32 *data, LibImageInfo *info)
{
    u32 saved_r13;
    u32 *saved_r13_slot;
    u32 type;
    u32 *type_slot;
    u32 data_format;
    u32 header;
    u8 *chunk;
    u8 *texture_header;

    saved_r13_slot = &saved_r13;
    type_slot = &type;

    *saved_r13_slot = sh4_r(13);

    if (info == 0) {
        return 0;
    }

    info->unknown_1c = 0;
    info->rawFlag = 0;

    chunk = (u8 *)data;
    if (data[0] == LIB_PVR_GBIX_ID) {
        chunk = (u8 *)data + data[1] + 8;
    }

    if (*(u32 *)chunk != LIB_PVR_PVRT_ID) {
        return 0;
    }

    texture_header = chunk + 8;
    header = *(u32 *)texture_header;
    type = header & LIB_PVR_PIXEL_MASK;
    *type_slot = type;

    data_format = header & LIB_PVR_DATA_MASK;
    if (data_format == LIB_PVR_DATA_05 || data_format == LIB_PVR_DATA_06 ||
        data_format == LIB_PVR_DATA_07 || data_format == LIB_PVR_DATA_08 ||
        data_format == LIB_PVR_DATA_0B) {
        return 0;
    }

    info->width = *(u16 *)(texture_header + 4);
    info->height = *(u16 *)(texture_header + 6);

    if (type == LIB_PVR_PIXEL_ARGB1555) {
        set_channel_bits(info, 1, 5, 5, 5);
    } else if (type == LIB_PVR_PIXEL_RGB565) {
        set_channel_bits(info, 0, 5, 6, 5);
    } else if (type == LIB_PVR_PIXEL_ARGB4444) {
        set_channel_bits(info, 4, 4, 4, 4);
    } else if (type == LIB_PVR_PIXEL_4) {
        set_channel_bits(info, 0, 0, 0, 0);
    } else {
        return 0;
    }

    info->rawFlag = (u32)(uintptr_t)(texture_header + 8);
    info->unknown_1c = header;
    return data;
}
