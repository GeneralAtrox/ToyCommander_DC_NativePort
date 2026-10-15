#include "game.h"

/* A tick count as a float. Counts above 2^31 (negative as s32) are taken as unsigned. */
static f32 HelpPage_TicksToFloat(u32 ticks)
{
    f32 value = (f32)(s32)ticks;

    if ((s32)ticks < 0) {
        value = value + 4294967296.0f;
    }
    return value;
}

/* Draws the help page: the disc and the panel, then the six text lines of the page and the page number.
 * After a page change the page fades in over 300 ticks and the panel's hold runs for 1500 ticks; fadeLeft
 * and holdLeft are the fractions of those times still to go (1.0 at the change, 0.0 when done). */
void Menu_DrawHelpPage(void)
{
    MenuAnimModel *model = &g_helpModel;
    OverlaySprite *panel = &g_menuPanelSprite;
    Vec2 discCenter = g_helpDiscCenter;
    s32 savedWidescreen;
    const s32 *row;
    char pageText[32];
    u32 now;
    f32 fadeLeft;
    f32 holdLeft;
    f32 fade150;
    f32 fade200;
    f32 leftEdge;
    f32 rightEdge;
    f32 textX;
    f32 listX;
    u32 alpha;
    s32 fitToScreen;

    Draw_DiscOpaque(&discCenter, 0xffb9bcdcu, 0xff1031c9u, 0xff04192eu, 300.0f, 400.0f);

    savedWidescreen = g_optWidescreen;
    g_optWidescreen = 0;
    Display_ApplyWidescreen();

    Menu_SetupLight(0x2aaa);
    Menu_SetPerspective(20, 60, 560, 400, 4000);
    Camera_SetOrbit(&model->node.node.xform.pos, 0x2c77, 0x3fff, 0, 550.0f);

    now = g_gameTime;
    if (g_helpPage != g_helpPageShown) {
        g_helpPageFadeEnd = now + 300;
        g_helpPageHoldEnd = now + 1500;
        fadeLeft = 1.0f;
        holdLeft = 1.0f;
        if ((g_helpModelAnimResult & 3) != 0) {
            if (g_helpPage - g_helpPageShown == 1 || (g_helpPage == 0 && g_helpPageShown == 15)) {
                Menu_StartAnim(&model->node.node, (LibAnimCtrl *)model->ctrl, model->anim_b, g_gameTime);
            } else {
                Menu_StartAnim(&model->node.node, (LibAnimCtrl *)model->ctrl, model->anim_a, g_gameTime);
            }
        }
        g_helpPageShown = g_helpPage;
    } else {
        if (g_helpPageFadeEnd > now) {
            if (g_helpPageFadeEnd - now > 300) {
                g_helpPageFadeEnd = now + 300;
            }
            fadeLeft = HelpPage_TicksToFloat(g_helpPageFadeEnd - now) * 0.0033333332f;
        } else {
            fadeLeft = 0.0f;
        }
        if (g_helpPageHoldEnd > now) {
            if (g_helpPageHoldEnd - now > 1500) {
                g_helpPageHoldEnd = now + 1500;
            }
            holdLeft = HelpPage_TicksToFloat(g_helpPageHoldEnd - now) * 0.00066666666f;
        } else {
            holdLeft = 0.0f;
        }
    }

    g_helpModelAnimResult = Anim_Advance(&model->node.node, g_gameTime);
    MeshNode_DrawShared(&model->node.node, ANIM_CTRL_POSES(model->ctrl));

    /* The panel's alpha grows as the hold runs down: 0 at the change, 191 when done. */
    alpha = (u32)sh4_ftrc(191.0f - holdLeft * 191.0f) << 24;
    Draw_BeginFlatAlpha();

    fade150 = fadeLeft * 150.0f;
    fade200 = fadeLeft * 200.0f;
    leftEdge = 150.0f - fade150;
    rightEdge = fade200 + 450.0f;
    listX = fade200 + 455.0f;
    textX = 145.0f - fadeLeft * 165.0f;

    Draw_FlatRect(alpha, 150.0f - fade150, 170.0f, 200.0f, 175.0f, 0.97999996f);
    Draw_FlatRect(alpha, leftEdge, 232.0f, 215.0f, 237.0f, 0.97999996f);
    Draw_FlatRect(alpha, 215.0f, 110.0f - fadeLeft * 110.0f, 220.0f, 147.0f, 0.97999996f);
    Draw_FlatRect(alpha, 380.0f, 90.0f - fadeLeft * 90.0f, 385.0f, 147.0f, 0.97999996f);
    Draw_FlatRect(alpha, 392.0f, 175.0f, rightEdge, 180.0f, 0.97999996f);
    Draw_FlatRect(alpha, 417.0f, 195.0f, rightEdge, 200.0f, 0.97999996f);
    Draw_FlatRect(alpha, 385.0f, 225.0f, 390.0f, 240.0f, 0.97999996f);
    Draw_FlatRect(alpha, 390.0f, 235.0f, rightEdge, 240.0f, 0.97999996f);
    Draw_FlatRect(alpha, 362.0f, 205.0f, 367.0f, 260.0f, 0.97999996f);
    Draw_FlatRect(alpha, 367.0f, 255.0f, rightEdge, 260.0f, 0.97999996f);
    Draw_FlatRect(alpha, 297.0f, 289.0f, 303.0f, fade150 + 350.0f, 0.97999996f);

    row = g_helpPageTexts[g_helpPage];
    fitToScreen = (fadeLeft == 0.0f);

    Menu_DrawShadowText(g_textStrings[168], 0, 4, TEXTBOX_COLOR_DEFAULT, TEXTBOX_COLOR_SHADOW,
                        fitToScreen, 0.5f, textX, 165.0f, 0.98999995f);
    Menu_DrawShadowText(g_textStrings[169], 0, 4, TEXTBOX_COLOR_DEFAULT, TEXTBOX_COLOR_SHADOW,
                        fitToScreen, 0.5f, textX, 227.0f, 0.98999995f);
    Menu_DrawShadowText(g_textStrings[174], 0, 1, TEXTBOX_COLOR_DEFAULT, TEXTBOX_COLOR_SHADOW,
                        fitToScreen, 0.5f, 300.0f, fade150 + 355.0f, 0.98999995f);
    Menu_DrawShadowText(g_textStrings[row[0]], 0, 1, TEXTBOX_COLOR_DEFAULT, TEXTBOX_COLOR_SHADOW,
                        fitToScreen, 0.5f, 217.0f, 90.0f - fadeLeft * 140.0f, 0.98999995f);
    Menu_DrawShadowText(g_textStrings[row[1]], 0, 1, TEXTBOX_COLOR_DEFAULT, TEXTBOX_COLOR_SHADOW,
                        fitToScreen, 0.5f, 382.0f, 70.0f - fadeLeft * 120.0f, 0.98999995f);
    Menu_DrawShadowText(g_textStrings[row[2]], 0, 0, TEXTBOX_COLOR_DEFAULT, TEXTBOX_COLOR_SHADOW,
                        fitToScreen, 0.5f, listX, 170.0f, 0.98999995f);
    Menu_DrawShadowText(g_textStrings[row[3]], 0, 0, TEXTBOX_COLOR_DEFAULT, TEXTBOX_COLOR_SHADOW,
                        fitToScreen, 0.5f, listX, 190.0f, 0.98999995f);
    Menu_DrawShadowText(g_textStrings[row[4]], 0, 0, TEXTBOX_COLOR_DEFAULT, TEXTBOX_COLOR_SHADOW,
                        fitToScreen, 0.5f, listX, 230.0f, 0.98999995f);
    Menu_DrawShadowText(g_textStrings[row[5]], 0, 0, TEXTBOX_COLOR_DEFAULT, TEXTBOX_COLOR_SHADOW,
                        fitToScreen, 0.5f, listX, 250.0f, 0.98999995f);

    Menu_DrawSprite(panel, panel->texture, TEXTBOX_COLOR_WHITE, 0, 30.0f, 300.0f, 90.0f, 360.0f, 0.98999995f);
    Menu_DrawSprite(panel, panel->texture, TEXTBOX_COLOR_WHITE, 0, 610.0f, 300.0f, 550.0f, 360.0f, 0.98999995f);

    /* "Page N" line: the format's arguments are a text string and the 1-based page number. */
    sprintf(pageText, g_strHelpPageFmt, g_textStrings[462], g_helpPage + 1);
    Menu_DrawShadowText(pageText, 0, 0, 0xffff6600u, TEXTBOX_COLOR_SHADOW, 1, 0.7f, 40.0f, 420.0f, 0.98999995f);

    g_optWidescreen = savedWidescreen;
    Display_ApplyWidescreen();
}
