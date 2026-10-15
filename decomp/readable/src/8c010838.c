#include "game.h"

/* u32 -> f32 as the SH-4 does it (FPUL is signed, so add 2^32 back for large values). */
static f32 U32ToF32(u32 value)
{
    f32 result = (f32)(s32)value;

    if ((s32)value < 0) {
        result = result + 4294967296.0f;
    }
    return result;
}

/* Smallest power of two that is not less than size. */
static u32 PowerOfTwoAtLeast(s32 size)
{
    u32 power = 1;

    while ((s32)power < size) {
        power = power << 1;
    }
    return power;
}

/* Scales a texture extent to the fraction of its power-of-two texture that holds the image. */
static f32 ScaleToPowerOfTwo(f32 extent)
{
    s32 size = sh4_ftrc(extent);
    u32 power = PowerOfTwoAtLeast(size);

    return extent / (f32)(s32)power;
}

/* Copies the frame buffer into the free end of the resource buffer and uploads it as a 1024x1024 texture.
 * Returns the texture, or 0 when there is no room or the upload failed. */
SpriteTexture *Snapshot_Capture(void)
{
    u32 pixelsAddr;
    u8 *pixels;
    f32 bufStartF;
    f32 frameTop;
    s32 size = 1024;
    SpriteTexture *tex = &g_snapshotTexture;

    pixelsAddr = ((u32)(uintptr_t)g_resBufCur + 0x1fu) & 0xffffffe0u;
    pixels = (u8 *)(uintptr_t)pixelsAddr;

    bufStartF = U32ToF32(pixelsAddr);
    frameTop = 1280.0f * g_frameBufferHeight + bufStartF;
    if (!(U32ToF32((u32)(uintptr_t)g_resBufEnd) > frameTop)) {
        return 0;
    }

    Screen_ReadFrameBuffer(pixels);

    if (Texture_CreateEmpty(tex, (LibImageInfo *)0, size, size, 0) == 0) {
        return 0;
    }

    g_snapshotUMax = ScaleToPowerOfTwo(tex->width);
    g_snapshotVMax = ScaleToPowerOfTwo(tex->height);

    if (Texture_Upload(tex, pixels) == 0) {
        return 0;
    }

    g_snapshotUploadPending = 1;
    return tex;
}
