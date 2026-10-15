#include "game.h"

/* Clears the overlay's element, animation, button and draw state back to the defaults. */
void Overlay_ResetAll(void)
{
    Overlay_ClearTexts();

    g_overlayImageCount = 0;
    g_overlayLastKind = OVERLAY_KIND_NONE;
    g_overlayButtonCount = 0;
    g_overlaySelectedButton = 0;
    g_menuChoice = MENU_CHOICE_NONE;
    g_overlayAnimCount = 0;
    g_overlayRectCount = 0;
    g_overlayDrawDiscB = 0;
    g_overlayDrawDiscA = 0;
    g_menuShowExtraModel = 0;
    g_textScrollRequest = 0;
    g_menuShowActorScreen = 0;
    g_menuShowActorScreenText = 0;
    g_menuViewerAnimStarted = 0;
    g_menuFlags = 0;
}
