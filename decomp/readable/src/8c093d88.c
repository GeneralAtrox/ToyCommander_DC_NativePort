#include "game.h"

/* Scales the result of fn_8c09a690(param) by the float stored at offset 0x54 of g_strImageDecodeNoName. */
f32 fn_8c093d88(f32 param_fr4)
{
    f32 scaled;
    f32 scale;

    scaled = fn_8c09a690(param_fr4);
    scale = *(const f32 *)((const u8 *)&g_strImageDecodeNoName[0] + 0x54);
    return scale * scaled;
}
