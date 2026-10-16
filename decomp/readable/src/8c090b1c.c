#include "game.h"

/* Reads a little-endian 16-bit BMP field. */
static u32 read_le16(const u8 *p)
{
    return (u32)p[0] | ((u32)p[1] << 8);
}

/* Reads a little-endian 32-bit BMP field. */
static u32 read_le32(const u8 *p)
{
    return read_le16(p) | (read_le16(p + 2) << 16);
}

/* Checks the BMP headers, clears the alpha and colour bits of info and allocates the pixel buffer.
 * The decoders for the bit depths are not written yet, so this always returns NULL. */
u32 *Lib_ImageDecodeBmp(const u8 *data, LibImageInfo *info)
{
    const u8 *infoHeader;
    u32 *pixels;
    s32 width;
    s32 height;
    u32 bitCount;
    u32 compression;
    u32 size;

    if (read_le16(data) != LIB_BMP_ID) {
        return 0;
    }

    /* The BITMAPINFOHEADER follows the 14-byte BITMAPFILEHEADER. */
    infoHeader = data + 14;
    if (read_le32(infoHeader) != LIB_BMP_INFO_HEADER_SIZE) {
        return 0;
    }

    width = (s32)read_le32(infoHeader + 4);
    height = (s32)read_le32(infoHeader + 8);
    bitCount = read_le16(infoHeader + 14);
    compression = read_le32(infoHeader + 16);

    if (info != 0) {
        info->punchThrough = 0;
        info->redBits = 0;
        info->greenBits = 0;
        info->blueBits = 0;
    }

    size = (u32)width * (u32)height * 4u;
    pixels = Mem_AllocAligned(size);
    if (pixels == 0) {
        g_fileError = LIB_IMAGE_ERR_NO_MEMORY;
        (void)sprintf(g_fileErrorText, g_strImageNoMemory, g_strImageDecodeNoName);
        return 0;
    }

    if (height >= 0) {
        (void)Math_AbsInt(height);
    }

    switch (bitCount) {
    case 1:
        if (compression != 0) {
            Mem_FreeAligned(pixels);
        }
        return 0;
    case 4:
    case 8:
    case 0x10:
    case 0x18:
    case 0x20:
        /* Not translated yet: the buffer is left allocated. */
        return 0;
    default:
        Mem_FreeAligned(pixels);
        return 0;
    }
}
