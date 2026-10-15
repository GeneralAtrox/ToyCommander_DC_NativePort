#include "game.h"

/* Ends a level without a result: the pause flag and exit code 3. */
static void Level_EndUnrecorded(void)
{
    g_gameFlags |= GAME_FLAG_PAUSED | GAME_FLAG_EXIT_CODE_3;
    g_sceneEndRequest = 0;
}

/* Ends the level the player finished: stores its time in the level record (best times, par time), updates the
 * level progress and the end-of-level text, then sets the exit code. Always returns 0. */
u32 Level_RecordResult(u32 unused_r4, s32 player)
{
    Viewport *vp;
    LevelRecord *record;
    u32 diff;
    u32 minutes;
    u32 seconds;
    u32 centis;
    u32 best_time;
    u32 par_time;
    u32 slot_time;
    s32 rank;
    s32 shift;
    s32 group;
    s32 number;
    s32 state;
    s32 text_id;
    s32 cur_group;

    (void)unused_r4;

    g_parTimeBeaten = 0;
    g_sceneEndTextShown = 0;
    g_levelResultHighlight = -1;

    vp = Viewport_ForPlayer(0, (Viewport *)(uintptr_t)(u32)player);
    if (vp->time_11c < vp->time_118) {
        vp->time_11c = g_gameTime;
    }
    diff = vp->time_11c - vp->time_118;

    if (g_sceneIsGroup9 != 0) {
        Level_EndUnrecorded();
        return 0;
    }

    minutes = 0;
    seconds = 0;
    centis = 0;
    Time_SplitMs(diff, &minutes, &seconds, &centis);
    sprintf(g_levelTimeText, g_strLevelTimeFmt, minutes, seconds, centis);

    if ((g_sceneEndRequest & SCENE_END_SUCCESS) == 0) {
        Level_EndUnrecorded();
        return 0;
    }

    record = &g_levelRecords[g_sceneIndex];

    best_time = (u32)record->unknown_20;
    if (diff < best_time || best_time == 0) {
        record->unknown_20 = (s32)diff;
    }

    /* Insert the time into the five best times, shifting the slower ones down. */
    for (rank = 0; rank < 5; rank++) {
        slot_time = (u32)record->times[rank];
        if (diff >= slot_time && slot_time != 0) {
            continue;
        }
        for (shift = 4; shift > rank; shift--) {
            record->times[shift] = record->times[shift - 1];
            Shc_StrCpyUnaligned(record->names[shift], record->names[shift - 1],
                                (u32)(uintptr_t)record->times);
        }
        record->times[rank] = (s32)diff;
        g_levelResultHighlight = rank;
        break;
    }

    state = Progress_GetLevelState(g_sceneGroup, g_sceneNumber);
    number = g_sceneNumber;
    group = g_sceneGroup;

    if (number < 7 && group < 8) {
        par_time = (u32)record->par_time;
        if (diff < par_time) {
            if (state < LEVEL_STATE_PAR) {
                Progress_RaiseLevelState(group, number, LEVEL_STATE_PAR);
                Progress_UnlockLevels();
            }
            text_id = Scene_GetTextId();
            g_sceneEndTextId = text_id;
            g_sceneEndTextShown = 1;
        } else if (state < LEVEL_STATE_DONE) {
            Progress_RaiseLevelState(group, number, LEVEL_STATE_DONE);
            Progress_UnlockLevels();
        }
    } else {
        if (state < LEVEL_STATE_DONE) {
            Progress_RaiseLevelState(group, number, LEVEL_STATE_DONE);
            Progress_UnlockLevels();
        }
        cur_group = g_sceneGroup;
        if (cur_group == 8 && g_sceneNumber == 2) {
            g_sceneEndTextShown = 0;
            g_bonusWeaponUnlocked = 1;
        } else if (cur_group < 8) {
            text_id = Scene_GetTextId();
            g_sceneEndTextId = text_id;
            g_sceneEndTextShown = 1;
        }
    }

    g_gameFlags |= GAME_FLAG_PAUSED | GAME_FLAG_EXIT_CODE_2;
    g_sceneEndRequest = 0;
    return 0;
}
