#include "game.h"

static void Menu_NameEntryInput(InputMap *input);
static void Menu_PlayerSelectInput(void);
static void Menu_VmuFilesInput(InputMap *input);
static void Menu_VmuSelectInput(InputMap *input);
static void Menu_ChoiceIconsInput(InputMap *input);

/* Plays a sound unplaced at full volume. */
static void Menu_PlaySoundDef(const SoundDef *def)
{
    Sound_Play(def, NULL, NULL, NULL, 0.0f, 1);
}

/* The file name prefix of the game's saves: "TOY_COMM." */
static void Menu_VmuPrefix(char *name)
{
    name[0] = 'T';
    name[1] = 'O';
    name[2] = 'Y';
    name[3] = '_';
    name[4] = 'C';
    name[5] = 'O';
    name[6] = 'M';
    name[7] = 'M';
    name[8] = '.';
    name[9] = '\0';
}

/* The fixed settings file name checked on the card. */
static void Menu_VmuSettingsName(char *name)
{
    Menu_VmuPrefix(name);
    name[8] = '.';
    name[9] = 'S';
    name[10] = 'Y';
    name[11] = 'S';
    name[12] = '\0';
}

/* Name entry key press: moves the cursor, or types a character and advances the cursor. */
static void Menu_NameEntryType(s32 key)
{
    s32 cursor = g_nameEntryCursor;

    if (key == 0x26) {
        if (cursor < 2) {
            g_nameEntryCursor = cursor + 1;
        }
        return;
    }
    if (key == 0x25) {
        if (cursor > 0) {
            g_nameEntryCursor = cursor - 1;
        }
        return;
    }
    if (key == 0x24) {
        g_nameEntryName[cursor] = '.';
    } else if (key > 0x19) {
        g_nameEntryName[cursor] = (char)(key + 0x16);
    } else {
        g_nameEntryName[cursor] = (char)(key + 0x41);
    }
    if (cursor == 2) {
        g_nameEntryKeyRow = 4;
        g_nameEntryKeyCol = 5;
    } else if (cursor < 2) {
        g_nameEntryCursor = cursor + 1;
    }
}

/* Reads the menu input of one frame: moves the cursors and sliders, sets g_menuChoice when the player picks
 * an entry, and hands the screens that have their own input to their handlers. */
