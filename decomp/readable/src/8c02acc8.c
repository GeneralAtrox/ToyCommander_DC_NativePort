#include "game.h"

/* Draws the name-entry keyboard: 5 rows of 7 keys, the four special keys below them, and the three letters of
 * the name, the one under the cursor in the hilite colour. */
void NameEntry_DrawKeyboard(u32 argb, u32 hilite_argb, f32 x, f32 depth)
{
    char label[2];
    TextFont *font;
    s32 row;
    s32 col;
    s32 index;
    s32 cursor;
    s32 key;
    f32 key_x;
    f32 key_y;
    f32 special_x;
    f32 special_y;
    f32 name_x;
    f32 name_y;

    g_nameEntryKeyboardDrawn = 1;

    /* Each key's label counts up from 'A' and wraps from 'Z' back to '0'. */
    label[0] = 'A';
    label[1] = '\0';

    for (row = 0; row < 5; row++) {
        key_y = sh4_fmac(40.0f, (f32)row, x);
        key_y = key_y + 120.0f;
        for (col = 0; col < 7; col++) {
            key_x = (f32)col * 40.0f;
            key_x = key_x - x;
            key_x = key_x + 200.0f;
            NameEntry_DrawKey(argb, hilite_argb, 7 * row + col, 1, label, key_x, key_y, depth);
            label[0] = (char)(label[0] + 1);
            if (label[0] > 'Z') {
                label[0] = '0';
            }
        }
    }

    /* row is 5 here: the special keys sit on the line below the grid. */
    special_y = sh4_fmac(40.0f, (f32)row, x);
    special_y = special_y + 120.0f;
    special_x = 200.0f - x;

    NameEntry_DrawKey(argb, hilite_argb, 0x23, 1, g_strKeyNine, special_x, special_y, depth);
    NameEntry_DrawKey(argb, hilite_argb, 0x24, 1, g_strKeyDot, special_x + 40.0f, special_y, depth);
    NameEntry_DrawKey(argb, hilite_argb, 0x25, 1, g_strKeyLeft, special_x + 80.0f, special_y, depth);
    NameEntry_DrawKey(argb, hilite_argb, 0x26, 1, g_strKeyRight, special_x + 120.0f, special_y, depth);
    NameEntry_DrawKey(argb, hilite_argb, NAME_ENTRY_KEY_END, 0, g_textStrings[165], special_x + 160.0f,
                      special_y, depth);

    name_y = x + 390.0f;
    font = g_overlayFont;
    cursor = g_nameEntryCursor;
    key = g_nameEntryKey;
    for (index = 0; index < NAME_ENTRY_NAME_LEN; index++) {
        if (index == cursor && key != NAME_ENTRY_KEY_END) {
            Font_SetColor(font, hilite_argb);
        } else {
            Font_SetColor(font, argb);
        }
        Font_Select(font, 1.5f, 0.0f, 0.0f);
        label[0] = g_nameEntryName[index];
        name_x = (f32)index * 40.0f;
        name_x = name_x - x;
        name_x = name_x + 280.0f;
        Font_DrawTextRotated(0, 1, label, name_x, name_y, depth);
    }
}
