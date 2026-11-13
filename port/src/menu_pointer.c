/* Toy Commander's menus by the mouse (2026-11-13; the user: "Pause menu does not support mouse control", then "Yes,
 * build it"). The kit's menu pointer (base.h input_kbm_menu_pointer, contract 2.12.0) turns the pointer into presses of
 * player 1's pad before the pad is recorded; this file only tells it, each frame of menu input, where the entries are.
 * Nothing in the game's own state is written here, so play, checks and recordings are the game's own.
 *
 *   MenuPointer_Frame        from Coop_MenuHandleInput (the wrap of Menu_HandleInput 8c031de0), before the menu reads
 *                            its input. Off (NULL) on the screens with input of their own (name entry, player select,
 *                            VMU lists, choice icons, the level result, the viewer list, the match result, actor info)
 *                            and while the menu ignores input (no active viewport, a pad missing, a slot caption, a text
 *                            scroll, exiting). On the generic menu (g_overlayButtonCount entries, g_overlaySelectedButton):
 *     - the main menu and the level select (MENU_FLAG_MAIN_MENU, MENU_FLAG_LEVEL_SELECT: 3D wheels, stepped with left and
 *       right): no rectangle per entry, the selected one is the whole window, so a click anywhere chooses it as before
 *       and the wheel turns the selection;
 *     - every other menu (the pause menu, the script menus, help, options, match setup): up and down; each entry is the
 *       overlay button Menu_DrawOverlay (8c03064c) draws for it, where it draws it this frame (its animation worked out
 *       here without changing it), counted as the draw counts them (buttons not shown do not count); and the option
 *       rows Menu_DrawOptionSelector (8c02c4c8) drew last frame, as the band across the screen at the row, where a
 *       click selects the row and presses right (the next value) instead of choosing the screen.
 *   MenuPointer_DrawOptionSelector  the wrap of Menu_DrawOptionSelector (game.json "wrap"; battle_ai.c's match setup
 *                            rows call it by this name): draws the row, then notes its band.
 * The wheel steps the selection in these menus (the kit's, while a menu is given), so the bonus-level switch and the
 * co-op join keep Tab and the pad's Y. Log (port.log): the kit's "input: menu pointer on/off" and its clicks, and here
 * "menu pointer: flags F, N entries: i x,y wxh ..." each time the menu's flags, entries or rectangles change. */
#include "game.h" /* declares the C library it uses itself: no <string.h> */
#include "platform.h"
#include "menu_pointer.h"

#define ROWS 8
#define OWN_INPUT (MENU_FLAG_ACTOR_INFO | MENU_FLAG_NAME_ENTRY | MENU_FLAG_PLAYER_SELECT | MENU_FLAG_VMU_FILES | \
                   MENU_FLAG_VMU_SELECT | MENU_FLAG_CHOICE_ICONS | MENU_FLAG_LEVEL_RESULT | MENU_FLAG_VIEWER_LIST | \
                   MENU_FLAG_MATCH_RESULT)

static s16 g_rows[ROWS][4];
static u32 g_rowFrame[ROWS]; /* g_frame when drawn; 0 never */
static u32 g_frame = 1;

/* port.log: the entries each time the flags, the count or a rectangle changes (not the selection) */
static void log_menu(u32 flags, const PortMenuPointer *m)
{
    static u32 last_flags;
    static PortMenuPointer last;
    char line[480];
    int at = 0, same = flags == last_flags && m->count == last.count && m->horizontal == last.horizontal;
    for (int i = 0; same && i < m->count; i++)
        for (int c = 0; c < 4; c++) same &= m->rect[i][c] == last.rect[i][c] && m->press[i] == last.press[i];
    if (same) return;
    last_flags = flags, last = *m;
    for (int i = 0; i < m->count && at < (int)sizeof line - 40; i++)
        at += snprintf(line + at, sizeof line - (size_t)at, " %d %d,%d %dx%d%s", i, m->rect[i][0], m->rect[i][1], m->rect[i][2],
                       m->rect[i][3], m->press[i] ? "r" : "");
    port_log("menu pointer: flags %08x, %d entries%s:%s\n", (unsigned)flags, m->count, m->horizontal ? " (a row)" : "", line);
}

static s16 clamp16(f32 v) { return (s16)(v < -30000.0f ? -30000.0f : v > 30000.0f ? 30000.0f : v); }

