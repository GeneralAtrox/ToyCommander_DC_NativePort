#include "game.h"

/* Moves the viewer list to the entry the slider is on. A new page restarts its animation and the text scroll. */
static void Menu_SelectViewerEntry(void)
{
    s32 index = g_viewerListIndex;

    if (g_menuViewerShownPage == index) {
        return;
    }
    g_menuViewerShownPage = index;
    g_menuViewerAnimStarted = 0;
    g_menuViewerSlot = g_viewerListEntries[index].group - 1;
    g_textScrollPos = 0.0f;
}

/* Draws the front-end frame: the overlays and captions, then the one screen whose g_menuFlags bit is set.
 * Each screen clears its bit as it is drawn; MENU_FLAG_SLOT_BODY stays set. */
void Menu_DrawFrontEnd(void)
{
    u32 flags;
    f32 scroll_before;

    Menu_UpdateVmuLcds();
    if (g_frontEndHidden != 0) {
        return;
    }
    if (g_padMissing != 0) {
        Menu_DrawPadMissing();
    }
    if ((g_menuFlags & MENU_FLAG_SEQUENCE) != 0) {
        Menu_DrawBodySequence();
        return;
    }
    if (g_menuShowExtraModel != 0) {
        Menu_DrawExtraModel();
    }

    if (g_textScrollRequest != 0) {
        scroll_before = g_textScrollPos;
        g_textScrollRequest = 0;
        TextScroll_Draw(&g_textScrollPos);
        if (scroll_before != g_textScrollPos) {
            g_textScrollMoved = 1;
        }
    }

    if (g_menuShowActorScreen != 0) {
        Menu_DrawActorScreen(0);
        g_menuShowActorScreen = 0;
    } else if (g_menuShowActorScreenText != 0) {
        Menu_DrawActorScreen(1);
        g_menuShowActorScreenText = 0;
    }
    if (g_menuShowSlotCaption != 0) {
        Menu_DrawSlotBodyCaption();
    }

    flags = g_menuFlags;
    if ((flags & MENU_FLAG_ACTOR_INFO) != 0) {
        g_menuFlags &= ~MENU_FLAG_ACTOR_INFO;
        Menu_DrawActorInfo();
        return;
    }
    if ((flags & MENU_FLAG_VMU_MESSAGE) != 0) {
        g_menuFlags &= ~MENU_FLAG_VMU_MESSAGE;
        Menu_DrawVmuMessage();
    } else if ((flags & MENU_FLAG_BLANK) != 0) {
        g_menuFlags &= ~MENU_FLAG_BLANK;
        Menu_DrawBlank();
    }

    if ((g_menuFlags & MENU_FLAG_LEVEL_RESULT) == 0 || g_levelResultMode == 0) {
        if ((g_menuFlags & MENU_FLAG_OVERLAY) != 0) {
            g_menuFlags &= ~MENU_FLAG_OVERLAY;
            Menu_DrawOverlay();
        }
    }
    if ((g_menuFlags & MENU_FLAG_SLOT_BODY) != 0) {
        Menu_DrawSlotBody();
    }
    if ((g_menuFlags & MENU_FLAG_LEVEL_RESULT) == 0 && (g_menuFlags & MENU_FLAG_SLOT_VIEWER) != 0) {
        g_menuFlags &= ~MENU_FLAG_SLOT_VIEWER;
        Menu_DrawSlotViewer(g_menuViewerSlot, g_menuViewerAnim);
    } else {
        g_menuViewerAnimStarted = 0;
    }

    flags = g_menuFlags;
    if ((flags & MENU_FLAG_LEVEL_RESULT) != 0) {
        /* clears MENU_FLAG_LEVEL_SELECT, not this bit (as the original does) */
        g_menuFlags &= ~MENU_FLAG_LEVEL_SELECT;
        Menu_DrawLevelResult();
    } else if ((flags & MENU_FLAG_LEVEL_SELECT) != 0) {
        g_menuFlags &= ~MENU_FLAG_LEVEL_SELECT;
        Menu_DrawLevelSelect();
    } else if ((flags & MENU_FLAG_MAIN_MENU) != 0) {
        g_menuFlags &= ~MENU_FLAG_MAIN_MENU;
        Menu_DrawMainMenu();
    } else if ((flags & MENU_FLAG_NAME_ENTRY) != 0) {
        g_menuFlags &= ~MENU_FLAG_NAME_ENTRY;
        NameEntry_Draw();
    } else if ((flags & MENU_FLAG_VMU_FILES) != 0) {
        g_menuFlags &= ~MENU_FLAG_VMU_FILES;
        Menu_DrawVmuFileList();
    } else if ((flags & MENU_FLAG_VMU_SELECT) != 0) {
        g_menuFlags &= ~MENU_FLAG_VMU_SELECT;
        Menu_DrawVmuSelect();
    } else if ((flags & MENU_FLAG_0200) != 0) {
        g_menuFlags &= ~MENU_FLAG_0200;
        Menu_DrawDisplayOptions();
    } else if (g_menuControlsOnce != 0) {
        g_menuControlsOnce = 0;
        Menu_DrawControlOptions();
    } else if ((flags & MENU_FLAG_MARGIN_EDITOR) != 0) {
        g_menuFlags &= ~MENU_FLAG_MARGIN_EDITOR;
        Hud_DrawMarginEditor();
    } else if ((flags & MENU_FLAG_1000) != 0) {
        g_menuFlags &= ~MENU_FLAG_1000;
        Menu_DrawSoundOptions();
    } else if ((flags & MENU_FLAG_PLAYER_SELECT) != 0) {
        g_menuFlags &= ~MENU_FLAG_PLAYER_SELECT;
        Menu_DrawPlayerSelect();
    } else if ((flags & MENU_FLAG_VIEWER_LIST) != 0) {
        Menu_SelectViewerEntry();
        g_menuFlags &= ~MENU_FLAG_VIEWER_LIST;
        Menu_DrawLevelInfo();
    } else if ((flags & MENU_FLAG_MATCH_RESULT) != 0) {
        g_menuFlags &= ~MENU_FLAG_MATCH_RESULT;
        Menu_DrawMatchResult();
    }

    if ((g_menuFlags & MENU_FLAG_VIEWPORT_SCORES) != 0) {
        g_menuFlags &= ~MENU_FLAG_VIEWPORT_SCORES;
        Menu_DrawViewportScores();
    }
    if ((g_menuFlags & MENU_FLAG_ACTOR_POS) != 0) {
        Menu_DrawActorPrompt(1, 1.0f);
    }
    if ((g_menuFlags & MENU_FLAG_CHOICE_ICONS) != 0) {
        g_menuFlags &= ~MENU_FLAG_CHOICE_ICONS;
        Menu_DrawChoiceIcons();
    } else if ((g_menuFlags & MENU_FLAG_HELP_PAGE) != 0) {
        g_menuFlags &= ~MENU_FLAG_HELP_PAGE;
        Menu_DrawHelpPage();
    } else if ((g_menuFlags & MENU_FLAG_10000) != 0) {
        g_menuFlags &= ~MENU_FLAG_10000;
        Menu_DrawMatchSetup();
    }

    if (g_menuShowViewportMessage != 0) {
        Menu_DrawViewportMessage();
        g_menuShowViewportMessage = 0;
    }
    g_menuDrawMarkerNode = 0;
}
