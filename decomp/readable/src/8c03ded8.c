#include "game.h"

/* Places viewport `index` among `count` views: its screen rectangle, its HUD area, then its two projections. */
void Viewport_Layout(s32 index, s32 count, s32 first, s32 last, s32 split_mode)
{
    Viewport *vp = &g_viewports[index];
    HudRect *hud = VIEWPORT_HUD(vp);
    s32 width = sh4_ftrc(g_screenWidth);
    s32 height = sh4_ftrc(g_screenHeight);
    s32 margin_left = g_screenMargins[0];
    s32 margin_top = g_screenMargins[1];
    s32 margin_right = g_screenMargins[2];
    s32 margin_bottom = g_screenMargins[3];
    f32 top_f;
    s32 slot = index;
    s32 x;
    s32 y;
    s32 w;
    s32 h;

    /* Two views split along the width when split_mode is 0; more views halve both axes. */
    if (count == 2 && split_mode == 0) {
        width = width >> 1;
    } else if (count >= 2) {
        if (count > 2) {
            width = width >> 1;
        }
        height = height >> 1;
        if (margin_top < 0) {
            margin_top = 0;
        }
    }
    top_f = (f32)margin_top;

    /* With two views, the first and last indices take the first and second slot. */
    if (count == 2) {
        if (first == index) {
            slot = 0;
        } else if (last == index) {
            slot = 1;
        }
    }

    w = width;
    h = height;
    if (count == 1) {
        x = 0;
        y = 0;
        vp->screen_x = x;
        vp->screen_y = y;
        if (g_gameMode > 0) {
            hud->left = (f32)x + 18.0f;
            hud->top = (f32)y + 34.0f;
            hud->right = ((f32)x + (f32)w) - 18.0f;
            hud->bottom = ((f32)y + (f32)h) - 34.0f;
        } else {
            hud->left = (f32)x + (f32)margin_left;
            hud->top = (f32)y + top_f;
            hud->right = ((f32)x + (f32)w) - (f32)margin_right;
            hud->bottom = ((f32)y + (f32)h) - (f32)margin_bottom;
        }
    } else if (count > 2) {
        w = w - 1;
        h = h - 1;
        if (slot == 0) {
            x = 0;
            y = 0;
            vp->screen_x = x;
            vp->screen_y = y;
            hud->left = (f32)x + (f32)margin_left;
            hud->top = ((f32)y + top_f) + 4.0f;
            hud->right = ((f32)x + (f32)w) - 4.0f;
            hud->bottom = ((f32)y + (f32)h) - 4.0f;
        } else if (slot == 1) {
            x = width + 1;
            y = 0;
            vp->screen_x = x;
            vp->screen_y = y;
            hud->left = (f32)x + 4.0f;
            hud->top = ((f32)y + top_f) + 4.0f;
            hud->right = ((f32)x + (f32)w) - (f32)margin_right;
            hud->bottom = ((f32)y + (f32)h) - 4.0f;
        } else if (slot == 2) {
            x = 0;
            y = height + 1;
            vp->screen_x = x;
            vp->screen_y = y;
            hud->left = (f32)x + (f32)margin_left;
            hud->top = (f32)y + 4.0f;
            hud->right = ((f32)x + (f32)w) - 4.0f;
            hud->bottom = ((f32)y + (f32)h) - (f32)margin_bottom;
        } else if (slot == 3) {
            x = width + 1;
            y = height + 1;
            vp->screen_x = x;
            vp->screen_y = y;
            hud->left = (f32)x + 4.0f;
            hud->top = (f32)y + 4.0f;
            hud->right = ((f32)x + (f32)w) - (f32)margin_right;
            hud->bottom = ((f32)y + (f32)h) - (f32)margin_bottom;
        }
    } else {
        if (split_mode != 0) {
            h = h - 1;
            if (slot == 0) {
                x = 0;
                y = 0;
                vp->screen_x = x;
                vp->screen_y = y;
                hud->left = (f32)x + (f32)margin_left;
                hud->top = ((f32)y + top_f) + 4.0f;
                hud->right = ((f32)x + (f32)w) - (f32)margin_right;
                hud->bottom = ((f32)y + (f32)h) - 4.0f;
            } else {
                x = 0;
                y = height + 1;
                vp->screen_x = x;
                vp->screen_y = y;
                hud->left = (f32)x + (f32)margin_left;
                hud->top = (f32)y + 4.0f;
                hud->right = ((f32)x + (f32)w) - (f32)margin_right;
                hud->bottom = ((f32)y + (f32)h) - (f32)margin_bottom;
            }
        } else {
            w = w - 1;
            if (slot == 0) {
                x = 0;
                y = 0;
                vp->screen_x = x;
                vp->screen_y = y;
                hud->left = (f32)x + (f32)margin_left;
                hud->top = ((f32)y + top_f) + 4.0f;
                hud->right = ((f32)x + (f32)w) - 4.0f;
                hud->bottom = ((f32)y + (f32)h) - (f32)margin_bottom;
            } else {
                x = width + 1;
                y = 0;
                vp->screen_x = x;
                vp->screen_y = y;
                hud->left = (f32)x + 4.0f;
                hud->top = ((f32)y + top_f) + 4.0f;
                hud->right = ((f32)x + (f32)w) - (f32)margin_right;
                hud->bottom = ((f32)y + (f32)h) - (f32)margin_bottom;
            }
        }
    }
    vp->screen_w = w;
    vp->screen_h = h;

    /* Main projection, then the 128 x 128 inset whose centre follows the HUD top. */
    Projection_SetPerspective(g_pixelAspect, PROJ_DEFAULT_NEAR, PROJ_DEFAULT_FAR, VIEWPORT_PROJ(vp),
                              vp->screen_x, vp->screen_y, vp->screen_w, vp->screen_h, PROJ_DEFAULT_FOV);
    Projection_SetPerspective(g_pixelAspect, 1.0f, PROJ_DEFAULT_FAR, &vp->inset,
                              vp->screen_w / 2 + vp->screen_x - 64, sh4_ftrc(hud->top), 128, 128,
                              PROJ_DEFAULT_FOV);
}
