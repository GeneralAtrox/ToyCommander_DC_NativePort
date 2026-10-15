#include "game.h"

/* Front-end command dispatcher: most commands set or read one flag, player setup field or menu value. */

/* Joined players (state 3) per team: the number of teams that have at least one. */
static s32 count_joined_teams(void)
{
    s32 count = 0;
    s32 team;
    s32 i;
    for (team = 0; team < PLAYER_COUNT; team++) {
        s32 found = 0;
        for (i = 0; i < PLAYER_COUNT; i++) {
            if (g_playerSetups[i].state == 3 && g_playerSetups[i].team == team) {
                found++;
            }
        }
        if (found != 0) {
            count++;
        }
    }
    return count;
}

/* Clamps each player's state, clears its blue panel and tallies, once per player. */
static void reset_player_setups(void)
{
    s32 i;
    for (i = 0; i < PLAYER_COUNT; i++) {
        PlayerSetup *setup = &g_playerSetups[i];
        setup->value_14 = 1;
        if (setup->state > 2) {
            setup->state = 2;
        }
        setup->blue_panel = 0;
        Mem_Zero(g_playerTallies, (u32)sizeof(g_playerTallies));
    }
}

/* Language index for the masked system config bits; launcher builds only tell French apart. */
static s32 language_for_config(u32 lang_flags)
{
    if (g_launcherMode != 0) {
        if (lang_flags == SYSCFG_LANG_FRENCH) {
            return LANGUAGE_FRENCH;
        }
        return LANGUAGE_ENGLISH;
    }
    switch (lang_flags) {
    case SYSCFG_LANG_ENGLISH:
        return LANGUAGE_ENGLISH;
    case SYSCFG_LANG_FRENCH:
        return LANGUAGE_FRENCH;
    case SYSCFG_LANG_GERMAN:
        return LANGUAGE_GERMAN;
    case SYSCFG_LANG_SPANISH:
        return LANGUAGE_SPANISH;
    default:
        return -1;
    }
}

/* Applies the language from the system config and loads its text. Returns 1 when none matches. */
static s32 apply_config_language(void)
{
    g_language = language_for_config(g_sysConfigFlags & SYSCFG_LANG_MASK);
    g_languageCursor = g_language;
    g_savedLanguage = -1;
    if (g_language < 0) {
        g_language = LANGUAGE_ENGLISH;
        g_languageCursor = 0;
        Text_LoadLanguage(0);
        return 1;
    }
    Text_LoadLanguage(g_language);
    return 0;
}

/* Shows the actor info text in the menu (sprintf output with the layout from the original call). */
static void show_actor_info(s32 actor)
{
    sprintf(g_actorInfoText,
            (const char *)g_playerSetups,
            (u32)(uintptr_t)&g_textScrollPos,
            (u32)(uintptr_t)g_activeViewport,
            (u32)(uintptr_t)g_strActorInfoFmt,
            (u32)(uintptr_t)g_textStrings[468],
            (s32)(actor + 6),
            (u32)(uintptr_t)g_textStrings[469],
            (u32)(uintptr_t)g_textStrings[470],
            (u32)(uintptr_t)g_textStrings[471],
            (u32)(uintptr_t)g_textStrings[472],
            (s32)g_optAltDisplayEdit);
    TextBox_Layout(g_actorInfoText, 50.0f, 150.0f, 590.0f, 400.0f, 1.0f);
}

/* Moves the text scroll position with the viewport's held stick buttons. */
static void text_scroll_follow_input(void)
{
    Viewport *viewport = g_activeViewport;
    if (viewport == NULL) {
        return;
    }
    if ((viewport->input_map->held & 0x880u) != 0) {
        g_textScrollPos += 4.0f;
    } else if ((viewport->input_map->held & 0x440u) != 0) {
        g_textScrollPos -= 4.0f;
    }
}

/* Toggles the front-end hidden flag from the viewport's pressed buttons. */
static void update_front_end_hidden(void)
{
    Viewport *viewport = g_activeViewport;
    if (viewport == NULL) {
        return;
    }
    if (g_frontEndHidden != 0) {
        if (viewport->input_map->pressed != 0) {
            g_frontEndHidden = 0;
        }
    } else if ((viewport->input_map->pressed & 0xcu) == 0xcu) {
        g_frontEndHidden = 1;
    }
}

