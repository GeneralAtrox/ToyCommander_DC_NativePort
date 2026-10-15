#include "game.h"

/* Draws the message naming the active viewport, if the active viewport is one of g_viewports. */
void Menu_DrawViewportMessage(void)
{
    char message[64];
    s32 index;

    for (index = 0; index < VIEWPORT_COUNT; index++) {
        if (&g_viewports[index] == g_activeViewport) {
            sprintf(message, g_strViewportMsgFmt, g_textStrings[468], index + 1);
            break;
        }
    }
    Menu_DrawShadowText(message, 0, 1u, TEXTBOX_COLOR_DEFAULT, 0xffff6600u, 1, 0.79999995f, 320.0f, 80.0f, 0.9999f);
}