void Menu_HandleInput(void)
{
    Viewport *viewport;
    InputMap *input;
    s32 *slider;
    u32 flags;
    u32 start_mask;
    s32 start_flag;
    s32 start_only;
    s32 group;
    s32 number;
    s32 quotient;
    u32 prev_mask;
    u32 next_mask;
    u32 progress_bit;
    s32 close;
    f32 volume;

    g_world = &g_sharedWorld;
    viewport = g_activeViewport;
    if (viewport == NULL) {
        return;
    }
    if ((g_exitRequest & 1) != 0) {
        return;
    }
    if (g_pendingSound != 0) {
        if (g_pendingSoundArmed != 0) {
            Menu_PlayCachedSound(g_pendingSound);
            g_pendingSound = 0;
        } else {
            g_pendingSoundArmed = 1;
        }
    }
    if (g_padMissing != 0 || g_menuShowSlotCaption != 0) {
        return;
    }

    input = viewport->input_map;
    if ((g_menuFlags & MENU_FLAG_TIMEOUT_RUNNING) != 0 && input->pressed != 0) {
        g_menuTimeoutAt = g_gameTime + g_menuTimeout;
    }

    flags = g_menuFlags;
    if ((flags & MENU_FLAG_ACTOR_INFO) != 0) {
        if ((flags & MENU_FLAG_ACTOR_INFO_TEXT) != 0) {
            if ((input->pressed & (PAD_UP | PAD_B)) != 0) {
                g_menuChoice = 0;
                return;
            }
            if ((input->pressed & PAD_DOWN) != 0) {
                g_menuChoice = MENU_CHOICE_CANCEL;
                return;
            }
        }
        g_menuChoice = MENU_CHOICE_NONE;
        return;
    }

    if (g_textScrollRequest != 0) {
        return;
    }
    if ((flags & MENU_FLAG_NAME_ENTRY) != 0) {
        Menu_NameEntryInput(input);
        return;
    }
    if ((flags & MENU_FLAG_PLAYER_SELECT) != 0) {
        Menu_PlayerSelectInput();
        return;
    }
    if ((flags & MENU_FLAG_VMU_FILES) != 0) {
        Menu_VmuFilesInput(input);
        return;
    }
    if ((flags & MENU_FLAG_VMU_SELECT) != 0) {
        Menu_VmuSelectInput(input);
        return;
    }
    if ((flags & MENU_FLAG_CHOICE_ICONS) != 0) {
        Menu_ChoiceIconsInput(input);
        return;
    }

    if ((flags & MENU_FLAG_LEVEL_RESULT) == 0) {
        if (g_overlayButtonCount > 0) {
            slider = g_menuSliderValue;
            if ((flags & (MENU_FLAG_VIEWER_LIST | MENU_FLAG_OPTION_SELECTED)) != 0) {
                if ((input->pressed & 0x1100) != 0) {
                    *slider = *slider - 1;
                    if (*g_menuSliderValue < 0) {
                        *g_menuSliderValue = g_menuSliderRange - 1;
                    }
                    Menu_PlayCachedSound(0);
                    g_menuChoice = MENU_CHOICE_NONE;
                    input->pressed = 0;
                    g_menuFlags &= ~MENU_FLAG_OPTION_SELECTED;
                    return;
                }
                if ((input->pressed & 0x2200) != 0) {
                    *slider = *slider + 1;
                    if (*g_menuSliderValue >= g_menuSliderRange) {
                        *g_menuSliderValue = 0;
                    }
                    Menu_PlayCachedSound(0);
                    g_menuChoice = MENU_CHOICE_NONE;
                    input->pressed = 0;
                    g_menuFlags &= ~MENU_FLAG_OPTION_SELECTED;
                    return;
                }
                if ((flags & MENU_FLAG_VIEWER_LIST) != 0 && (input->pressed & (PAD_UP | PAD_B)) != 0) {
                    if (g_menuSliderRange == g_viewerListCount) {
                        group = g_viewerListEntries[g_viewerListIndex].group;
                        number = g_viewerListEntries[g_viewerListIndex].number;
                    } else {
                        quotient = Shc_DivS32((s32)flags, g_viewerListIndex);
                        group = quotient + 1;
                        number = g_viewerListIndex - 7 * quotient + 1;
                    }
                    g_menuRecordGroup = group;
                    g_selectedGroup = group;
                    g_menuRecordIndex = number;
                    g_selectedNumber = number;
                    Menu_PlayCachedSound(1);
                    g_menuChoice = 1;
                    g_menuFlags &= ~MENU_FLAG_OPTION_SELECTED;
                    return;
                }
            } else if ((flags & MENU_FLAG_SLIDER) != 0) {
                if ((input->held & 0x1100) != 0) {
                    *slider = *g_menuSliderValue - 1;
                    if (*g_menuSliderValue <= 0) {
                        *g_menuSliderValue = 0;
                    }
                    g_menuChoice = MENU_CHOICE_NONE;
                    input->pressed = 0;
                    g_menuFlags &= ~MENU_FLAG_SLIDER;
                    return;
                }
                if ((input->held & 0x2200) != 0) {
                    *g_menuSliderValue = *g_menuSliderValue + 1;
                    if (*g_menuSliderValue >= g_menuSliderRange - 1) {
                        *g_menuSliderValue = g_menuSliderRange - 1;
                    }
                    g_menuChoice = MENU_CHOICE_NONE;
                    input->pressed = 0;
                    g_menuFlags &= ~MENU_FLAG_SLIDER;
                    return;
                }
            }

            if ((flags & 0x50) != 0) {
                prev_mask = 0x1100;
                next_mask = 0x2200;
            } else {
                prev_mask = 0x0440;
                next_mask = 0x0880;
            }
            if ((input->pressed & prev_mask) != 0) {
                Menu_PlayCachedSound(0);
                if (g_overlaySelectedButton > 0) {
                    g_overlaySelectedButton = g_overlaySelectedButton - 1;
                } else {
                    g_overlaySelectedButton = g_overlayButtonCount - 1;
                }
            } else if ((input->pressed & next_mask) != 0) {
                Menu_PlayCachedSound(0);
                if (g_overlaySelectedButton >= g_overlayButtonCount - 1) {
                    g_overlaySelectedButton = 0;
                } else {
                    g_overlaySelectedButton = g_overlaySelectedButton + 1;
                }
            }
        } else if ((flags & MENU_FLAG_HELP_PAGE) != 0) {
            if ((input->pressed & 0x1100) != 0) {
                g_helpPage = g_helpPage - 1;
                if (g_helpPage < 0) {
                    g_helpPage = HELP_PAGE_MAX - 1;
                }
                Menu_PlayCachedSound(0);
                g_menuChoice = MENU_CHOICE_NONE;
                input->pressed = 0;
            } else if ((input->pressed & 0x2200) != 0) {
                g_helpPage = g_helpPage + 1;
                if (g_helpPage > HELP_PAGE_MAX - 1) {
                    g_helpPage = 0;
                }
                Menu_PlayCachedSound(0);
                g_menuChoice = MENU_CHOICE_NONE;
                input->pressed = 0;
            }
        }
    }

    flags = g_menuFlags;
    if ((flags & MENU_FLAG_LEVEL_RESULT) != 0) {
        close = 0;
        if (g_menuMuteSelect == 0 &&
            (g_menuNoCancel != 0 || (flags & 0x10000) != 0 || (flags & 0x102400) == 0) &&
            (input->pressed & (PAD_UP | PAD_B)) != 0) {
            close = 1;
        }
        if (close == 0 && (input->pressed & PAD_DOWN) != 0 && g_menuNoCancel == 0) {
            close = 1;
        }
        if (close != 0) {
            g_menuFlags &= ~MENU_FLAG_LEVEL_RESULT;
            if ((input->pressed & PAD_DOWN) != 0) {
                Menu_PlayCachedSound(2);
            } else if ((input->pressed & (PAD_UP | PAD_B)) != 0) {
                Menu_PlayCachedSound(1);
            }
        } else if ((input->pressed & 0x32) != 0) {
            Menu_PlayCachedSound(4);
        }
        g_menuChoice = MENU_CHOICE_NONE;
        g_menuFlags &= ~(MENU_FLAG_SLIDER | MENU_FLAG_OPTION_SELECTED);
        return;
    }

    if ((input->pressed & PAD_A) != 0) {
        if ((g_menuFlags & MENU_FLAG_LEVEL_SELECT) != 0 && (g_menuFlags & MENU_FLAG_LEVEL_RESULT) == 0 &&
            Progress_GetLevelState(g_menuRecordGroup, g_overlaySelectedButton + 1) != 0) {
            Menu_PlayCachedSound(1);
            g_levelResultMode = 1;
            g_menuFlags = (g_menuFlags | MENU_FLAG_LEVEL_RESULT) & ~(MENU_FLAG_SLIDER | MENU_FLAG_OPTION_SELECTED);
            g_menuChoice = MENU_CHOICE_NONE;
            return;
        }
        if (g_menuDrawMarkerNode != 0 && (g_menuFlags & MENU_FLAG_LEVEL_RESULT) == 0) {
            Menu_PlayCachedSound(1);
            g_levelResultMode = 2;
            g_menuFlags = (g_menuFlags | MENU_FLAG_LEVEL_RESULT) & ~(MENU_FLAG_SLIDER | MENU_FLAG_OPTION_SELECTED);
            g_menuChoice = MENU_CHOICE_NONE;
            return;
        }
    }

    start_only = g_menuStartOnly;
    g_menuStartOnly = 0;
    if (start_only != 0) {
        start_flag = 1;
        start_mask = 0x2;
    } else {
        start_flag = 0;
        start_mask = PAD_UP | PAD_B;
    }

    if (g_menuStartCancels != 0 && (g_menuFlags & MENU_FLAG_TIMEOUT_RUNNING) != 0) {
        g_menuStartCancels = 0;
        g_menuChoice = MENU_CHOICE_ABORT;
        Menu_PlayCachedSound(2);
        g_menuFlags &= ~(MENU_FLAG_SLIDER | MENU_FLAG_OPTION_SELECTED);
        return;
    }
    g_menuStartCancels = 0;

    if ((input->pressed & start_mask) != 0) {
        if ((g_menuFlags & MENU_FLAG_HELP_PAGE) != 0) {
            g_controlPreset = g_helpPage;
            Input_ApplyPresetAll(g_helpPage);
        } else if ((g_menuFlags & MENU_FLAG_MATCH_SETUP) != 0) {
            Mem_Zero(g_gameValues, 0x10);
            if (g_teamGame == 1) {
                if (g_matchLimitChoice < 5) {
                    g_matchLimit = g_matchLimitChoice * 30;
                } else {
                    g_matchLimit = (g_matchLimitChoice - 4) * 60 + 120;
                }
            } else if (g_matchLimitChoice < 11) {
                g_matchLimit = g_matchLimitChoice;
            } else if (g_matchLimitChoice < 15) {
                g_matchLimit = (g_matchLimitChoice - 10) * 5 + 10;
            } else {
                g_matchLimit = (g_matchLimitChoice - 14) * 10 + 30;
            }
        }

        flags = g_menuFlags;
        if (g_overlayButtonCount > 0) {
            if ((flags & MENU_FLAG_MAIN_MENU) != 0) {
                progress_bit = 0;
                if (g_overlaySelectedButton >= 0) {
                    progress_bit = 1u << (g_overlaySelectedButton & 31);
                }
                if (((u32)g_progressMask & progress_bit) == 0) {
                    g_menuChoice = MENU_CHOICE_NONE;
                    Menu_PlayCachedSound(4);
                    g_menuFlags &= ~(MENU_FLAG_SLIDER | MENU_FLAG_OPTION_SELECTED);
                    return;
                }
            }
            if ((flags & MENU_FLAG_LEVEL_SELECT) != 0 &&
                Progress_GetLevelState(g_menuRecordGroup, g_overlaySelectedButton + 1) == 0) {
                g_menuChoice = MENU_CHOICE_NONE;
                Menu_PlayCachedSound(4);
                g_menuFlags &= ~(MENU_FLAG_SLIDER | MENU_FLAG_OPTION_SELECTED);
                return;
            }
            if (g_menuMuteSelect == 0 &&
                (g_menuNoCancel != 0 || (flags & 0x10000) != 0 || (flags & 0x102400) == 0)) {
                Menu_PlayCachedSound(1);
            }
            g_menuChoice = g_overlaySelectedButton;
        } else {
            if (g_menuMuteSelect == 0 &&
                (g_menuNoCancel != 0 || (flags & 0x10000) != 0 || (flags & 0x102400) == 0)) {
                Menu_PlayCachedSound(1);
            }
            g_overlaySelectedButton = 0;
            g_menuChoice = 0;
        }
        g_menuFlags &= ~(MENU_FLAG_SLIDER | MENU_FLAG_OPTION_SELECTED);
        return;
    }

    if (start_flag == 0 && (input->pressed & PAD_DOWN) != 0) {
        flags = g_menuFlags;
        if ((flags & MENU_FLAG_HELP_PAGE) != 0) {
            g_helpPage = g_controlPreset;
        } else if ((flags & MENU_FLAG_DISPLAY_OPTIONS) != 0) {
            g_optWidescreen = g_optWidescreenEdit;
            g_optSplitVertical = g_optSplitVerticalEdit;
            Viewports_Layout();
            Display_ApplyWidescreen();
        } else if ((flags & MENU_FLAG_SOUND_OPTIONS) != 0) {
            g_optMusicTrack = g_optMusicTrackEdit;
            g_optMusicVolume = g_optMusicVolumeEdit;
            g_optSoundFx = g_optSoundFxEdit;
            if (g_launcherMode == 0) {
                if (g_optStereo != g_optStereoApplied) {
                    g_optStereoApplied = g_optStereo;
                    Sound_SetStereo(g_optStereo);
                    Sound_ApplyStereo();
                }
                if (g_optStereo == 0) {
                    volume = (f32)g_optMusicVolumeEdit * 1.0f;
                    Cdda_SetVolume((s32)sh4_ftrc(volume));
                } else {
                    Cdda_SetVolume(g_optMusicVolumeEdit);
                }
            }
            Sound_SetEnabled(g_optSoundFx);
        } else if ((flags & MENU_FLAG_MARGIN_EDITOR) != 0) {
            ScreenMargins_ApplyEdit();
        }
        if (g_menuNoCancel == 0) {
            Menu_PlayCachedSound(2);
            g_menuChoice = MENU_CHOICE_CANCEL;
        } else {
            Menu_PlayCachedSound(4);
            g_menuChoice = MENU_CHOICE_NONE;
        }
        g_menuFlags &= ~(MENU_FLAG_SLIDER | MENU_FLAG_OPTION_SELECTED);
        return;
    }

    g_menuChoice = MENU_CHOICE_NONE;
    g_menuFlags &= ~(MENU_FLAG_SLIDER | MENU_FLAG_OPTION_SELECTED);
}

