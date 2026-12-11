/* Toy Commander's in-between frames (phase D7, PHASE_D_FRAMERATE.md; the kit's runtime/frame_extra.c, --present
 * interp). The simulation keeps the original tick. Game_RunFrame (8c0271f0) calls Game_DrawViewports and
 * World_UseShared through game.json "wrap", so the frame's kind is known; while that frame waits for its vertical
 * blank, the kit asks for in-between frames, drawn as Game_RunFrame draws that frame:
 * - a world frame: g_frameBeginFn, the viewports, the screen fade, the shared world when it runs, g_frameEndFn;
 * - a menu or pause frame (no world drawn): the pause snapshot or g_frameBeginFn, the shared world (the front end
 *   and its menus), g_frameEndFn. The menus animate from the game clock and advance their animations in the draw,
 *   so the clock is put ahead of the tick by alpha of its step (exact while the menu does not change), never
 *   behind it; what the menu draw consumes is put back first.
 * The kit undoes each one, so they change nothing the next tick sees. In a group-9 scene (local multiplayer) each
 * view is its own render: the views between end with Frame_Finish(0), which the kit draws into the frame without
 * showing it (KM_RENDER_NOFLIP), and the frame ends with Frame_Finish(1), so an in-between frame draws every view and
 * is shown once. Each one draws S(n-1) blended to S(n) by alpha (frame_blend.c). */
#include "game.h"
#include "platform.h"
#include "frame_blend.h"
#include "coop.h"

void FrameInterp_DrawViewports(void);
void FrameInterp_UseShared(void);

static int g_world_drawn;
static int g_menu_frame; /* the frame drew no world: a menu or pause frame */

/* What the menu draw reads and changes as it draws: the front end's data block (S07's globals, g_progressMask up to
 * the VMU bitmaps: the screen bits Menu_DrawFrontEnd clears, the one-shot requests, the scroll, the menu angle) and
 * the material override. Kept from before the tick's draw, so an in-between frame draws the tick's screens again. */
#define MENU_DATA_MAX 0x800u /* the block is 0x768 bytes */

typedef struct MenuShots {
    u8 data[MENU_DATA_MAX];
    u32 bytes;
    u32 override_words[2]; /* g_materialOverride, g_materialOverrideWeight */
} MenuShots;

static MenuShots g_menu_shots;

static void copy_bytes(void *dst, const void *src, u32 n)
{
    for (u32 i = 0; i < n; i++) {
        ((u8 *)dst)[i] = ((const u8 *)src)[i];
    }
}

static void menu_keep(MenuShots *m)
{
    u32 bytes = (u32)((const u8 *)&g_vmuIconBmp - (const u8 *)&g_progressMask);
    m->bytes = bytes <= MENU_DATA_MAX ? bytes : 0u;
    copy_bytes(m->data, (const void *)&g_progressMask, m->bytes);
    copy_bytes(m->override_words, (const void *)&g_materialOverride, sizeof m->override_words);
}

static void menu_put_back(const MenuShots *m)
{
    copy_bytes((void *)&g_progressMask, m->data, m->bytes);
    copy_bytes((void *)&g_materialOverride, m->override_words, sizeof m->override_words);
}

static int extra_ready(void)
{
    int drawn = g_world_drawn;
    g_world_drawn = 0;
    return drawn;
}

/* As Game_RunFrame begins a frame that draws no world. */
static s32 begin_menu_frame(void)
{
    const u32 both = GAME_FLAG_SCENE_STARTED | GAME_FLAG_PAUSE_SNAPSHOT;
    if ((g_gameFlags & both) == both) {
        return Frame_BeginWithSnapshot();
    }
    return g_frameBeginFn();
}

static int extra_draw(f32 alpha)
{
    if (g_menu_frame) {
        if (begin_menu_frame() == 0) {
            return 0;
        }
        menu_put_back(&g_menu_shots);
        FrameBlend_AheadTime(alpha);
        World_UseShared();
        g_frameEndFn();
        return 1;
    }
    if (g_frameBeginFn() == 0) {
        return 0;
    }
    FrameBlend_Apply(alpha);
    Coop_ViewsBegin();
    Game_DrawViewports();
    Coop_ViewsDone();
    FrameBlend_End();
    Screen_UpdateFade();
    if ((g_gameFlags & GAME_FLAG_SHARED_WORLD) != 0) {
        World_UseShared();
    }
    if (g_frameGroup9 != 0) {
        Frame_Finish(1); /* as Game_RunFrame ends a group-9 frame (its first two also draw a spare view: kept) */
    } else {
        g_frameEndFn();
    }
    return 1;
}

/* game.json wrap 8c01937c: Game_RunFrame's call of Game_DrawViewports. */
void FrameInterp_DrawViewports(void)
{
    port_set_extra_draw(extra_draw, extra_ready);
    g_menu_frame = 0;
    FrameBlend_Snapshot(1);
    Coop_ViewsBegin();
    Game_DrawViewports();
    Coop_ViewsDone();
    g_world_drawn = 1;
}

/* game.json wrap 8c027dba: Game_RunFrame's call of World_UseShared, in every frame while the shared world runs. A
 * frame that drew no world is a menu or pause frame: it gets in-between frames too. */
void FrameInterp_UseShared(void)
{
    if (g_frameDrawsWorld == 0) {
        port_set_extra_draw(extra_draw, extra_ready);
        g_menu_frame = 1;
        FrameBlend_Snapshot(0); /* the level world may be gone: only the clock */
        menu_keep(&g_menu_shots);
        World_UseShared();
        g_world_drawn = 1;
        return;
    }
    World_UseShared();
}
