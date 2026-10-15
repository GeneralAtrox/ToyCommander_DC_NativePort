#include "game.h"

/* Writes the 10-byte "   ---   " separator (with its terminating NUL) to dst. */
static void write_separator(char *dst)
{
    u8 separator[10] = { 0x20, 0x20, 0x20, 0x2d, 0x2d, 0x2d, 0x20, 0x20, 0x20, 0x00 };
    s32 j;

    for (j = 0; j < 10; j++) {
        dst[j] = (char)separator[j];
    }
}

/* Draws the match setup screen: the backdrop, the level, team, option and limit selectors. Their labels come
 * from the text table (the lit level entries, fixed text entries) and from numbers written into label_text. */
void Menu_DrawMatchSetup(void)
{
    const char *labels[22];
    char label_text[22][16];
    s32 count;
    s32 index;
    s32 value;

    Menu_DrawGradient(0xffb9bcdcu, 0xff1031c9u, 0xff04192eu, 150.0f);

    /* Labels of the menu items 1..8 while their progress bit is set. */
    index = 1;
    while (index < 9 && (g_progressMask & (1u << (index - 1))) != 0u) {
        labels[index - 1] = g_textStrings[g_menuItems[index].text_id];
        index++;
    }
    count = index - 1;
    Menu_DrawOptionSelector(&g_matchLevelChoice, count, labels, 0, 600.0f, 133.0f, 0.7f);

    labels[0] = g_textStrings[414];
    labels[1] = g_textStrings[415];
    labels[2] = g_textStrings[416];
    Menu_DrawOptionSelector(&g_teamGame, 3, labels, 1, 600.0f, 193.0f, 0.7f);

    labels[0] = g_textStrings[419];
    labels[1] = g_textStrings[418];
    Menu_DrawOptionSelector(&g_matchOptionChoice, 2, labels, 2, 600.0f, 253.0f, 0.7f);

    /* Row 0 is the separator; rows 1.. are numbers, chosen by the team game setting. */
    write_separator(label_text[0]);
    if (g_teamGame == 1) {
        for (index = 1; index < 5; index++) {
            sprintf(label_text[index], g_strIntFmt, 30 * index);
        }
        value = 180;
        for (index = 5; index < 22; index++) {
            sprintf(label_text[index], g_strIntFmt, value);
            value += 60;
        }
    } else {
        for (index = 1; index <= 10; index++) {
            sprintf(label_text[index], g_strIntFmt, index);
        }
        value = 15;
        for (index = 11; index <= 14; index++) {
            sprintf(label_text[index], g_strIntFmt, value);
            value += 5;
        }
        value = 40;
        for (index = 15; index <= 21; index++) {
            sprintf(label_text[index], g_strIntFmt, value);
            value += 10;
        }
    }

    /* Every row becomes a label. */
    for (index = 0; index < 22; index++) {
        labels[index] = label_text[index];
    }
    Menu_DrawOptionSelector(&g_matchLimitChoice, 22, labels, 3, 600.0f, 313.0f, 0.7f);
}
