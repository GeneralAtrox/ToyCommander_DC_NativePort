/* Toy Commander's in-between frames (phase D7, PHASE_D_FRAMERATE.md; the kit's runtime/frame_extra.c, --present
 * interp). The simulation keeps the original tick. Game_RunFrame (8c0271f0) calls Game_DrawViewports through
 * game.json "wrap", so a frame that drew the world is known; while that frame waits for its vertical blank, the
 * kit asks for in-between frames, drawn as Game_RunFrame draws its world frame: g_frameBeginFn, the viewports, the
 * screen fade, the shared world when it runs, g_frameEndFn. The kit undoes each one, so they change nothing the
 * next tick sees. Group-9 scenes (each view its own render) get none yet. Each one draws S(n-1) blended to S(n) by
 * alpha (frame_blend.c). */
#include "game.h"
#include "platform.h"

void FrameInterp_DrawViewports(void);
void FrameBlend_Snapshot(void);
void FrameBlend_Apply(f32 alpha);
void FrameBlend_End(void);

static int g_world_drawn;

static int extra_ready(void)
{
    int drawn = g_world_drawn;
    g_world_drawn = 0;
    return drawn && g_frameGroup9 == 0;
}

static int extra_draw(f32 alpha)
{
    if (g_frameBeginFn() == 0) {
        return 0;
    }
    FrameBlend_Apply(alpha);
    Game_DrawViewports();
    FrameBlend_End();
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
    FrameBlend_Snapshot();
    Game_DrawViewports();
    g_world_drawn = 1;
}
