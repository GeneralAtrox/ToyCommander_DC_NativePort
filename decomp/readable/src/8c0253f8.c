#include "game.h"

/* Marks the current scene's level record as showing its par time record, when it has one. */
static void show_record_if_par_time(void)
{
    if (g_levelRecords[g_sceneIndex].par_time != 0) {
        g_menuViewerShowRecord = 1u;
    }
}

/* Front end command dispatcher: answers queries about the players and the scene, or runs one front end action.
 * Commands it does not handle are passed on to FrontEnd_CommandB. */
s32 FrontEnd_Command(s32 cmd)
{
    s32 i;
    s32 j;
    s32 drive;
    s32 result;
    s32 volume;
    char *name;

    switch (cmd) {
    case 0x00:
    case 0x01:
    case 0x02:
    case 0x03:
        if (g_playerSetups[cmd].state == 3) {
            if (g_playerSetups[cmd].value_14 == 0) {
                return -1;
            }
            return g_playerSetups[cmd].choice + 1;
        }
        break;
    case 0x04:
        return (s32)g_sceneIsGroup9;
    case 0x05:
    case 0x06:
    case 0x07:
    case 0x08:
        return g_playerSetups[cmd - 5].team;
    case 0x09:
    case 0x0a:
    case 0x0b:
    case 0x0c:
        if (g_sceneIsGroup9 != 0u) {
            for (i = 0; i < PLAYER_COUNT; i = i + 1) {
                if (g_playerSetups[i].state == 3 && g_playerSetups[i].team == cmd - 9) {
                    return 1;
                }
            }
        }
        break;
    case 0x0d:
        g_sceneIsGroup9 = 0u;
        for (i = 0; i < PLAYER_COUNT; i = i + 1) {
            g_playerSetups[i].state = 0;
            g_playerSetups[i].team = i;
            g_playerSetups[i].value_14 = 1;
            g_playerSetups[i].value_1c = 0;
            g_playerSetups[i].value_20 = 1;
            if (g_activeViewport != &g_viewports[i]) {
                g_viewports[i].flags &= ~VIEWPORT_ACTIVE;
            }
        }
        break;
    case 0x0e:
        return RandomSlot_Pick(g_optMusicTrack);
    case 0x0f:
        if (g_sceneEndTextId != 0) {
            TextScroll_Layout(g_textStrings[g_sceneEndTextId], 0, 240.0f, 110.0f, 610.0f, 395.0f, 0.7f);
        }
        break;
    case 0x10:
        if (g_sceneEndTextId != 0) {
            g_textScrollPos = 0.0f;
            if (g_sceneEndTextShown != 0u) {
                TextScroll_Layout(g_textStrings[g_sceneEndTextId], 0, 240.0f, 150.0f, 610.0f, 395.0f, 0.7f);
            } else {
                result = Progress_GetLevelState(g_sceneGroup, g_sceneNumber);
                TextScroll_Layout(g_textStrings[g_sceneEndTextId], (result > 2) ? 1 : 0,
                                  240.0f, 150.0f, 610.0f, 395.0f, 0.7f);
            }
        }
        break;
    case 0x11:
        return g_matchOptionChoice;
    case 0x12:
        if (g_altDisplayAtBoot == 0) {
            g_optAltDisplay = 0;
            g_optAltDisplayEdit = 0;
            Display_SetAltModeIfChanged(0);
        }
        ScreenMargins_Reset();
        g_helpPage = 0;
        g_controlPreset = 0;
        Input_ApplyPresetAll(0);
        g_optWidescreenEdit = 0;
        g_optWidescreen = 0;
        g_optSplitVerticalEdit = 1;
        g_optSplitVertical = 1;
        Viewports_Layout();
        Display_ApplyWidescreen();
        g_optMusicTrackEdit = 0;
        g_optMusicTrack = 0;
        g_optMusicVolumeEdit = MUSIC_VOLUME_DEFAULT;
        g_optMusicVolume = MUSIC_VOLUME_DEFAULT;
        g_optReverseSteer = 0;
        g_optInvertYB = 0;
        g_optInvertYA = 0;
        if (g_optStereo == 0) {
            volume = sh4_ftrc((f32)g_optMusicVolume * 1.0f);
        } else {
            volume = g_optMusicVolume;
        }
        Cdda_SetVolume(volume);
        Sound_SetEnabled(g_optSoundFx);
        break;
    case 0x13:
        Sound_SetEnabled(g_optSoundFx);
        break;
    case 0x14:
        return Level_GetDescTextId(g_sceneGroup, g_sceneNumber);
    case 0x15:
        return g_matchLevelChoice + 1;
    case 0x16:
        return g_teamGame;
    case 0x17:
        return (s32)g_sceneEndTextShown;
    case 0x18:
        return g_levelResultHighlight;
    case 0x19:
        name = g_levelRecords[g_sceneIndex].names[g_levelResultHighlight];
        name[0] = g_nameEntryName[0];
        name[1] = g_nameEntryName[1];
        name[2] = g_nameEntryName[2];
        name[3] = 0;
        break;
    case 0x1a:
        if (g_vmuSelectedDrive >= 0 && g_vmuFileIndex >= 0) {
            drive = g_vmuSelectedDrive;
            result = Menu_DeleteVmuFile(drive, g_vmuFileNames[g_vmuFileIndex], NULL, NULL);
            if (result != 0) {
                for (j = g_vmuFileIndex; j < g_vmuFileCount; j = j + 1) {
                    Shc_StrCpyUnaligned(g_vmuFileNames[j], g_vmuFileNames[j + 1], 0u);
                }
                g_vmuFileCount = g_vmuFileCount - 1;
            }
        }
        break;
    case 0x1b:
        Shc_StrCpyUnaligned(g_vmuPlayerName, g_nameEntryName, 0u);
        Save_NewGame();
        break;
    case 0x1c:
        if (Save_BuildProgress() != 0) {
            return 1;
        }
        Save_StartSaveProgress();
        break;
    case 0x1d:
        if (Save_BuildSettings() != 0) {
            return 1;
        }
        Save_StartSaveSettings();
        break;
    case 0x1e:
        if (Save_BuildSettings() != 0 && Save_BuildProgress() != 0) {
            return 1;
        }
        Save_StartSaveAll();
        break;
    case 0x1f:
        g_menuFlags |= MENU_FLAG_10000000;
        break;
    case 0x20:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x25:
    case 0x26:
    case 0x27:
        g_menuViewerSlot = cmd - 0x20;
        g_menuViewerAnim = 0;
        g_menuFlags |= MENU_FLAG_SLOT_VIEWER;
        break;
    case 0x28:
        g_menuViewerSlot = 7;
        g_menuViewerAnim = 0;
        g_menuFlags |= MENU_FLAG_SLOT_VIEWER;
        break;
    case 0x29:
    case 0x2a:
    case 0x2b:
    case 0x2c:
    case 0x2d:
    case 0x2e:
    case 0x2f:
        if (g_sceneNumber == 7) {
            g_menuViewerSlot = 7;
            g_menuViewerAnim = 2;
        } else {
            g_menuViewerSlot = cmd - 0x29;
            if (g_sceneEndTextShown == 0u) {
                g_menuViewerAnim = 3;
            } else {
                g_menuViewerAnim = 2;
            }
        }
        g_menuFlags |= MENU_FLAG_SLOT_VIEWER;
        show_record_if_par_time();
        break;
    case 0x30:
        g_menuViewerSlot = 7;
        g_menuViewerAnim = 3;
        g_menuFlags |= MENU_FLAG_SLOT_VIEWER;
        break;
    case 0x31:
        g_menuViewerSlot = 7;
        g_menuViewerAnim = 2;
        g_menuFlags |= MENU_FLAG_SLOT_VIEWER;
        break;
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x36:
    case 0x37:
    case 0x38:
        g_menuViewerAnim = 1;
        g_menuViewerSlot = cmd - 0x32;
        g_menuFlags |= MENU_FLAG_SLOT_VIEWER;
        show_record_if_par_time();
        break;
    case 0x39:
    case 0x3a:
        g_menuViewerSlot = 7;
        g_menuViewerAnim = 1;
        g_menuFlags |= MENU_FLAG_SLOT_VIEWER;
        break;
    default:
        return FrontEnd_CommandB(cmd);
    }
    return 0;
}
