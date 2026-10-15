#include "game.h"

/* Unsigned to float the way the SH-4 code does it: convert as signed, then add 2^32 when the sign bit was set. */
static f32 u32_to_f32(u32 value)
{
    f32 result = (f32)(s32)value;

    if ((s32)value < 0) {
        result = result + 4294967296.0f;
    }
    return result;
}

/* Counts a drawn view down in scene group 9. Frame_Finish(0) runs between two views, not after the last one. */
static s32 end_view_pass(s32 views_left)
{
    if (g_sceneIsGroup9 == 0u) {
        return views_left;
    }
    views_left = views_left - 1;
    if (views_left > 0) {
        Frame_Finish(0);
    }
    return views_left;
}

/* A red flash over the viewport for 250 ticks after its entity was hit; the alpha falls from 128 to 0. */
static void draw_hit_flash(Viewport *vp, Entity *entity)
{
    f32 now;
    f32 hit_end;
    f32 elapsed;
    s32 alpha;
    u32 color;
    f32 x;
    f32 y;
    f32 w;
    f32 h;

    if ((entity->state_flags & ENTITY_STATE_HIT) == 0u) {
        return;
    }
    now = u32_to_f32(g_gameTime);
    hit_end = u32_to_f32(entity->hit_time) + 250.0f;
    if (now > hit_end) {
        return;
    }
    if (entity->ext.b->cam_index != 0 && vp->mount_override == 0) {
        return;
    }

    PvrHeader_Submit(&g_pvrHeaders[12]);
    elapsed = u32_to_f32(g_gameTime - entity->hit_time);
    alpha = sh4_ftrc(Math_LerpProgress(128.0f, 0.0f, 250.0f, elapsed));
    color = 0x00ff0000u | ((u32)alpha << 24);
    x = (f32)vp->screen_x;
    y = (f32)vp->screen_y;
    w = (f32)vp->screen_w;
    h = (f32)vp->screen_h;
    Draw_RectStrip(color, x, y, x + w, y + h);
}

/* In game mode GAME_MODE_PLAYER_VIEWS a white icon pulses with the game clock, 128 pixels in from the HUD's
 * lower right corner. */
static void draw_pulse_icon(Viewport *vp)
{
    HudRect *hud = VIEWPORT_HUD(vp);
    f32 wave;
    s32 alpha;
    u32 color;

    wave = Math_Cos((s32)(g_gameTime * 40u));
    alpha = sh4_ftrc(wave * 127.0f);
    color = COLOR_RGB_MASK | ((u32)(u8)(0x80u + (u32)alpha) << COLOR_ALPHA_SHIFT);
    Hud_DrawIconTinted(TEXTURE_ID_TABLE_B | 9u, color, hud->right - 128.0f, hud->bottom - 128.0f);
}

/* Draws one viewport and returns how many views are still to be drawn. */
static s32 draw_view(s32 view, Viewport *vp, s32 views_left)
{
    Entity *entity;

    if ((vp->flags & VIEWPORT_IN_USE) == 0u) {
        return views_left;
    }
    if (g_sceneIsGroup9 != 0u && views_left < g_viewCount) {
        g_frameBeginFn();
    }
    Viewport_UpdateLockOnForView(view);
    g_currentView = view;
    Viewport_UpdateCamera(view);
    Viewport_UpdateFogZone(vp);

    entity = vp->followed;
    if (entity == 0 || (g_sceneIsGroup9 != 0u && (entity->state_flags & ENTITY_STATE_HALTED) != 0u)) {
        if (g_sceneIsGroup9 == 0u) {
            return views_left;
        }
        Hud_DrawPlayerCard(view);
        return end_view_pass(views_left);
    }

    World_UpdateFrame(0.0f);
    if (vp->hud_off == 0u || vp->unknown_98 != 0u) {
        draw_hit_flash(vp, entity);
        Hud_DrawTargetingForView(view);
        /* The original passes the view index here, not a pointer to the viewport. */
        Hud_DrawViewport((Viewport *)(uintptr_t)(u32)view);
    }
    if (g_gameMode == GAME_MODE_PLAYER_VIEWS) {
        draw_pulse_icon(vp);
    }
    return end_view_pass(views_left);
}

/* Draws the four viewports of the level world. */
void Game_DrawViewports(void)
{
    u32 *header;
    u32 word;
    s32 views_left;
    s32 view;

    g_world = &g_levelWorld;
    header = WORLD_HEADER_WORDS(&g_levelWorld);
    for (word = 0u; word < 3u; word++) {
        g_sharedWorldHead[word] = header[word];
    }
    g_spriteDepthNoAlpha = 0.9999999f;
    g_spriteDepthAlpha = 0.9999999f;

    views_left = g_viewCount;
    TextBox_Draw();
    for (view = 0; view < VIEWPORT_COUNT; view++) {
        views_left = draw_view(view, &g_viewports[view], views_left);
    }
}
