#include "game.h"

/* Absolute value by comparison, as the marker placement needs it. */
static f32 abs_f32(f32 x)
{
    return (x < 0.0f) ? -x : x;
}

/* Nonzero when a projected point is outside the rectangle at the HUD's left/top corner, screen_w by screen_h. */
static int outside_hud(Viewport *vp, const ScreenPoint *pt)
{
    HudRect *hud;

    hud = VIEWPORT_HUD(vp);
    if (hud->left > pt->x) {
        return 1;
    }
    if (hud->top > pt->y) {
        return 1;
    }
    if (pt->x > hud->left + (f32)vp->screen_w) {
        return 1;
    }
    if (pt->y > hud->top + (f32)vp->screen_h) {
        return 1;
    }
    return 0;
}

/* The HUD edge that other's unit gets a marker on: 0 top, 1 bottom, 2 left, 3 right; -1 for none. */
static s32 marker_edge(Viewport *vp, Viewport *other)
{
    Entity *unit;
    RigidBody *body;
    Vec3 view;
    ScreenPoint screen;
    s32 projected;
    f32 abs_x;
    f32 abs_y;

    if ((other->flags & (VIEWPORT_ACTIVE | VIEWPORT_PLAYER)) == 0) {
        return -1;
    }
    if (other == vp) {
        return -1;
    }
    unit = other->followed;
    if (unit == NULL) {
        return -1;
    }
    if ((unit->state_flags & ENTITY_STATE_HALTED) != 0) {
        return -1;
    }

    body = unit->body;
    Vec3_Transform(&view, &g_viewTransform, &body->xform.pos);
    projected = Camera_ProjectPoint(&screen, &view);
    if (projected != 0 && !outside_hud(vp, &screen)) {
        return -1;
    }

    abs_x = abs_f32(view.x);
    abs_y = abs_f32(view.y);
    if (abs_x > abs_y) {
        if (view.x < 0.0f) {
            return 3;
        }
        return 2;
    }
    if (view.y < 0.0f) {
        return 1;
    }
    return 0;
}

/* Draws a team icon on the HUD edge for each other player's unit that is off the HUD rectangle, placed on
 * the edge facing the unit. Nothing is drawn when vp's own unit is halted. */
void Hud_DrawPlayerMarkers(Viewport *vp)
{
    HudRect *hud;
    f32 spacing;
    f32 half_spacing;
    f32 edge_inset;
    f32 center_x;
    f32 center_y;
    f32 pos_x[4];
    f32 pos_y[4];
    s32 edge_of[VIEWPORT_COUNT];
    s32 edge_count[4];
    s32 e;
    s32 k;

    if ((vp->followed->state_flags & ENTITY_STATE_HALTED) != 0) {
        return;
    }

    spacing = 18.0f;
    half_spacing = 9.0f;
    edge_inset = 16.0f;

    hud = VIEWPORT_HUD(vp);
    center_x = (hud->left + hud->right) * 0.5f;
    center_y = (hud->top + hud->bottom) * 0.5f;

    for (e = 0; e < 4; e++) {
        edge_count[e] = 0;
    }
    for (k = 0; k < VIEWPORT_COUNT; k++) {
        edge_of[k] = marker_edge(vp, &g_viewports[k]);
        if (edge_of[k] >= 0) {
            edge_count[edge_of[k]] += 1;
        }
    }

    /* Markers on the top and bottom edges run along x, those on the left and right edges along y. */
    pos_x[0] = center_x - (f32)edge_count[0] * half_spacing;
    pos_y[0] = hud->top;
    pos_x[1] = center_x - (f32)edge_count[1] * half_spacing;
    pos_y[1] = hud->bottom - edge_inset;
    pos_x[2] = hud->left;
    pos_y[2] = center_y - (f32)edge_count[2] * half_spacing;
    pos_x[3] = hud->right - edge_inset;
    pos_y[3] = center_y - (f32)edge_count[3] * half_spacing;

    for (k = 0; k < VIEWPORT_COUNT; k++) {
        e = edge_of[k];
        if (e < 0) {
            continue;
        }
        /* 0x40000001 + edge is the icon's texture id. */
        Hud_DrawIconTeamColor(0x40000001u + (u32)e, g_viewports[k].followed, pos_x[e], pos_y[e]);
        if (e < 2) {
            pos_x[e] = pos_x[e] + spacing;
        } else {
            pos_y[e] = pos_y[e] + spacing;
        }
    }
}