/* Alt display option: applies the edited value when it was switched off (returns 1 for a switch on). */
static s32 alt_display_commit_off(void)
{
    if (g_optAltDisplayEdit == 0 && g_optAltDisplay == 1) {
        g_optAltDisplay = 0;
        g_optAltDisplayEdit = 0;
        if (g_displayAltMode != 0 && g_renderMode == RENDER_MODE_PVR) {
            Display_SetAltMode(0);
        }
        return 0;
    }
    if (g_optAltDisplayEdit == 1 && g_optAltDisplay == 0) {
        return 1;
    }
    return 0;
}

/* Alt display option: resets the edited value, switching the mode back when it was on. */
static void alt_display_commit_reset(void)
{
    if (g_optAltDisplayEdit == 1 && g_optAltDisplay == 0) {
        g_optAltDisplayEdit = 0;
        g_optAltDisplay = 0;
        return;
    }
    if (g_optAltDisplayEdit != 0) {
        return;
    }
    if (g_optAltDisplay != 1) {
        return;
    }
    g_optAltDisplay = 0;
    g_optAltDisplayEdit = 0;
    if (g_displayAltMode == 0) {
        return;
    }
    if (g_renderMode != RENDER_MODE_PVR) {
        return;
    }
    Display_SetAltMode(0);
}

/* The extra menu model: schedules its next change, or animates it and sets its height. */
static void extra_model_tick(void)
{
    MeshNode *node = &g_menuExtraModel.node.node;
    LibAnimCtrl *ctrl = (LibAnimCtrl *)g_menuExtraModel.ctrl;
    s32 mod;

    if (g_extraModelNextTime == 0) {
        rand();
        mod = (s32)Shc_ModS32((s32)g_extraModelNextTime, (s32)(uintptr_t)g_playerSetups);
        g_extraModelNextTime = g_gameTime + 1000u * ((u32)mod + 10u);
        return;
    }
    if (g_gameTime <= g_extraModelNextTime) {
        return;
    }
    if (g_menuShowExtraModel != 0) {
        if (Anim_Advance(node, g_gameTime) & 1u) {
            g_menuShowExtraModel = 0;
            g_extraModelNextTime = 0;
        }
        return;
    }
    if (rand() % 2 != 0) {
        Anim_Start(node, ctrl, g_menuExtraModel.anim_b, g_gameTime);
    } else {
        Anim_Start(node, ctrl, g_menuExtraModel.anim_a, g_gameTime);
    }
    rand();
    mod = (s32)Shc_ModS32((s32)(uintptr_t)node, (s32)(uintptr_t)ctrl);
    g_menuExtraModel.node.node.xform.pos.y = 80.0f - (f32)mod;
    g_menuShowExtraModel = 1;
}

/* Overlay image 0 fades in from its start time over 3000 ticks; its alpha goes to the tint. */
static void overlay_fade_tint(void)
{
    u32 elapsed;
    f32 frac;

    if (g_overlayImageAnimStart == 0) {
        return;
    }
    elapsed = g_gameTime - g_overlayImageAnimStart;
    frac = (f32)(s32)elapsed;
    if ((s32)elapsed < 0) {
        frac = frac + 4294967300.0f;
    }
    frac = frac * 0.00033333333f;
    if (frac > 1.0f) {
        frac = 1.0f;
        g_overlayImageAnimStart = 0;
    }
    g_overlayImages[0].tint = ((u32)sh4_ftrc(frac * 255.0f) << 24) | 0x00ffffffu;
}

/* Returns 1 and clears the flag when it was set. */
static s32 consume_flag(u32 *flag)
{
    if (*flag != 0) {
        *flag = 0;
        return 1;
    }
    return 0;
}