/* Name entry screen: a key-grid cursor types the name, and the name is looked up as a memory card file. */
static void Menu_NameEntryInput(InputMap *input)
{
    VmuDrive *drive;
    char file_name[VMU_FILE_NAME_LEN];
    u32 pressed = input->pressed;
    s32 key;
    s32 exists;

    if ((g_menuFlags & MENU_FLAG_NAME_ALT_TEXT) == 0) {
        drive = Vmu_GetDrive(g_vmuSelectedDrive);
        if ((drive->flags & VMU_DRIVE_READY) == 0) {
            Menu_PlaySoundDef(g_cachedSounds[4]);
            g_menuChoice = MENU_CHOICE_CANCEL;
            return;
        }
    }

    if ((pressed & (PAD_UP | PAD_B)) != 0) {
        g_nameEntryRestartAnim = 1;
        Anim_Start(&g_menuMainModel.node.node, (LibAnimCtrl *)g_menuMainModel.ctrl,
                   g_menuMainModel.anim_b, g_gameTime);
        Menu_PlaySoundDef(g_cachedSounds[1]);
        key = g_nameEntryKey;
        if (key == NAME_ENTRY_KEY_END) {
            g_nameEntryCursor = 0;
            if ((g_menuFlags & MENU_FLAG_NAME_ALT_TEXT) != 0) {
                g_menuChoice = 0;
            } else {
                Menu_VmuPrefix(file_name);
                strcat(file_name, g_nameEntryName);
                exists = Vmu_FileExists(g_vmuSelectedDrive, file_name);
                if (exists != 0) {
                    g_menuChoice = 1;
                } else {
                    Shc_StrCpyUnaligned(g_vmuPlayerName, file_name, (u32)g_vmuSelectedDrive);
                    Save_NewGame();
                    g_menuChoice = 0;
                }
            }
        } else {
            Menu_NameEntryType(key);
        }
    } else if ((pressed & PAD_DOWN) != 0) {
        if (g_menuNoCancel == 0) {
            Menu_PlayCachedSound(2);
        }
        g_menuChoice = MENU_CHOICE_CANCEL;
    } else {
        g_menuChoice = MENU_CHOICE_NONE;
        if ((pressed & 0x1100) != 0) {
            Menu_PlaySoundDef(g_cachedSounds[0]);
            if (g_nameEntryKeyRow == 0) {
                g_nameEntryKeyRow = 6;
            } else {
                g_nameEntryKeyRow = g_nameEntryKeyRow - 1;
            }
        } else if ((pressed & 0x2200) != 0) {
            Menu_PlaySoundDef(g_cachedSounds[0]);
            if (g_nameEntryKeyRow >= 6) {
                g_nameEntryKeyRow = 0;
            } else {
                g_nameEntryKeyRow = g_nameEntryKeyRow + 1;
            }
        }
        if ((pressed & 0x0440) != 0) {
            Menu_PlaySoundDef(g_cachedSounds[0]);
            if (g_nameEntryKeyCol == 0) {
                g_nameEntryKeyCol = 5;
            } else {
                g_nameEntryKeyCol = g_nameEntryKeyCol - 1;
            }
        } else if ((pressed & 0x0880) != 0) {
            Menu_PlaySoundDef(g_cachedSounds[0]);
            if (g_nameEntryKeyCol >= 5) {
                g_nameEntryKeyCol = 0;
            } else {
                g_nameEntryKeyCol = g_nameEntryKeyCol + 1;
            }
        }
        if (g_nameEntryKeyCol == 5 && g_nameEntryKeyRow > 4) {
            g_nameEntryKeyRow = 4;
        }
    }

    g_nameEntryKey = g_nameEntryKeyRow + g_nameEntryKeyCol * 7;
}

