#include "game.h"

/* Body sequence screens (9..15) on the 2D slot body: returns -3 while an animation runs. */

/* Screen 9: the body opens. */
static s32 menu_seq_open(void)
{
    u32 animStatus;

    if (g_menuSlotBody2D == NULL) {
        return -3;
    }
    if ((g_menuFlags & MENU_FLAG_SLOT_BODY) == 0 || g_menuSeqState == MENU_SEQ_CLOSING) {
        g_menuSeqState = MENU_SEQ_OPENING;
        Anim_Start((MeshNode *)g_menuSlotBody2D, (LibAnimCtrl *)g_menuSeqCtrl, g_menuSeqAnims[1], g_gameTime);
        g_menuFlags |= MENU_FLAG_SLOT_BODY;
        return -3;
    }
    animStatus = Anim_Advance((MeshNode *)g_menuSlotBody2D, g_gameTime);
    if ((animStatus & 1u) == 0u) {
        return -3;
    }
    if (g_menuSeqState != MENU_SEQ_OPENING && g_menuSeqState != MENU_SEQ_CHANGED) {
        return -3;
    }
    g_menuSeqState = MENU_SEQ_OPEN;
    Anim_Change((MeshNode *)g_menuSlotBody2D, g_menuSeqAnims[2], g_gameTime);
    return -3;
}

/* Screen 10: the body closes. */
static s32 menu_seq_close(void)
{
    u32 animStatus;

    if (g_menuSlotBody2D == NULL) {
        return -3;
    }
    if ((g_menuFlags & MENU_FLAG_SLOT_BODY) == 0) {
        return -3;
    }
    if (g_menuSeqState != MENU_SEQ_CLOSING) {
        g_menuSeqState = MENU_SEQ_CLOSING;
        Anim_Change((MeshNode *)g_menuSlotBody2D, g_menuSeqAnims[0], g_gameTime);
        return -3;
    }
    animStatus = Anim_Advance((MeshNode *)g_menuSlotBody2D, g_gameTime);
    if ((animStatus & 1u) == 0u) {
        return -3;
    }
    g_menuSeqState = MENU_SEQ_IDLE;
    g_menuFlags &= ~MENU_FLAG_SLOT_BODY;
    return -3;
}

/* Screen 11: the body sequence is dropped at once. */
static s32 menu_seq_reset(void)
{
    g_menuSeqState = MENU_SEQ_IDLE;
    g_menuFlags &= ~MENU_FLAG_SLOT_BODY;
    return -3;
}

/* Screens 12..15: change the body to one of the animations g_menuSeqAnims[3..6]. */
static s32 menu_seq_change_anim(s32 screen)
{
    if ((g_menuFlags & MENU_FLAG_SLOT_BODY) == 0) {
        return -3;
    }
    if (g_menuSeqState < MENU_SEQ_OPEN) {
        return -3;
    }
    Anim_Change((MeshNode *)g_menuSlotBody2D,
                g_menuSeqAnims[3 + (screen - MENU_SCREEN_SEQ_ANIM_FIRST)], g_gameTime);
    g_menuSeqState = MENU_SEQ_CHANGED;
    return -3;
}

/* Screen 16: the menu body. While no viewport has a button pressed it plays its open animation (once), and
 * it returns 1 and clears the pressed bits of the active viewport when one is. */
static s32 menu_body_sequence(void)
{
    s32 anyPressed = 0;
    s32 i;
    Viewport *active;

    for (i = 0; i < VIEWPORT_COUNT; i++) {
        if (g_viewports[i].input_map->pressed != 0) {
            anyPressed = 1;
        }
    }
    if (anyPressed == 0) {
        if ((g_menuFlags & MENU_FLAG_SEQUENCE) != 0) {
            return 0;
        }
        g_menuSequence.step = 1;
        Anim_Start((MeshNode *)g_menuSlotBody67, (LibAnimCtrl *)g_menuSeqCtrl, g_menuSequence.anims[0],
                   g_gameTime);
        g_menuFlags |= MENU_FLAG_SEQUENCE;
        return 0;
    }
    g_menuFlags &= ~MENU_FLAG_SEQUENCE;
    active = g_activeViewport;
    if (active != NULL) {
        active->input_map->pressed = 0;
    }
    return 1;
}

