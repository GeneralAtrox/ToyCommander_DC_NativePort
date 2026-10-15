#include "game.h"

// Writes the decimal digits of value into g_intText, NUL-terminated, and returns it.
// Negative values get no sign: they come out as one byte, value + '0'.
// Digits are split with float division on purpose, so large values round exactly as the original does.
char *Text_FormatInt(s32 value)
{
    u32 digits[16];
    u32 digitCount = 0;
    s32 rest = value;
    f32 ten = 10.0f;
    char *out = g_intText;
    u32 i;

    while (rest >= 10) {
        s32 quotient = sh4_ftrc((f32)rest / ten);
        s32 quotientTimesTen = sh4_ftrc((f32)quotient * ten);

        digits[digitCount] = (u32)rest - (u32)quotientTimesTen;
        digitCount = digitCount + 1;
        rest = quotient;
    }

    *out = (char)((u32)rest + '0');
    out++;

    for (i = digitCount; i > 0; i--) {
        *out = (char)(digits[i - 1] + '0');
        out++;
    }

    *out = '\0';
    return g_intText;
}
