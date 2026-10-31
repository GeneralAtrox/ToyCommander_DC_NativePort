#include "game.h"

/* The bits of a float as an integer (a plain copy, no arithmetic). */
static u32 f2u(f32 x) { union { u32 u; f32 f; } v; v.f = x; return v.u; }

/* Classifies the argument (sign, zero, infinity, NaN), calls the helpers to
   refine the result, and returns it. Constants come from the literal pool. */
f32 Lib_MathEvalSine(f32 radians)
{
    u32 frame[2];             /* frame[0]: code written by Lib_MathDivRem; frame[1]: argument bits */
    u32 value_class = 0;      /* 8 = negative, 4 = zero, 2 = infinity, 1 = NaN */
    u32 one = 1;
    u32 negate = 0;
    u32 saved_r13 = sh4_r(13);
    u32 saved_r14 = sh4_r(14);
    f32 value = radians;
    f32 extra;
    f32 helper_result;
    f32 result;
    u32 code;

    frame[1] = f2u(radians);
    if ((frame[1] & 0x80000000u) != 0) {
        value_class = 8u;
    }
    if (value == 0.0f) {
        value_class |= 4u;
    } else if ((frame[1] & 0x7fffffffu) == 0x7f800000u) {
        value_class |= 2u;
    } else if (value != value) {
        value_class |= one;
    }

    if ((value_class & 3u) != 0) {
        result = *(const f32 *)(g_strImageDecodeNoName + 0x58);
    } else {
        if ((value_class & 8u) != 0) {
            value = -value;
            negate = one;
        } else {
            negate = 0;
        }

        extra = *(const f32 *)(g_strImageDecodeNoName + 0x84);
        sh4_set_r(13, one);
        sh4_set_r(14, negate);
        helper_result = Lib_MathDivRem(frame, value, extra);
        one = sh4_r(13);
        negate = sh4_r(14);

        value = helper_result;
        code = frame[0] & 7u;
        frame[0] = code;
        if ((code & one) != 0) {
            value = *(const f32 *)(g_strImageDecodeNoName + 0xb4) + value;
        }

        result = extra;
        if (code == 0x0u || code == 0x7u) {
            helper_result = Lib_MathEvalSin(value);
            negate = sh4_r(14);
            result = helper_result;
        } else if (code == 0x1u || code == 0x2u) {
            helper_result = Lib_MathEvalCos(value);
            negate = sh4_r(14);
            result = helper_result;
        } else if (code == 0x3u || code == 0x4u) {
            helper_result = Lib_MathEvalSin(value);
            negate = sh4_r(14);
            result = -helper_result;
        } else if (code == 0x5u || code == 0x6u) {
            helper_result = Lib_MathEvalCos(value);
            negate = sh4_r(14);
            result = -helper_result;
        }

        if (negate != 0) {
            result = -result;
        }
    }

    sh4_set_r(13, saved_r13);
    sh4_set_r(14, saved_r14);
    return result;
}
