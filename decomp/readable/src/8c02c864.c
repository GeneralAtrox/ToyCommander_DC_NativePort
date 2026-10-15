#include "game.h"

/* Draws the gradient background, then the three control option selectors (invert Y for A and B,
 * reverse steer). All three selectors share the same two labels. */
void Menu_DrawControlOptions(void)
{
    const char *labels[2];

    Menu_DrawGradient(0xffb9bcdcu, 0xff1031c9u, 0xff04192eu, 150.0f);

    labels[0] = g_textStrings[493];
    labels[1] = g_textStrings[494];

    Menu_DrawOptionSelector(&g_optInvertYA, 2, labels, 1, 600.0f, 203.0f, 0.7f);
    Menu_DrawOptionSelector(&g_optInvertYB, 2, labels, 2, 600.0f, 263.0f, 0.7f);
    Menu_DrawOptionSelector(&g_optReverseSteer, 2, labels, 3, 600.0f, 323.0f, 0.7f);
}