/* Screen 18: the level result. Its timeout starts once the screen is shown, and it returns 1 when it is done. */
static s32 menu_level_result(void)
{
    u32 flags;

    g_levelResultMode = 0;
    flags = g_menuFlags;
    if ((flags & MENU_FLAG_TIMEOUT_START) != 0) {
        g_menuTimeoutAt = g_gameTime + g_menuTimeout;
        g_menuFlags = (g_menuFlags & ~MENU_FLAG_TIMEOUT_START) | MENU_FLAG_TIMEOUT_RUNNING;
    } else if ((flags & MENU_FLAG_TIMEOUT_RUNNING) != 0) {
        if (g_gameTime > g_menuTimeoutAt) {
            return -3;
        }
    }
    if (g_levelResultShown == 0) {
        g_menuFlags |= MENU_FLAG_LEVEL_RESULT | MENU_FLAG_OVERLAY;
        g_menuFlags &= ~MENU_FLAG_NAME_ENTRY;
        g_levelResultShown = 1;
        return 0;
    }
    if ((g_menuFlags & MENU_FLAG_LEVEL_RESULT) != 0) {
        g_menuFlags |= MENU_FLAG_OVERLAY;
        return 0;
    }
    g_levelResultShown = 0;
    return 1;
}

/* Screen 22/23: a choice on the selected memory card's screen. -1 when the card is not ready. */
static s32 menu_wait_vmu_drive(u32 flags, s32 *cursor)
{
    VmuDrive *drive = Vmu_GetDrive(g_vmuSelectedDrive);

    if ((drive->flags & VMU_DRIVE_READY) == 0) {
        return -1;
    }
    return Menu_WaitChoice(flags, 0, cursor);
}

/* Screen 26: the slot caption shows for MENU_CAPTION_TIME ms; it returns 1 when the time is up. */
static s32 menu_slot_caption(void)
{
    if (g_menuShowSlotCaption == 0) {
        g_menuShowSlotCaption = g_gameTime;
        g_menuFlags |= MENU_FLAG_OVERLAY;
        Anim_Start((MeshNode *)g_menuSlotBody2D, (LibAnimCtrl *)g_menuSeqCtrl, g_menuSeqAnims[2], g_gameTime);
        return 0;
    }
    if (g_gameTime > g_menuShowSlotCaption + MENU_CAPTION_TIME) {
        g_menuShowSlotCaption = 0;
        return 1;
    }
    g_menuFlags |= MENU_FLAG_OVERLAY;
    return 0;
}

