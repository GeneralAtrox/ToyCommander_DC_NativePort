#include "game.h"

/* Converts a u32 to f32 as the original does: a signed convert, plus 2^32 when the top bit is set. */
static f32 u32_to_f32(u32 value)
{
    f32 result = (f32)(s32)value;

    if ((s32)value < 0) {
        result = result + 4294967296.0f;
    }
    return result;
}

/* Animation length: the two values at the node's data (words 0x5c and 0x930, both through Anim_SumInfoA) blended
 * by the factor at 0x934, truncated to an integer. */
s32 Anim_GetLength(MeshNode *node)
{
    u8 *anim;
    u32 start_addr;
    u32 end_addr;
    u32 start_value;
    u32 end_value;
    f32 blend;
    f32 length;

    if (node == NULL) {
        return 0;
    }
    anim = node->data_38;
    if (anim == NULL) {
        return 0;
    }
    start_addr = *(u32 *)(anim + 0x5c);
    if (start_addr == 0) {
        return 0;
    }
    start_value = Anim_SumInfoA((const AnimFile *)(uintptr_t)start_addr);
    end_addr = *(u32 *)(anim + 0x930);
    if (end_addr == 0) {
        return (s32)start_value;
    }
    end_value = Anim_SumInfoA((const AnimFile *)(uintptr_t)end_addr);
    blend = *(f32 *)(anim + 0x934);
    length = sh4_fmac(blend, u32_to_f32(start_value), u32_to_f32(end_value) * (1.0f - blend));
    if (length > 2147483648.0f) {
        length = length - 4294967296.0f;
    }
    return (s32)sh4_ftrc(length);
}