/* Player select: each pad joins with UP/B, leaves with DOWN, and then picks a team and an icon. */
static void Menu_PlayerSelectInput(void)
{
    s32 joined_count = 0;
    s32 open_count = 0;
    s32 i;
    s32 j;

    if (g_sceneIsGroup9 != 0) {
        return;
    }
    for (i = 0; i < PLAYER_COUNT; i++) {
        Viewport *viewport = &g_viewports[i];
        PlayerSetup *setup = &g_playerSetups[i];
        InputMap *map = viewport->input_map;
        s32 active = (g_activeViewport == viewport);
        u32 pressed;

        setup->unknown_18 = 0;
        if (setup->state == 0) {
            if (viewport->pad_status == PAD_STATUS_READY) {
                setup->state = 1;
                viewport->flags |= VIEWPORT_ACTIVE;
            }
        } else if (viewport->pad_status != PAD_STATUS_READY) {
            setup->state = 0;
            viewport->flags &= ~VIEWPORT_ACTIVE;
        }
        if (viewport->pad_status == PAD_STATUS_UNSUPPORTED) {
            setup->unknown_18 = 1;
        }
        if (active && setup->state == 1) {
            setup->state = 2;
        }

        if (setup->state != 0) {
            pressed = map->pressed;
            if ((pressed & (PAD_UP | PAD_B)) != 0) {
                Menu_PlaySoundDef(g_cachedSounds[1]);
                if (setup->state < 3) {
                    setup->state = setup->state + 1;
                }
            } else if ((pressed & PAD_DOWN) != 0) {
                if (!active) {
                    if (setup->state > 0) {
                        setup->state = setup->state - 1;
                        Menu_PlaySoundDef(g_cachedSounds[2]);
                    }
                } else {
                    Menu_PlaySoundDef(g_cachedSounds[2]);
                    if (setup->state == 3) {
                        setup->state = 2;
                    } else {
                        g_menuChoice = MENU_CHOICE_CANCEL;
                        for (j = 0; j < PLAYER_COUNT; j++) {
                            g_playerSetups[j].state = 0;
                        }
                    }
                }
            } else if (setup->state == 2) {
                g_menuChoice = MENU_CHOICE_NONE;
                if ((pressed & 0x1100) != 0) {
                    Menu_PlaySoundDef(g_cachedSounds[0]);
                    if (setup->team <= 0) {
                        setup->team = 3;
                    } else {
                        setup->team = setup->team - 1;
                    }
                } else if ((pressed & 0x2200) != 0) {
                    Menu_PlaySoundDef(g_cachedSounds[0]);
                    if (setup->team >= 3) {
                        setup->team = 0;
                    } else {
                        setup->team = setup->team + 1;
                    }
                } else if ((pressed & 0x0440) != 0) {
                    Menu_PlaySoundDef(g_cachedSounds[0]);
                    if (setup->choice <= 0) {
                        setup->choice = 26;
                    } else {
                        setup->choice = setup->choice - 1;
                    }
                } else if ((pressed & 0x0880) != 0) {
                    Menu_PlaySoundDef(g_cachedSounds[0]);
                    if (setup->choice >= 26) {
                        setup->choice = 0;
                    } else {
                        setup->choice = setup->choice + 1;
                    }
                }
            }
        }

        if (setup->state != 2) {
            if (setup->state == 3) {
                joined_count = joined_count + 1;
            }
            open_count = open_count + 1;
        }
    }

    if (joined_count < 1 || open_count < PLAYER_COUNT) {
        return;
    }
    g_menuChoice = 0;
    for (i = 0; i < PLAYER_COUNT; i++) {
        if (g_playerSetups[i].state == 3) {
            g_viewports[i].flags |= VIEWPORT_ACTIVE;
        } else {
            g_viewports[i].flags &= ~VIEWPORT_ACTIVE;
        }
    }
}

