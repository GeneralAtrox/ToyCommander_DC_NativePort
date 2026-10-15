#include "game.h"

/* Takes a pause press: sets the pause flag and clears the press from the viewport's input map. */
static void TakePausePress(Viewport *vp)
{
    InputMap *input = VIEWPORT_INPUT_MAP(vp);

    g_gameFlags |= GAME_FLAG_CHEAT_10;
    input->pressed &= ~INPUT_ACTION_PAUSE;
}

/* One frame of the running scene: the demo in mode 2, then the players' controls. A pause press in a viewport
 * enters the pause state and skips the controls for this frame. */
void Game_UpdateRunningScene(void)
{
    Viewport *vp;
    s32 i;

    g_world = &g_levelWorld;
    if (g_gameMode > 0) {
        if (g_gameMode == 2) {
            Demo_PlayFrame();
        }
        Players_UpdateControls();
        return;
    }

    if (g_sceneIsGroup9 != 0) {
        for (i = 0; i < VIEWPORT_COUNT; i++) {
            vp = &g_viewports[i];
            if ((vp->flags & VIEWPORT_ACTIVE) != 0 &&
                (VIEWPORT_INPUT_MAP(vp)->pressed & INPUT_ACTION_PAUSE) != 0 &&
                (g_gameFlags & GAME_FLAG_SHARED_WORLD) != 0 &&
                (g_gameFlags & GAME_FLAG_CHEAT_10) == 0) {
                TakePausePress(vp);
                g_savedActiveViewport = g_activeViewport;
                g_activeViewport = vp;
                return;
            }
        }
    } else {
        vp = g_activeViewport;
        if (vp != NULL &&
            (VIEWPORT_INPUT_MAP(vp)->pressed & INPUT_ACTION_PAUSE) != 0 &&
            (g_gameFlags & GAME_FLAG_SHARED_WORLD) != 0 &&
            (g_gameFlags & (GAME_FLAG_EXIT_CODE_2 | GAME_FLAG_EXIT_CODE_3 | GAME_FLAG_CHEAT_10)) == 0) {
            TakePausePress(vp);
            return;
        }
    }

    Players_UpdateControls();
}
