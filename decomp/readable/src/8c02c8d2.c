#include "game.h"

/* Draws the display options screen: a background gradient, then the widescreen and split-screen selectors. */
void Menu_DrawDisplayOptions(void)
{
    const char *labels[2];

    Menu_DrawGradient(0xffb9bcdcu, 0xff1031c9u, 0xff04192eu, 150.0f);

    labels[0] = g_textStrings[178];
    labels[1] = g_textStrings[179];
    Menu_DrawOptionSelector(&g_optWidescreenEdit, 2, labels, 0, 600.0f, 143.0f, 0.7f);

    labels[0] = g_textStrings[181];
    labels[1] = g_textStrings[180];
    Menu_DrawOptionSelector(&g_optSplitVerticalEdit, 2, labels, 2, 600.0f, 263.0f, 0.7f);
}