/* VMU file list: picks the file under the cursor as the player name, or cancels. */
static void Menu_VmuFilesInput(InputMap *input)
{
    VmuDrive *drive;
    char *file_name;
    u32 pressed = input->pressed;

    drive = Vmu_GetDrive(g_vmuSelectedDrive);
    file_name = g_vmuFileNames[g_vmuFileIndex];
    if ((drive->flags & VMU_DRIVE_READY) == 0) {
        Menu_PlaySoundDef(g_cachedSounds[4]);
        g_menuChoice = MENU_CHOICE_CANCEL;
        return;
    }

    if ((pressed & (PAD_UP | PAD_B)) != 0) {
        Menu_PlaySoundDef(g_cachedSounds[1]);
        if (Str_CompareEntry(file_name, g_textStrings[449]) == 0) {
            g_menuChoice = 0;
            g_vmuPlayerDrive = g_vmuSelectedDrive;
            return;
        }
        g_menuChoice = 1;
        Shc_StrCpyUnaligned(g_vmuPlayerName, file_name + 9, (u32)g_vmuFileIndex);
        g_vmuPlayerDrive = g_vmuSelectedDrive;
        g_nameEntryKeyRow = 4;
        g_nameEntryKeyCol = 5;
        Save_StartLoad();
        return;
    }
    if ((pressed & PAD_DOWN) != 0) {
        if (g_menuNoCancel == 0) {
            Menu_PlaySound(g_cachedSounds[2], 0.0f, NULL, NULL);
        }
        g_menuChoice = MENU_CHOICE_CANCEL;
        return;
    }
    if ((pressed & PAD_A) != 0) {
        if (Str_CompareEntry(file_name, g_textStrings[449]) == 0) {
            Menu_PlaySound(g_cachedSounds[4], 0.0f, NULL, NULL);
            g_menuChoice = MENU_CHOICE_NONE;
            return;
        }
        if (Str_CompareEntry(g_vmuPlayerName, file_name + 9) != 0 ||
            g_vmuSelectedDrive != g_vmuPlayerDrive) {
            Menu_PlaySound(g_cachedSounds[1], 0.0f, NULL, NULL);
            g_menuChoice = 2;
            return;
        }
        Menu_PlaySound(g_cachedSounds[4], 0.0f, NULL, NULL);
        g_menuChoice = MENU_CHOICE_NONE;
        return;
    }

    g_menuChoice = MENU_CHOICE_NONE;
    if ((pressed & 0x0440) != 0) {
        if (g_vmuFileIndex > 0) {
            Menu_PlaySound(g_cachedSounds[0], 0.0f, NULL, NULL);
            g_vmuFileIndex = g_vmuFileIndex - 1;
        }
    } else if ((pressed & 0x0880) != 0) {
        if (g_vmuFileIndex < g_vmuFileCount) {
            Menu_PlaySound(g_cachedSounds[0], 0.0f, NULL, NULL);
            g_vmuFileIndex = g_vmuFileIndex + 1;
        }
    }
}