/* Front-end command dispatcher; returns 1 for the commands that answer yes. */
s32 FrontEnd_CommandB(s32 cmd)
{
    switch (cmd) {
    case 0x3b: case 0x3c: case 0x3d: case 0x3e:
        show_actor_info(cmd);
        return 0;

    case 0x3f: case 0x40: case 0x41:
        return 0;

    case 0x42:
        g_sceneIsGroup9 = 0;
        reset_player_setups();
        return 0;

    case 0x43: case 0x44: case 0x45: case 0x46:
        g_playerSetups[cmd - 0x43].value_14 = 0;
        return 0;

    case 0x47: case 0x48: case 0x49: case 0x4a:
        if (g_matchLimit == 0) {
            return 0;
        }
        if (g_gameValues[cmd - 0x47] >= g_matchLimit) {
            return 1;
        }
        return 0;

    case 0x4b:
        return apply_config_language();

    case 0x4c:
        return count_joined_teams();

    case 0x4d:
        update_front_end_hidden();
        return 0;

    case 0x4e:
        g_textScrollPos = 0.0f;
        TextScroll_Layout(g_textStrings[g_gameValue5], 0, 240.0f, 100.0f, 610.0f, 395.0f, 0.7f);
        return 0;

    case 0x4f:
        text_scroll_follow_input();
        g_textScrollRedraw = 1;
        if ((g_gameFlags & GAME_FLAG_SCENE_RUNNING) != 0) {
            if (g_levelRecords[g_sceneIndex].par_time != 0) {
                g_menuViewerShowRecord = 1;
            }
        } else {
            if (g_levelRecords[g_menuRecordGroup * 8 + g_menuRecordIndex].par_time != 0) {
                g_menuViewerShowRecord = 1;
            }
        }
        return 0;

    case 0x50:
        g_menuShowActorScreen = 1;
        g_menuMuteSelect = 0;
        g_menuNoCancel = 0;
        return 0;

    case 0x51:
        return alt_display_commit_off();

    case 0x52:
        if (g_displayAltMode == 1) {
            return 0;
        }
        if (g_renderMode != RENDER_MODE_PVR) {
            return 0;
        }
        Display_SetAltMode(1);
        return 0;

    case 0x53:
        if (g_displayAltMode == 0) {
            return 0;
        }
        if (g_renderMode != RENDER_MODE_PVR) {
            return 0;
        }
        Display_SetAltMode(0);
        return 0;

    case 0x54:
        if (g_displayAltMode != 1 && g_renderMode == RENDER_MODE_PVR) {
            Display_SetAltMode(1);
        }
        g_optAltDisplay = 1;
        g_optAltDisplayEdit = 1;
        return 0;

    case 0x55:
        if (g_displayAltMode != 0 && g_renderMode == RENDER_MODE_PVR) {
            Display_SetAltMode(0);
        }
        g_optAltDisplay = 0;
        g_optAltDisplayEdit = 0;
        return 0;

    case 0x56:
        alt_display_commit_reset();
        return 0;

    case 0x57:
        return g_altDisplayAtBoot;

    case 0x58:
        return (g_gameFlags & GAME_FLAG_SCENE_RUNNING) != 0;

    case 0x59:
        extra_model_tick();
        return 0;

    case 0x5a:
        Menu_PlayCachedSound(4);
        return 0;

    case 0x5b:
        g_menuShowExtraModel = 0;
        g_extraModelNextTime = 0;
        return 0;

    case 0x5c:
        if (g_menuSliderRange == g_viewerListCount) {
            g_menuViewerSlot = g_viewerListEntries[g_viewerListIndex].group - 1;
        } else {
            g_menuViewerSlot = Shc_DivS32(g_viewerListIndex, (s32)(uintptr_t)&g_menuViewerSlot);
        }
        g_menuViewerAnim = 0;
        g_menuFlags |= MENU_FLAG_SLOT_VIEWER;
        return 0;

    case 0x5d:
        return g_levelRecords[g_sceneIndex].value_00;

    case 0x5e:
        return g_menuRecordGroup;

    case 0x5f:
        return g_menuRecordIndex;

    case 0x61: case 0x62: case 0x63: case 0x64:
        g_playerSetups[cmd - 0x61].value_14 = 1;
        return 0;

    case 0x65:
        g_pendingSound = 6;
        g_pendingSoundArmed = 0;
        return 0;

    case 0x66:
        g_pendingSound = 7;
        g_pendingSoundArmed = 0;
        return 0;

    case 0x67:
        g_menuShowActorScreenText = 1;
        g_menuMuteSelect = 0;
        g_menuNoCancel = 0;
        return 0;

    case 0x68:
        Scene_Select(g_selectedGroup, g_selectedNumber);
        return 0;

    case 0x69:
        g_textScrollPos = 0.0f;
        TextScroll_Layout(g_textStrings[502], 0, 50.0f, 50.0f, 350.0f, 435.0f, 0.7f);
        g_textScrollRequest = 1;
        g_textScrollMoved = 0;
        return 0;

    case 0x6a:
        g_textScrollPos += 1.0f;
        g_textScrollRequest = 1;
        if (g_textScrollMoved != 0) {
            return 1;
        }
        return 0;

    case 0x6b:
        g_menuMuteSelect = 1;
        return 0;

    case 0x6c:
        g_menuNoCancel = 1;
        return 0;

    case 0x6d:
        g_cheatEntryEnabled = 1;
        return 0;

    case 0x6e:
        g_cheatEntryEnabled = 0;
        return 0;

    case 0x6f:
        return g_vmuPlayerDrive < 0;

    case 0x70:
        return consume_flag(&g_cheatCode6Hit);

    case 0x71:
        return consume_flag(&g_cheatCode8Hit);

    case 0x72:
        g_useFirstViewport = 1;
        return 0;

    case 0x73:
        g_useFirstViewport = 0;
        return 0;

    case 0x74:
        return g_optMusicTrackEdit;

    case 0x75:
        return RandomSlot_Pick(g_optMusicTrackEdit);

    case 0x76:
        g_overlayDrawDiscA = 1;
        return 0;

    case 0x77:
        g_overlayDrawDiscB = 1;
        return 0;

    case 0x78:
        g_overlayDrawDiscB = 2;
        return 0;

    case 0x79:
        Screen_WipeOpen();
        return 0;

    case 0x7a:
        Screen_WipeClose();
        return 0;

    case 0x7b: case 0x7c: case 0x7d: case 0x7e:
        g_playerSetups[cmd - 0x7b].value_1c = 1;
        return 0;

    case 0x7f: case 0x80: case 0x81: case 0x82:
        return g_playerSetups[cmd - 0x7f].value_1c;

    case 0x83: case 0x84: case 0x85: case 0x86:
        g_playerSetups[cmd - 0x83].value_1c = 0;
        return 0;

    case 0x87: case 0x88: case 0x89: case 0x8a:
        g_playerSetups[cmd - 0x87].value_20 = 1;
        g_playerSetups[cmd - 0x87].blue_panel = 0;
        return 0;

    case 0x8b: case 0x8c: case 0x8d: case 0x8e:
        return g_playerSetups[cmd - 0x8b].value_20;

    case 0x8f: case 0x90: case 0x91: case 0x92:
        g_playerSetups[cmd - 0x8f].value_20 = 0;
        return 0;

    case 0x93:
        return (s32)(g_exitRequest & 1u);

    case 0x94:
        g_exitRequest = g_exitRequest & 0xfffffffeu;
        g_frontEndHidden = 0;
        if (g_activeViewport != NULL) {
            g_activeViewport->input_map->pressed = 0;
        }
        return 0;

    case 0x95:
        g_menuStartOnly = 1;
        return 0;

    case 0x96:
        if (g_savedActiveViewport == NULL) {
            return 0;
        }
        g_activeViewport = g_savedActiveViewport;
        g_savedActiveViewport = NULL;
        return 0;

    case 0x97:
        g_menuStartCancels = 1;
        return 0;

    case 0x98:
        g_menuDrawMarkerNode = 1;
        return 0;

    case 0x99:
        g_overlayClockStart = g_gameTime;
        return 0;

    case 0x9a:
        g_overlayClockStart = 0;
        return 0;

    case 0x9b:
        g_overlayImageAnimStart = g_gameTime;
        PvrHeader_InitSprite(&g_overlayImages[0].sprite.header, 0, 0, 1u);
        return 0;

    case 0x9c:
        overlay_fade_tint();
        return 0;

    case 0x9d:
        g_overlayImageAnimStart = 0;
        return 0;

    case 0x9e: case 0x9f: case 0xa0: case 0xa1:
        g_playerSetups[cmd - 0x9e].blue_panel = 1;
        return 0;

    case 0xa2:
        g_menuShowViewportMessage = 1;
        return 0;

    default:
        return 0;
    }
}
