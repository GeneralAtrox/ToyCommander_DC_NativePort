/* Toy Commander's in-between frames (phase D7, PHASE_D_FRAMERATE.md; the kit's runtime/frame_extra.c, --present
 * interp). The simulation keeps the original tick. Game_RunFrame (8c0271f0) calls Game_DrawViewports through
 * game.json "wrap", so a frame that drew the world is known; while that frame waits for its vertical blank, the
 * kit asks for in-between frames, drawn as Game_RunFrame draws its world frame: g_frameBeginFn, the viewports, the
 * screen fade, the shared world when it runs, g_frameEndFn. The kit undoes each one, so they change nothing the
 * next tick sees. Group-9 scenes (each view its own render) get none yet. Blending S(n-1) to S(n) by alpha comes
 * with game.json "interpolate"; until then each in-between frame redraws the tick. */
#include "game.h"
#include "platform.h"

void FrameInterp_DrawViewports(void);

static int g_world_drawn;

static int extra_ready(void)
{
    int drawn = g_world_drawn;
    g_world_drawn = 0;
    return drawn && g_frameGroup9 == 0;
}

static int extra_draw(f32 alpha)
{
    (void)alpha;
    if (g_frameBeginFn() == 0) {
        return 0;
    }
    Game_DrawViewports();
    Screen_UpdateFade();
    if ((g_gameFlags & GAME_FLAG_SHARED_WORLD) != 0) {
        World_UseShared();
    }
    g_frameEndFn();
    return 1;
}

/* game.json wrap 8c01937c: Game_RunFrame's call of Game_DrawViewports. */
void FrameInterp_DrawViewports(void)
{
    port_set_extra_draw(extra_draw, extra_ready);
    Game_DrawViewports();
    g_world_drawn = 1;
}