/* Memory card screen: a drive is chosen and its saved files are listed. */
static void Menu_VmuSelectInput(InputMap *input)
{
    char file_name[VMU_FILE_NAME_LEN];
    char prefix[VMU_FILE_NAME_LEN];
    char settings_name[VMU_FILE_NAME_LEN];
    char temp_name[VMU_FILE_NAME_LEN];
    u32 pressed = input->pressed;
    s32 drive;
    s32 exists;
    s32 found;
    s32 count;
    s32 i;
    s32 free_bytes;

    if ((pressed & (PAD_UP | PAD_B)) != 0) {
        drive = g_vmuSelectedDrive;
        if (drive < 0 || g_vmuSlotUsable[drive] == 0) {
            g_vmuSelectedDrive = -1;
            g_vmuPlayerDrive = -1;
            Menu_PlaySoundDef(g_cachedSounds[4]);
            g_menuChoice = 0;
            return;
        }
        Menu_PlaySoundDef(g_cachedSounds[1]);
        g_menuChoice = 1;
        g_vmuFileCount = 0;
        Menu_VmuSettingsName(settings_name);
        exists = Vmu_FileExists(drive, settings_name);
        Menu_VmuPrefix(prefix);
        found = Vmu_FindFirstFile(drive, file_name);
        while (found == 0) {
            if (strncmp(file_name, prefix, 9) == 0 && Str_CompareEntry(file_name, settings_name) != 0) {
                Shc_StrCpyUnaligned(g_vmuFileNames[g_vmuFileCount], file_name, (u32)found);
                g_vmuFileCount = g_vmuFileCount + 1;
            }
            found = Vmu_FindNextFile(drive, file_name);
            if (g_vmuFileCount >= VMU_FILE_MAX) {
                break;
            }
        }

        /* Sort the names: reverse their order. */
        count = g_vmuFileCount;
        for (i = 0; i < count / 2; i++) {
            Shc_StrCpyUnaligned(temp_name, g_vmuFileNames[i], (u32)i);
            Shc_StrCpyUnaligned(g_vmuFileNames[i], g_vmuFileNames[count - 1 - i], (u32)i);
            Shc_StrCpyUnaligned(g_vmuFileNames[count - 1 - i], temp_name, (u32)i);
        }

        count = g_vmuFileCount;
        if (exists != 0) {
            free_bytes = Vmu_GetFreeBytes(drive);
            if (free_bytes < 0x400) {
                g_vmuFileCount = count - 1;
            } else {
                Shc_StrCpyUnaligned(g_vmuFileNames[count], g_textStrings[449], (u32)drive);
            }
        } else if (count > 0) {
            free_bytes = Vmu_GetFreeBytes(drive);
            if (free_bytes < 0x1400) {
                free_bytes = Vmu_GetFreeBytes(drive);
                if (free_bytes < 0x1000) {
                    g_vmuFileCount = 0;
                } else {
                    g_vmuFileCount = count - 1;
                }
            } else {
                Shc_StrCpyUnaligned(g_vmuFileNames[count], g_textStrings[449], (u32)drive);
            }
        } else {
            free_bytes = Vmu_GetFreeBytes(drive);
            if (free_bytes < 0x1400) {
                g_vmuFileCount = count - 1;
            } else {
                Shc_StrCpyUnaligned(g_vmuFileNames[count], g_textStrings[449], (u32)drive);
            }
        }
        if (g_vmuFileIndex >= g_vmuFileCount) {
            g_vmuFileIndex = 0;
        }
        return;
    }

    if ((pressed & PAD_DOWN) != 0) {
        if (g_menuNoCancel == 0) {
            Menu_PlaySoundDef(g_cachedSounds[2]);
        }
        g_menuChoice = MENU_CHOICE_CANCEL;
        return;
    }

    g_menuChoice = MENU_CHOICE_NONE;
    if ((pressed & 0x1540) != 0) {
        Menu_PlaySoundDef(g_cachedSounds[0]);
        drive = g_vmuSelectedDrive;
        i = 0;
        do {
            drive = drive - 1;
            if (drive < 0) {
                drive = 7;
            }
            i = i + 1;
        } while (i <= 7 && g_vmuSlotUsable[drive] == 0);
        g_vmuSelectedDrive = (g_vmuSlotUsable[drive] == 0) ? -1 : drive;
    } else if ((pressed & 0x2a80) != 0) {
        Menu_PlaySoundDef(g_cachedSounds[0]);
        drive = g_vmuSelectedDrive;
        i = 0;
        do {
            drive = drive + 1;
            if (drive > 7) {
                drive = 0;
            }
            i = i + 1;
        } while (i <= 7 && g_vmuSlotUsable[drive] == 0);
        g_vmuSelectedDrive = drive;
        if (g_vmuSlotUsable[drive] == 0) {
            g_vmuSelectedDrive = -1;
        }
    }
}

