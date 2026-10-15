#include "game.h"

/* One line of the actor text: centred at x 320, shadowed, at depth 0.99. */
static void drawActorLine(const char *text, u32 color, f32 scale, f32 y)
{
    Menu_DrawShadowText(text, 0, 1, color, TEXTBOX_COLOR_SHADOW, 1, scale, 320.0f, y, 0.98999995f);
}

/* Draws the backdrop and the title, then the actor texts when MENU_FLAG_ACTOR_INFO_TEXT is set, then the panel. */
void Menu_DrawActorInfo(void)
{
    Menu_DrawBackdrop();
    Menu_DrawShadowText(g_textStrings[0x1c4], 0, 1, TEXTBOX_COLOR_DEFAULT, TEXTBOX_COLOR_SHADOW, 1,
                        1.0f, 320.0f, 150.0f, 0.98999995f);

    if ((g_menuFlags & MENU_FLAG_ACTOR_INFO_TEXT) != 0u) {
        drawActorLine(g_textStrings[0x1c5], 0xffff0000u, 1.0f, 200.0f);
        drawActorLine(g_textStrings[0x1c6], 0xffff0000u, 0.79999995f, 250.0f);
        drawActorLine(g_textStrings[0x1c7], 0xffff0000u, 0.79999995f, 290.0f);
        drawActorLine(g_textStrings[0x1c8], 0xffff0000u, 0.79999995f, 330.0f);

        Menu_DrawActorPrompt(0, 1.0f);

        Menu_DrawShadowText(g_textStrings[0x199], 0, 4, TEXTBOX_COLOR_DEFAULT, TEXTBOX_COLOR_SHADOW, 1,
                            0.59999996f, (f32)(g_menuActors.x + 0x32), (f32)(g_menuActors.y + 0x3c),
                            0.98999995f);
        Menu_DrawShadowText(g_textStrings[0x19a], 0, 0, TEXTBOX_COLOR_DEFAULT, TEXTBOX_COLOR_SHADOW, 1,
                            0.59999996f, (f32)(g_menuActors.x + 0x37), (f32)(g_menuActors.y + 0x3c),
                            0.98999995f);
    }

    Draw_BeginFlatAlpha();
    Draw_FlatRect(0x7fffffffu, 40.0f, 100.0f, 600.0f, 370.0f, 0.0001f);
}
