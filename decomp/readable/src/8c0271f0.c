#include "game.h"

/* Calls a frame hook; the original passes one word in r4 (the hooks read it, so it is not a plain FrameHookFn). */
static s32 call_frame_hook(FrameHookFn hook, u32 arg)
{
    return ((s32 (*)(u32))hook)(arg);
}

/* Runs one game frame: input and cheats, quit requests, the pause state, the scene start and end requests,
 * the running scene's update, then the frame's drawing. Returns 1 to quit, the result of the level record when
 * the scene ends, else 0. r8 holds the caller's value again on every exit. */
s32 Game_RunFrame(f32 step, u32 passthrough)
{
    u32 caller_r8 = sh4_r(8);
    /* The second argument of the scene calls: the passthrough value, or the scene path once the file dialog ran
     * (the original leaves the path in that register). */
    u32 scene_arg = passthrough;
    /* The first argument of Level_RecordResult: the value left by the scene code (the callee ignores it). */
    u32 unused_arg = 0;
    s32 group9_on;
    s32 frame_begun;

    Rumble_Update();
    if (g_frameTicks != 0) {
        Cdda_Update();
    }

    if ((g_gameFlags & GAME_FLAG_SHARED_WORLD) != 0) {
        Input_UpdatePlayers();
        if (g_activeViewport != NULL
            && ((g_gameFlags & GAME_FLAG_SCENE_RUNNING) == 0 || (g_gameFlags & GAME_FLAG_PAUSED) != 0)
            && g_launcherMode == 0
            && Cheat_Update(g_activeViewport) != 0) {
            g_activeViewport->input_map->pressed = 0;
            g_activeViewport->input_map->released = 0;
        }
    }

    if ((g_launcherMode != 0 && g_exitRequest != 0) || (g_exitRequest & EXIT_REQUEST_MASK) != 0) {
        Rumble_StopAll();
        sh4_set_r(8, caller_r8);
        return 1;
    }
    if ((g_gameFlags & GAME_FLAG_QUIT) != 0) {
        sh4_set_r(8, caller_r8);
        return 1;
    }

    if ((g_gameFlags & GAME_FLAG_SHARED_WORLD) != 0) {
        SharedWorld_Update();
    } else if (g_activeViewport != NULL && (g_activeViewport->input_map->held & 1u) != 0) {
        sh4_set_r(8, caller_r8);
        return 1;
    }

    if ((g_gameFlags & GAME_FLAG_PAUSED) != 0) {
        if ((g_gameFlags & GAME_FLAG_PAUSE_APPLIED) == 0) {
            Fog_ApplyDefault();
            if (g_renderMode == RENDER_MODE_PVR) {
                Gfx_SetVsyncInterval(1);
            }
            g_gameFlags |= GAME_FLAG_PAUSE_APPLIED;
            Game_EnterPause();
        }
    } else {
        if ((g_gameFlags & GAME_FLAG_PAUSE_SNAPSHOT) != 0) {
            Snapshot_Free();
            g_gameFlags &= ~GAME_FLAG_PAUSE_SNAPSHOT;
        }
        if ((g_gameFlags & GAME_FLAG_PAUSE_APPLIED) != 0) {
            if (g_renderMode == RENDER_MODE_PVR) {
                Gfx_SetVsyncInterval(2);
            }
            g_gameFlags &= ~GAME_FLAG_PAUSE_APPLIED;
            Game_LeavePause();
        }
    }

    if ((g_gameFlags & GAME_FLAG_SCENE_NONE) != 0) {
        Scene_LoadLastMission();
        sh4_set_r(8, 1);
        if (FileDlg_Run(g_strLoadSceneMsg, g_sceneFileFilter, g_scenePath, 2, NULL, 0) == 0) {
            sh4_set_r(8, caller_r8);
            return 1;
        }
        Config_SetString(g_strLastMissionKey, g_scenePath);
        g_gameFlags = (g_gameFlags | GAME_FLAG_SCENE_SET) & ~GAME_FLAG_PAUSED;
        g_gameFlags &= ~GAME_FLAG_SCENE_NONE;
        scene_arg = (u32)(uintptr_t)g_scenePath;
    } else {
        if ((g_gameFlags & GAME_FLAG_SCENE_RUNNING) != 0 && (g_gameFlags & GAME_FLAG_PAUSED) == 0) {
            Game_UpdateRunningScene();
            if ((g_gameFlags & GAME_FLAG_PAUSED) != 0) {
                sh4_set_r(8, caller_r8);
                return 0;
            }
        }
        unused_arg = (u32)(uintptr_t)&g_sceneRestartRequest;
        if (g_sceneRestartRequest != 0) {
            g_sceneRestartRequest = 0;
            sh4_set_r(8, 1);
            Scene_Start(0);
        }
    }

    if ((g_gameFlags & GAME_FLAG_SCENE_SET) != 0) {
        g_gameFlags |= GAME_FLAG_SCENE_RUNNING;
        group9_on = g_sceneIsGroup9 != 0 ? 1 : 0;
        Pvr_SetOption(group9_on);
        unused_arg = (u32)group9_on;
        if (g_renderMode == RENDER_MODE_PVR) {
            Gfx_SetVsyncInterval(2);
        }
        sh4_set_r(8, 1);
        Scene_Start(1);
        g_gameFlags = (g_gameFlags & ~GAME_FLAG_SCENE_SET) | GAME_FLAG_SCENE_STARTED;
    }

    if (g_sceneEndRequest != 0) {
        sh4_set_r(8, caller_r8);
        return (s32)Level_RecordResult(unused_arg, (s32)scene_arg);
    }

    if ((g_gameFlags & GAME_FLAG_SCENE_RUNNING) != 0 && (g_gameFlags & GAME_FLAG_PAUSED) == 0) {
        Scene_Update(step, scene_arg);
    }

    SoundChan_Update();
    if ((g_gameFlags & GAME_FLAG_PAUSED) != 0 && (g_gameFlags & GAME_FLAG_PAUSE_SNAPSHOT) == 0) {
        Snapshot_Take();
        g_gameFlags |= GAME_FLAG_PAUSE_SNAPSHOT;
    }

    /* Choose how the frame begins: a group-9 scene draws its world and may begin extra frames first. */
    if ((g_gameFlags & GAME_FLAG_SCENE_RUNNING) != 0
        && (g_gameFlags & GAME_FLAG_SCENE_STARTED) != 0
        && (g_gameFlags & GAME_FLAG_PAUSE_SNAPSHOT) == 0) {
        g_frameDrawsWorld = 1;
        if (g_sceneIsGroup9 != 0) {
            if (g_frameGroup9 == 0) {
                g_group9ExtraFrames = 2;
            }
            g_frameGroup9 = 1;
            if (g_group9ExtraFrames != 0) {
                call_frame_hook(g_frameBeginFn, g_gameFlags);
                Frame_Finish(0);
            }
        } else {
            g_frameGroup9 = 0;
        }
        frame_begun = call_frame_hook(g_frameBeginFn, g_gameFlags);
    } else {
        g_frameDrawsWorld = 0;
        g_frameGroup9 = 0;
        if ((g_gameFlags & (GAME_FLAG_SCENE_STARTED | GAME_FLAG_PAUSE_SNAPSHOT))
            == (GAME_FLAG_SCENE_STARTED | GAME_FLAG_PAUSE_SNAPSHOT)) {
            frame_begun = Frame_BeginWithSnapshot();
        } else {
            frame_begun = call_frame_hook(g_frameBeginFn, 0x220u);
        }
    }

    if (frame_begun != 0) {
        if (g_frameDrawsWorld != 0) {
            Game_DrawViewports();
            Screen_UpdateFade();
        }
        if ((g_gameFlags & GAME_FLAG_SHARED_WORLD) != 0) {
            World_UseShared();
        }
        if (g_frameGroup9 != 0) {
            if (g_group9ExtraFrames != 0) {
                if (g_viewCount == 3) {
                    Frame_Finish(0);
                    call_frame_hook(g_frameBeginFn, (u32)frame_begun);
                    Hud_DrawSpareViewport();
                }
                g_group9ExtraFrames -= 1;
            }
            Frame_Finish(1);
        } else {
            call_frame_hook(g_frameEndFn, (u32)frame_begun);
        }
    }

    if (g_worldSoundsMuted != 0) {
        g_worldSoundsMuted -= 1;
    }
    sh4_set_r(8, caller_r8);
    return 0;
}