/* Choice icons: UP/B picks the language under the cursor, DOWN cancels, and the arrows move the cursor. */
static void Menu_ChoiceIconsInput(InputMap *input)
{
    u32 pressed = input->pressed;

    if ((pressed & (PAD_UP | PAD_B)) != 0) {
        g_menuChoice = g_overlaySelectedButton;
        g_languageCursor = g_overlaySelectedButton;
        g_language = g_overlaySelectedButton;
        g_savedLanguage = g_overlaySelectedButton;
        Text_LoadLanguage(g_language);
        Menu_PlaySound(g_cachedSounds[1], 0.0f, NULL, NULL);
        return;
    }
    if ((pressed & PAD_DOWN) != 0) {
        Menu_PlaySound(g_cachedSounds[2], 0.0f, NULL, NULL);
        g_menuChoice = MENU_CHOICE_CANCEL;
        return;
    }

    g_menuChoice = MENU_CHOICE_NONE;
    if ((pressed & 0x1100) != 0) {
        g_overlaySelectedButton = g_overlaySelectedButton - 1;
        if (g_overlaySelectedButton < 0) {
            g_overlaySelectedButton = g_menuChoiceCount - 1;
        }
    } else if ((pressed & 0x2200) != 0) {
        g_overlaySelectedButton = g_overlaySelectedButton + 1;
        if (g_overlaySelectedButton >= g_menuChoiceCount) {
            g_overlaySelectedButton = 0;
        }
    } else {
        if (g_menuChoiceCount <= 2) {
            return;
        }
        if ((pressed & 0x0880) != 0) {
            g_overlaySelectedButton = g_overlaySelectedButton + 2;
            if (g_overlaySelectedButton >= g_menuChoiceCount) {
                g_overlaySelectedButton = g_overlaySelectedButton - g_menuChoiceCount;
            }
        } else if ((pressed & 0x0440) != 0) {
            g_overlaySelectedButton = g_overlaySelectedButton - 2;
            if (g_overlaySelectedButton < 0) {
                g_overlaySelectedButton = g_overlaySelectedButton + g_menuChoiceCount;
            }
        } else {
            return;
        }
    }
    Menu_PlayCachedSound(0);
}
