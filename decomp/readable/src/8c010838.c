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
static SpriteTexture *CaptureFrameBuffer(void)
{
    SpriteTexture *tex = &g_snapshotTexture;
    u32 pixelsAddr = ((u32)(uintptr_t)g_resBufCur + 0x1fu) & 0xffffffe0u;
    u8 *pixels = (u8 *)(uintptr_t)pixelsAddr;
    f32 bufStart = U32ToF32(pixelsAddr);
    f32 frameTop = sh4_fmac(1280.0f, g_frameBufferHeight, bufStart);
    u8 *uploadPixels;
    s32 size = 1024;

    if (!(U32ToF32((u32)(uintptr_t)g_resBufEnd) > frameTop)) {
        return 0;
    }

    sh4_set_r(13, pixelsAddr);
    Screen_ReadFrameBuffer(pixels);

    if (Texture_CreateEmpty(tex, (LibImageInfo *)0, size, size, 0) == 0) {
        return 0;
    }
    /* The upload takes the pixel address from r13 as it is after the call. */
    uploadPixels = (u8 *)(uintptr_t)sh4_r(13);

    g_snapshotUMax = ScaleToPowerOfTwo(tex->width);
    g_snapshotVMax = ScaleToPowerOfTwo(tex->height);

    sh4_set_r(12, 1);
    if (Texture_Upload(tex, uploadPixels) == 0) {
        return 0;
    }

    g_snapshotUploadPending = sh4_r(12);
    return tex;
}

/* Copies the frame buffer into the free end of the resource buffer and uploads it as a 1024x1024 texture.
 * Returns the texture, or 0 when there is no room or the upload failed. */
SpriteTexture *Snapshot_Capture(void)
{
    u32 savedR12 = sh4_r(12);
    u32 savedR13 = sh4_r(13);
    SpriteTexture *tex = CaptureFrameBuffer();

    sh4_set_r(12, savedR12);
    sh4_set_r(13, savedR13);
    return tex;
}