/* Runs menu screen `screen` for one frame. Choice screens return the result of Menu_WaitChoice. */
s32 Menu_RunScreen(s32 screen)
{
    s32 cursor = 0;

    switch (screen) {
    case MENU_SCREEN_HELP:
        return Menu_WaitChoice(MENU_FLAG_HELP_PAGE | MENU_FLAG_OVERLAY, 0, &g_helpCursor);

    case MENU_SCREEN_DISPLAY_OPTIONS:
        return Menu_WaitChoice(MENU_FLAG_DISPLAY_OPTIONS | MENU_FLAG_OVERLAY, 3, &g_displayOptionsCursor);

    case MENU_SCREEN_MARGINS:
        return Menu_WaitChoice(MENU_FLAG_MARGIN_EDITOR | MENU_FLAG_OVERLAY, 4, &g_marginsCursor);

    case MENU_SCREEN_SOUND_OPTIONS:
        if (g_launcherMode == 0) {
            return Menu_WaitChoice(MENU_FLAG_SOUND_OPTIONS | MENU_FLAG_OVERLAY, 3, &g_soundOptionsCursor);
        }
        return Menu_WaitChoice(MENU_FLAG_SOUND_OPTIONS | MENU_FLAG_OVERLAY, 2, &g_soundOptionsCursor);

    case MENU_SCREEN_PLAYER_SELECT:
        return Menu_WaitChoice(MENU_FLAG_PLAYER_SELECT | MENU_FLAG_OVERLAY, 4, &cursor);

    case MENU_SCREEN_LEVEL_LIST:
        g_menuSliderValue = &g_viewerListIndex;
        g_menuSliderRange = MENU_LEVEL_LIST_COUNT;
        return Menu_WaitChoice(MENU_FLAG_VIEWER_LIST | MENU_FLAG_OVERLAY, MENU_LEVEL_LIST_COUNT,
                               &g_viewerListIndex);

    case MENU_SCREEN_MATCH_SETUP:
        return Menu_WaitChoice(MENU_FLAG_MATCH_SETUP | MENU_FLAG_OVERLAY, 4, &cursor);

    case MENU_SCREEN_VIEWER_LIST:
        g_menuSliderValue = &g_viewerListIndex;
        g_menuSliderRange = g_viewerListCount;
        return Menu_WaitChoice(MENU_FLAG_VIEWER_LIST | MENU_FLAG_OVERLAY, g_viewerListCount,
                               &g_viewerListCursor);

    case MENU_SCREEN_SEQ_OPEN:
        return menu_seq_open();

    case MENU_SCREEN_SEQ_CLOSE:
        return menu_seq_close();

    case MENU_SCREEN_SEQ_RESET:
        return menu_seq_reset();

    case MENU_SCREEN_SEQ_ANIM_FIRST:
    case 13:
    case 14:
    case MENU_SCREEN_SEQ_ANIM_LAST:
        return menu_seq_change_anim(screen);

    case MENU_SCREEN_BODY_SEQUENCE:
        return menu_body_sequence();

    case MENU_SCREEN_LEVEL_RESULT:
        return menu_level_result();

    case MENU_SCREEN_VMU_SELECT:
        return Menu_WaitChoice(MENU_FLAG_VMU_SELECT | MENU_FLAG_OVERLAY, 0, &g_vmuSelectCursor);

    case MENU_SCREEN_VMU_FILES:
        return Menu_WaitChoice(MENU_FLAG_VMU_FILES | MENU_FLAG_OVERLAY, 0, &g_vmuFilesCursor);

    case MENU_SCREEN_ACTOR_INFO:
        return Save_RunActorInfo();

    case MENU_SCREEN_VMU_MESSAGE:
        return menu_wait_vmu_drive(MENU_FLAG_VMU_MESSAGE | MENU_FLAG_OVERLAY, &cursor);

    case MENU_SCREEN_BLANK:
        return menu_wait_vmu_drive(MENU_FLAG_BLANK | MENU_FLAG_OVERLAY, &cursor);

    case MENU_SCREEN_LANGUAGE:
        g_menuChoiceCount = MENU_LANGUAGE_COUNT;
        return Menu_WaitChoice(MENU_FLAG_CHOICE_ICONS | MENU_FLAG_OVERLAY, MENU_LANGUAGE_COUNT,
                               &g_languageCursor);

    case MENU_SCREEN_MATCH_RESULT:
        return Menu_WaitChoice(MENU_FLAG_MATCH_RESULT | MENU_FLAG_OVERLAY, 1, &cursor);

    case MENU_SCREEN_SLOT_CAPTION:
        return menu_slot_caption();

    case MENU_SCREEN_OVERLAY:
        return Menu_WaitChoice(MENU_FLAG_OVERLAY, 0, &g_overlayScreenCursor);

    case MENU_SCREEN_CONTROLS:
        g_menuControlsOnce = 1;
        return Menu_WaitChoice(MENU_FLAG_OVERLAY, MENU_CONTROL_ENTRIES, &g_controlsCursor);

    default:
        return -3;
    }
}
