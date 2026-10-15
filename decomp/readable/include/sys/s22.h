/* S22: front-end logic (menu choices, screens, commands from the scripts), level progress and records,
 * options, the VMU save system, viewport layout, the sound channel ports and small runtime helpers. */
#ifndef S22_H
#define S22_H

#include "s22_save.h"

/* ---- g_menuFlags bits S22 uses that s07.h does not define (s07.h has the other MENU_FLAG_*) ---- */
#define MENU_FLAG_TIMEOUT_RUNNING 0x00000002u /* g_menuTimeoutAt is a deadline: Menu_WaitChoice times out */
#define MENU_FLAG_TIMEOUT_START 0x00000004u   /* Menu_SetTimeout armed a timeout; the next wait starts it */
#define MENU_FLAG_ANIMS_WAITING 0x00000008u   /* Menu_WaitOverlayAnims waits for g_overlayAnimsEndTime */
#define MENU_FLAG_OPTION_SELECTED 0x00000400u /* Menu_DrawOptionSelector drew the selected option */

/* g_menuChoice: set by Menu_HandleInput when the player picks a menu entry (>= 0: its index) */
#define MENU_CHOICE_NONE (-1)
#define MENU_CHOICE_CANCEL (-2)      /* back button; Menu_WaitChoice resets it */
#define MENU_CHOICE_ABORT (-3)       /* kept until the screen changes */

/* Menu_WaitChoice results (a choice returns its index + 1) */
#define MENU_WAIT_TIMEOUT (-3)
#define MENU_WAIT_ABORT (-2)
#define MENU_WAIT_CANCEL (-1)
#define MENU_WAIT_NONE 0

/* Menu_WaitOverlayAnims results */
#define MENU_ANIMS_WAITING 0
#define MENU_ANIMS_DONE 1
#define MENU_ANIMS_CHOICE 2          /* a choice was made before the animations ended */

/* Menu_RunScreen screen ids (the script's ScriptOp_RunScreen argument) */
#define MENU_SCREEN_HELP 1
#define MENU_SCREEN_DISPLAY_OPTIONS 2 /* Menu_DrawDisplayOptions (s07.h MENU_FLAG_DISPLAY_OPTIONS) */
#define MENU_SCREEN_MARGINS 3
#define MENU_SCREEN_SOUND_OPTIONS 4   /* Menu_DrawSoundOptions (MENU_FLAG_SOUND_OPTIONS) */
#define MENU_SCREEN_PLAYER_SELECT 5
#define MENU_SCREEN_LEVEL_LIST 6      /* slider over all 49 levels, g_viewerListIndex */
#define MENU_SCREEN_MATCH_SETUP 7     /* Menu_DrawMatchSetup (MENU_FLAG_MATCH_SETUP) */
#define MENU_SCREEN_VIEWER_LIST 8     /* slider over g_viewerListEntries */
#define MENU_SCREEN_SEQ_OPEN 9        /* menu body sequence: open (g_menuSeqState) */
#define MENU_SCREEN_SEQ_CLOSE 10
#define MENU_SCREEN_SEQ_RESET 11
#define MENU_SCREEN_SEQ_ANIM_FIRST 12 /* 12..15: change to g_menuSeqAnims[3 + id - 12] */
#define MENU_SCREEN_SEQ_ANIM_LAST 15
#define MENU_SCREEN_BODY_SEQUENCE 16
#define MENU_SCREEN_LEVEL_RESULT 18
#define MENU_SCREEN_VMU_SELECT 19
#define MENU_SCREEN_VMU_FILES 20
#define MENU_SCREEN_ACTOR_INFO 21     /* Save_RunActorInfo */
#define MENU_SCREEN_VMU_MESSAGE 22
#define MENU_SCREEN_BLANK 23
#define MENU_SCREEN_LANGUAGE 24
#define MENU_SCREEN_MATCH_RESULT 25
#define MENU_SCREEN_SLOT_CAPTION 26   /* shows the slot caption for MENU_CAPTION_TIME ms */
#define MENU_SCREEN_OVERLAY 27
#define MENU_SCREEN_CONTROLS 28       /* Menu_DrawControlOptions once (g_menuControlsOnce) */
#define MENU_CAPTION_TIME 5000

/* g_menuSeqState: the menu body sequence of screens 9..15 */
#define MENU_SEQ_IDLE 0
#define MENU_SEQ_OPENING 1
#define MENU_SEQ_CLOSING 2
#define MENU_SEQ_OPEN 3
#define MENU_SEQ_CHANGED 4

/* Menu_WaitChoice flags/count pairs of the thin wrappers */
#define MENU_MAIN_ENTRIES 9          /* Menu_RunMainMenu */
#define MENU_LEVEL_ENTRIES 7         /* Menu_RunLevelSelect */
#define MENU_LEVEL_LIST_COUNT 49     /* MENU_SCREEN_LEVEL_LIST slider range */
#define MENU_CONTROL_ENTRIES 4       /* three options and "done" */
#define MENU_LANGUAGE_COUNT 4

/* ---- Level progress: g_progressFlags[group - 1] holds 2 bits per level number ---- */
#define LEVEL_STATE_LOCKED 0
#define LEVEL_STATE_OPEN 1
#define LEVEL_STATE_DONE 2
#define LEVEL_STATE_PAR 3            /* finished within the par time */
#define LEVEL_STATE_BITS 2
#define LEVEL_STATE_MASK 3u
#define LEVEL_GROUP_COUNT 8          /* group 8 uses the word of group 7 */
#define LEVEL_BONUS_NUMBER 7         /* Progress_IsBonusLevelDone: level 7 of a group */
#define LEVEL_TEXT_NAME_BASE 0x1d    /* Level_GetTextId: (group - 1) * 8 + number + base */
#define LEVEL_TEXT_DESC_BASE 0x63    /* Level_GetDescTextId */
#define LEVEL_RECORD_TIMES 5         /* LevelRecord.times */

/* Level_RecordResult ends the level with g_gameFlags |= GAME_FLAG_CHEAT_10 (s06.h; the pause bit) and
 * GAME_FLAG_EXIT_CODE_2 (s09.h) after recording, or GAME_FLAG_EXIT_CODE_3 when g_sceneEndRequest bit 0 is clear. */

/* ---- Options ---- */
#define CD_VOLUME_MAX 127
#define MUSIC_VOLUME_DEFAULT 0x69
#define WIDESCREEN_ASPECT 1.3333333f /* Display_ApplyWidescreen scale (0.75f when turned off) */
#define LANGUAGE_ENGLISH 0           /* g_language, from SYSCFG_LANG_* */
#define LANGUAGE_FRENCH 1
#define LANGUAGE_GERMAN 2
#define LANGUAGE_SPANISH 3

/* ---- Viewport layout (Viewport_Layout split_mode, g_optSplitVertical) ---- */
#define VIEWPORT_FLAGS_SCALED 0xbu   /* Viewports_ScaleAspect scales viewports with any of these flags */

/* ---- Launcher kiosk mode ---- */
#define LAUNCHER_IDLE_TIME 90000     /* App_CheckLauncherExit: ms without input */
#define LAUNCHER_EXIT_IDLE 4         /* App_CheckLauncherExit result after the idle time */

/* Viewer list entry (g_viewerListEntries): a finished level the viewer can show. */
typedef struct ViewerListEntry {
    s32 group;                       /* 0x00: 1..7 */
    s32 number;                      /* 0x04: 1..7 */
} ViewerListEntry; /* 8 bytes */
#define VIEWER_LIST_MAX 3            /* entries between 0x8c0a611c and g_viewerListCount */

#endif
