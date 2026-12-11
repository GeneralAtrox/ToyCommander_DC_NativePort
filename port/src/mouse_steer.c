/* Toy Commander's mouse steering (2026-11-12, contract 1.21.0): the kit turns the mouse's movement into player 1's
 * stick while the game asks for it (input_kbm_mouse_steer). The game asks every frame, from player 1's InputMap_Update
 * (8c066598, already wrapped by pad_buttons.c; nothing new is wrapped): on only while a level is played (not an attract
 * demo, right_stick.c's test, until Scene_Finish; g_world is not tested: the input pass runs while it still names
 * the shared world, so the test kept it off in every battle on MAGNUS), the scene runs and is not paused (GAME_FLAG_SCENE_RUNNING set,
 * GAME_FLAG_PAUSED clear), view 0 shows its HUD (no fly-in or briefing camera) and the vehicle view 0 follows is a
 * plane or a helicopter (kinds 11 and 12, the flying toys whose stick Y is pitch). Off everywhere else: menus, the
 * briefing, movies, pause, ground vehicles. R and F keep pitching as before. Log: "mouse steer: on (kind K)" and
 * "mouse steer: off (kind K)" at each change; --kbm-probe 1 adds "steer S kind K" to its lines (right_stick.c). */
#include "game.h"
#include "platform.h"
#include "game_log.h"
#include "right_stick.h"

/* input_kbm_mouse_steer: the kit's switch (base.h, through platform.h; contract 1.21.0). */

static int g_on = -1; /* -1: not asked yet */

int MouseSteer_On(void) { return g_on > 0; }

void MouseSteer_Frame(void)
{
    const Viewport *vp = &g_viewports[0];
    int kind = 0, on = 0;
    if (RightStick_MouseOk() && (g_gameFlags & GAME_FLAG_SCENE_RUNNING) != 0 &&
        (g_gameFlags & GAME_FLAG_PAUSED) == 0 && vp->hud_off == 0 && vp->followed != NULL && vp->followed->desc != NULL) {
        kind = (int)vp->followed->desc->kind;
        on = kind == 11 || kind == 12;
    }
    input_kbm_mouse_steer(on);
    if (on != g_on) {
        g_on = on;
        game_log_line("mouse steer: %s (kind %d)", on ? "on" : "off", kind);
    }
}
