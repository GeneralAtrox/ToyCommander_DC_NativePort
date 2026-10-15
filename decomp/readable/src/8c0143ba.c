#include "game.h"

/* The bit pattern of a float, for passing it as a variadic word argument. */
static u32 float_bits(f32 value)
{
    return *(u32 *)&value;
}

/* The name printed for one entry of g_cheatInput: the pad button, "None" for no press, else "Other". */
static const char *cheat_key_name(u32 key)
{
    if (key == PAD_A) {
        return g_strCheatKeyA;
    }
    if (key == PAD_B) {
        return g_strCheatKeyB;
    }
    if (key == PAD_X) {
        return g_strCheatKeyX;
    }
    if (key == PAD_Y) {
        return g_strCheatKeyY;
    }
    if (key == 0) {
        return g_strCheatKeyNone;
    }
    return g_strCheatKeyOther;
}

/* Prints the cheat input count, then the input history as key names on the line below.
 * Returns the y of the line after that. */
f32 Cheat_DebugPrint(f32 x, f32 y)
{
    s32 count;
    char line[40];
    const char prefix[8] = { 'B', 'u', 'f', 'f', 'e', 'r', ':', ' ' };
    f32 next_y;
    u32 i;

    count = g_cheatInputCount;
    Text_Printf(x, y, g_strCheatCodeCount, count, float_bits(y), float_bits(x));
    next_y = y + g_defaultFont.glyph_h;

    for (i = 0; i < 8; i++) {
        line[i] = prefix[i];
    }
    line[8] = '\0';

    for (i = 0; i < CHEAT_CODE_LENGTH; i++) {
        strcat(line, cheat_key_name(g_cheatInput[i]));
    }

    Text_Printf(x, next_y, g_strCheatFmt, line, float_bits(next_y), float_bits(x));
    return next_y + g_defaultFont.glyph_h;
}
