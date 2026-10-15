#include "game.h"

/* Reads one viewport's pad and its input map. The pad status is stored before the map is read. */
static void poll_input(Viewport *vp)
{
    VIEWPORT_PAD_STATUS(vp) = Pad_GetStatus(VIEWPORT_PAD_SLOT(vp));
    (void)InputMap_Update(VIEWPORT_INPUT_MAP(vp));
}

/* A ready pad whose map holds a skip button sets g_startPressed (splash screens). */
static void check_start_held(Viewport *vp)
{
    if (VIEWPORT_PAD_STATUS(vp) != PAD_STATUS_READY) return;
    if (g_startPressed != 0) return;
    if ((VIEWPORT_INPUT_MAP(vp)->held & PAD_SKIP_MASK) != 0) g_startPressed = 1;
}

/* In game mode 2, a ready pad pressing the pause action sets g_startPressed. */
static void check_pause_press(Viewport *vp)
{
    if (g_gameMode != 2) return;
    if (VIEWPORT_PAD_STATUS(vp) != PAD_STATUS_READY) return;
    if (g_startPressed != 0) return;
    if ((VIEWPORT_INPUT_MAP(vp)->held & INPUT_ACTION_PAUSE) != 0) g_startPressed = 1;
}

/* Pauses when a scene is running (0x08), it is not paused yet (0x10) and the game mode is 0. */
static void pause_if_scene_running(void)
{
    if ((g_gameFlags & GAME_FLAG_CHEAT_08) == 0) return;
    if ((g_gameFlags & GAME_FLAG_CHEAT_10) != 0) return;
    if (g_gameMode != 0) return;
    g_gameFlags |= GAME_FLAG_CHEAT_10;
}

/* A viewport whose pad is not ready counts as missing; an unsupported pad also sets the unsupported flag. */
static void flag_pad_problem(Viewport *vp)
{
    if (VIEWPORT_PAD_STATUS(vp) == PAD_STATUS_READY) return;
    g_padMissing = 1;
    if (VIEWPORT_PAD_STATUS(vp) == PAD_STATUS_UNSUPPORTED) g_padUnsupported = 1;
    pause_if_scene_running();
}

/* Only an in-use viewport is checked for a pad problem. */
static void check_active_viewport_pad(Viewport *vp)
{
    if ((vp->flags & VIEWPORT_ACTIVE) == 0) return;
    flag_pad_problem(vp);
}

/* After each poll: the pause check when g_sceneIsGroup9 is 0, the pad check otherwise. */
static void check_after_poll(Viewport *vp)
{
    if (g_sceneIsGroup9 == 0) {
        check_pause_press(vp);
    } else {
        check_active_viewport_pad(vp);
    }
}

/* Makes the first viewport with a ready pad the active viewport. */
static void search_active_viewport(void)
{
    s32 i;
    for (i = 0; i < VIEWPORT_COUNT; i++) {
        if (VIEWPORT_PAD_STATUS(&g_viewports[i]) == PAD_STATUS_READY) {
            g_activeViewport = &g_viewports[i];
            return;
        }
    }
}

/* Launcher mode 1: polls every viewport, checking each for a skip press. */
static void poll_with_skip_check(void)
{
    s32 i;
    Viewport *vp;
    g_startPressed = 0;
    g_padMissing = 0;
    g_padUnsupported = 0;
    for (i = 0; i < VIEWPORT_COUNT; i++) {
        vp = &g_viewports[i];
        poll_input(vp);
        check_start_held(vp);
    }
}

/* Launcher mode 2: polls every viewport. */
static void poll_players(void)
{
    s32 i;
    g_padUnsupported = 0;
    g_padMissing = 0;
    for (i = 0; i < VIEWPORT_COUNT; i++) {
        poll_input(&g_viewports[i]);
    }
}

/* After poll_players: checks the active viewport, or finds one when none is set. */
static void finish_poll(void)
{
    Viewport *active = g_activeViewport;
    if (active == NULL) {
        search_active_viewport();
        return;
    }
    flag_pad_problem(active);
}

/* Other launcher modes: polls every viewport, with the per-viewport checks. */
static void poll_players_with_checks(void)
{
    s32 i;
    Viewport *vp;
    g_startPressed = 0;
    g_padUnsupported = 0;
    g_padMissing = 0;
    for (i = 0; i < VIEWPORT_COUNT; i++) {
        vp = &g_viewports[i];
        poll_input(vp);
        check_after_poll(vp);
    }
}

/* After poll_players_with_checks: only when g_sceneIsGroup9 is 0 and the game is not in mode 2. */
static void finish_poll_with_checks(void)
{
    Viewport *active;
    if (g_sceneIsGroup9 != 0) return;
    if (g_gameMode == 2) return;
    active = g_activeViewport;
    if (active == NULL) {
        search_active_viewport();
        return;
    }
    if (g_useFirstViewport != 0) return;
    flag_pad_problem(active);
}

/* Reads every player's pad and input map, then sets the pad and start flags for the launcher mode. */
void Input_UpdatePlayers(void)
{
    InputHookFn hook;
    s32 mode;

    hook = g_inputHookFn;
    if (hook != NULL) {
        hook(NULL);
    }
    mode = g_launcherMode;
    if (mode == 1) {
        poll_with_skip_check();
    } else if (mode == 2) {
        poll_players();
        finish_poll();
    } else {
        poll_players_with_checks();
        finish_poll_with_checks();
    }
}
