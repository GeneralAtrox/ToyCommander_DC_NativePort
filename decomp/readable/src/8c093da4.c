#include "game.h"

/* The bits of a float as an integer. */
static u32 f2u(f32 x) { union { u32 u; f32 f; } v; v.f = x; return v.u; }

/* Classifies the parameter (sign, zero, NaN, infinity) and, for finite classes with
   no flag bits set, passes it through one of the helper functions by class. */
f32 Lib_EvalCos(f32 angle)
{
    u32 frame[2] = {0, 0};  /* frame[0]: the word Lib_MathDivRem writes back; frame[1]: the parameter's bits */
    u32 flags = 0;
    u32 kind;
    f32 value = angle;
    f32 probe = angle;

    frame[1] = f2u(angle);
    if ((s32)frame[1] < 0) {
        flags = 0x8u;
    }

    if (probe != 0.0f) {
        if ((frame[1] & 0x7fffffffu) != 0x7f800000u) {
            if (probe != probe) {
                flags |= 0x1u;
            }
        } else {
            flags |= 0x2u;
        }
    } else {
        flags |= 0x4u;
    }

    if ((flags & 0x3u) == 0) {
        if ((flags & 0x8u) != 0) {
            value = -value;
        }
        probe = *(f32 *)((u8 *)g_strImageDecodeNoName + 0x84);
        value = Lib_MathDivRem(&frame[0], value, probe);

        kind = frame[0] & 0x7u;
        frame[0] = kind;
        if ((kind & 0x1u) != 0) {
            value = *(f32 *)((u8 *)g_strImageDecodeNoName + 0xb4) + value;
        }

        kind = frame[0];
        if (kind == 0x0u || kind == 0x7u) {
            probe = Lib_MathEvalCos(value);
        } else if (kind == 0x1u || kind == 0x2u) {
            probe = Lib_MathEvalSin(value);
            probe = -probe;
        } else if (kind == 0x3u || kind == 0x4u) {
            probe = Lib_MathEvalCos(value);
            probe = -probe;
        } else if (kind == 0x5u || kind == 0x6u) {
            probe = Lib_MathEvalSin(value);
        }
        return probe;
    }

    return *(f32 *)((u8 *)g_strImageDecodeNoName + 0x58);
}
