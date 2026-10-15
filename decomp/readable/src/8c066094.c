#include "game.h"

/* Copies one 32-bit word of a record. */
static void copy_word(u8 *to, const u8 *from, u32 offset)
{
    *(u32 *)(to + offset) = *(const u32 *)(from + offset);
}

/* Copies one float of a record (a bit-for-bit move). */
static void copy_float(u8 *to, const u8 *from, u32 offset)
{
    *(f32 *)(to + offset) = *(const f32 *)(from + offset);
}

/* Stores the integer at from_offset, converted to float and multiplied by scale, at to_offset. */
static void store_scaled(u8 *to, u32 to_offset, const u8 *from, u32 from_offset, f32 scale)
{
    s32 value = *(const s32 *)(from + from_offset);

    *(f32 *)(to + to_offset) = (f32)value * scale;
}

/* Converts an asset record from src into dst: the record is copied word by word, its integer fields are scaled
 * into floats, and two sub-blocks are handed to the helper routines. */
void AssetRec_Convert(const void *src, void *dst)
{
    const u8 *from = (const u8 *)src;
    u8 *to = (u8 *)dst;
    f32 percent = 0.01f;
    f32 unit_255 = 0.0039215684f;
    f32 divisor_value;
    u32 flags;

    copy_word(to, from, 0x00);
    copy_float(to, from, 0x04);
    copy_word(to, from, 0x08);
    copy_word(to, from, 0x0c);
    copy_word(to, from, 0x10);
    store_scaled(to, 0x14, from, 0x14, percent);
    copy_word(to, from, 0x18);
    copy_word(to, from, 0x1c);
    copy_word(to, from, 0x20);
    copy_word(to, from, 0x24);
    copy_float(to, from, 0x28);
    store_scaled(to, 0x2c, from, 0x2c, percent);
    copy_float(to, from, 0x30);
    store_scaled(to, 0x34, from, 0x34, percent);
    copy_float(to, from, 0x38);
    copy_float(to, from, 0x3c);

    Color_UnpackRgb(*(const u32 *)(from + 0x40), (ColorRgbF *)(to + 0x40));

    store_scaled(to, 0x4c, from, 0x44, percent);
    Color_UnpackRgb(*(const u32 *)(from + 0x48), (ColorRgbF *)(to + 0x50));

    store_scaled(to, 0x5c, from, 0x4c, percent);
    store_scaled(to, 0x60, from, 0x50, unit_255);
    store_scaled(to, 0x64, from, 0x54, unit_255);

    if (*(const s32 *)(from + 0x58) != 0) {
        divisor_value = (f32)*(const s32 *)(from + 0x58);
        *(f32 *)(to + 0x68) = 65536.0f / divisor_value;
    } else {
        *(f32 *)(to + 0x68) = 0.0f;
    }

    store_scaled(to, 0x6c, from, 0x5c, percent);

    flags = *(const u32 *)from;
    if ((flags & 0x2u) != 0) {
        Mem_Copy(to + 0x70, from + 0x60, 0x4u);
        return;
    }
    Mem_Copy(to + 0x70, from + 0x60, 0x1cu);
}
