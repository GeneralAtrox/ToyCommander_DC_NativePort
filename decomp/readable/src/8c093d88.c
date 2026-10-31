#include "game.h"

/* Scales the result of Lib_ComputeLog(param) by the float stored at offset 0x54 of g_strImageDecodeNoName. */
f32 Lib_StreamScaledFloat(f32 value)
{
    f32 scaled;
    f32 scale;

    scaled = Lib_ComputeLog(value);
    scale = *(const f32 *)((const u8 *)&g_strImageDecodeNoName[0] + 0x54);
    return scale * scaled;
}