void MenuPointer_DrawOptionSelector(s32 *value, s32 count, const char **labels, s32 button, f32 x, f32 y, f32 scale)
{
    f32 pad = scale * 32.0f;
    Menu_DrawOptionSelector(value, count, labels, button, x, y, scale);
    if (button < 0 || button >= ROWS) return;
    /* the row's panels end at x; its caption is to their left: the band from the screen's left margin */
    g_rows[button][0] = 40;
    g_rows[button][1] = clamp16(y - 8.0f);
    g_rows[button][2] = clamp16(x - 40.0f);
    g_rows[button][3] = clamp16(pad + 16.0f);
    g_rowFrame[button] = g_frame;
}

/* Where Menu_DrawOverlay draws button b this frame, as OverlayAnim_Step (8c0295f6) works it out, without its changes
 * (it restarts a blinking or repeating animation's cycle; that is left to the draw). 0: not shown. */
static int button_place(const OverlayButton *b, f32 *x, f32 *y, f32 *scale)
{
    const OverlayAnim *a;
    u32 elapsed;
    f32 t;
    *x = b->x, *y = b->y, *scale = b->scale;
    if (b->anim < 0) return 1;
    a = &g_overlayAnims[b->anim];
    if (a->duration == 0) return 1;
    elapsed = g_gameTime - a->start_time;
    if (a->mode == OVERLAY_ANIM_BLINK) return (int)a->phase;
    if (a->mode != OVERLAY_ANIM_ONCE) return 1; /* a ping-pong or a scroll: at its own place, near enough */
    t = (f32)elapsed / (f32)a->duration;
    if ((g_menuFlags & MENU_FLAG_ANIMS_WAITING) != 0) { /* going out: from its place to the animation's */
        if (elapsed > a->duration) {
            *x = a->x, *y = a->y, *scale = a->param_b;
            return 1;
        }
        *x += t * (a->x - *x), *y += t * (a->y - *y), *scale += t * (a->param_b - *scale);
        return 1;
    }
    if (elapsed >= a->duration) return 1;
    *x = a->x + t * (*x - a->x), *y = a->y + t * (*y - a->y), *scale = a->param_b + t * (*scale - a->param_b);
    return 1;
}

void MenuPointer_Frame(void)
{
    static const PortMenuPointer none = {0};
    static PortMenuPointer m;
    u32 flags = g_menuFlags;
    s32 n = g_overlayButtonCount, sel = g_overlaySelectedButton;
    g_frame++;
    if (g_activeViewport == NULL || (g_exitRequest & 1) != 0 || g_padMissing != 0 || g_menuShowSlotCaption != 0 ||
        g_textScrollRequest != 0 || (flags & OWN_INPUT) != 0 || n <= 0) {
        input_kbm_menu_pointer(NULL);
        return;
    }
    m = none;
    m.count = n > PORT_MENU_POINTER_MAX ? PORT_MENU_POINTER_MAX : n;
    m.selected = sel >= 0 && sel < m.count ? sel : -1;
    m.wrap = 1; /* Menu_HandleInput: past the last comes the first */
    if ((flags & (MENU_FLAG_MAIN_MENU | MENU_FLAG_LEVEL_SELECT)) != 0) {
        m.horizontal = 1;
        if (m.selected >= 0) { /* the whole window, its sides too at any shape */
            s16 *r = m.rect[m.selected];
            r[0] = -3000, r[1] = -3000, r[2] = 6640, r[3] = 6480;
        }
    } else {
        int index = 0;
        for (s32 i = 0; i < n && index < m.count; i++) {
            const OverlayButton *b;
            f32 x, y, scale;
            if (i >= OVERLAY_BUTTON_MAX) break;
            b = &g_overlayButtons[i];
            if (!button_place(b, &x, &y, &scale)) continue;
            if (b->width > 0.0f && b->height > 0.0f && scale > 0.0f) {
                s16 *r = m.rect[index];
                r[0] = clamp16(x), r[1] = clamp16(y), r[2] = clamp16(scale * b->width), r[3] = clamp16(scale * b->height);
            }
            index++;
        }
        for (int r = 0; r < ROWS && r < m.count; r++)
            if (g_rowFrame[r] != 0 && g_frame - g_rowFrame[r] <= 2) {
                for (int c = 0; c < 4; c++) m.rect[r][c] = g_rows[r][c];
                m.press[r] = HOST_PAD_RIGHT; /* a click on a row: the next value, not the screen's OK */
            }
    }
    log_menu(flags, &m);
    input_kbm_menu_pointer(&m);
}
