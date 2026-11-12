/* Toy Commander's battle vehicle choice (2026-11-12, the user: "Multiplayer doesn't allow me to pick any vehicle i
 * want ... i am stuck with planes only" and "add an option to multiplayer so you can select vehicle types: All,
 * Planes only, Ground only").
 *
 * The game has one list of 27 choices (PlayerSetup.choice): every battle arena holds 27 units per player slot, one
 * per choice (.work\battle-ai\dis\summary.txt: 18 planes, 6 ground, 3 helicopters in each slot, no boss), and the
 * arena script spawns the one FrontEnd_Command 0..3 answers (choice + 1). Choices 0..17 are planes (kind 11), 18..23
 * ground vehicles (10), 24..26 helicopters (12): the table battle_ai.c's card used, checked here at run time (each
 * human spawn logs the kind it got against the table's). No choice is a boss; the boss copy comes only from the
 * streaks (guest_scene.c).
 *
 * The option "Vehicle types" (All, Aircraft only, Ground only; game.battle_vehicle_types 0/1/2, --battle-vehicle-types
 * N for tests) is the seventh row of the match setup screen (battle_ai.c draws its label). "Aircraft only" (1) is
 * planes and helicopters (kinds 11 and 12, both flown with pitch); "Ground only" is kind 10. It filters:
 *   - the player select screen (Menu_PlayerSelectInput, through Menu_HandleInput's wrapper in coop.c): up and down
 *     skip a disallowed choice; a disallowed choice snaps to the first allowed one while the screen shows;
 *   - both respawn cards (the game's, and battle_ai.c's rows with boss streaks on);
 *   - FrontEnd_Command 0..3 (battle_ai.c's wrapper): a disallowed choice still there when the arena asks is snapped;
 *   - the bots' picks (battle_ai.c setup and BattleAi_CopySources): their kinds in turn are the allowed ones; with no
 *     free unit of an allowed kind a bot takes any (logged), so no bot is left without a vehicle.
 * At All (the default) none of this changes a choice. The screens also show which category the choice is in and how
 * to change it: the select screen under each player's icon, the game's card at its top (drawing only).
 *
 * The mouse wheel is not used to step the vehicle: both wheel directions reach the game as Y (game.json keys), the
 * select screen never reads Y, and a recording can hold Y presses there (a pad's Y, or the wheel), so a Y step would
 * change such a replay at the default settings.
 *
 * Log: "battle-vehicles: match types T (name)", "battle-vehicles: menu types T (name)", "battle-vehicles: select slot
 * S choice N class C" (a player joined), "battle-vehicles: pick slot S choice N class C" (the arena script got it),
 * "battle-vehicles: spawn slot S choice N kind K table K2" (+ " mismatch"), "battle-vehicles: rejected slot S choice N
 * class C -> choice N2 class C2 (where)", "battle-vehicles: bot B kind K class C" (+ " (fallback: no free unit of an
 * allowed class)"), "battle-vehicles: bot B keeps its unit: the boss copy's kind K is not allowed". */
#include "game.h"
#include "platform.h"
#include "game_log.h"
#include "battle_vehicles.h"

#define CHOICES 27
#define TYPES 3
#define DIR_PREV 0x1100u /* the game's left and right (the card's, and the option selectors') */

static const s32 k_rowFirst[BV_ROWS] = {0, 24, 18};
static const int k_rowCount[BV_ROWS] = {18, 3, 6};
static const char *const k_rowNames[4][BV_ROWS] = {{"Planes", "Helicopters", "Ground"}, {"Avions", "Helicos", "Au sol"},
                                                   {"Flugzeuge", "Hubschrauber", "Boden"},
                                                   {"Aviones", "Helicopteros", "Tierra"}};
static const char *const k_typeNames[4][TYPES] = {{"All", "Aircraft only", "Ground only"},
                                                  {"Tous", "A\xE9ronefs seulement", "Au sol seulement"},
                                                  {"Alle", "Nur Luftfahrzeuge", "Nur Boden"},
                                                  {"Todos", "Solo aeronaves", "Solo tierra"}};
static const char *const k_typeLog[TYPES] = {"all", "aircraft", "ground"};
static const char *const k_labels[4] = {"Vehicle types", "Types de v\xE9hicules", "Fahrzeugtypen", "Tipos de veh\xED" "culo"};
static const char *const k_hintUD[4] = {"Up/Down: vehicle", "Haut/Bas : vehicule", "Hoch/Runter: Fahrzeug",
                                        "Arriba/Abajo: vehiculo"};
static const char *const k_hintLR[4] = {"Left/Right: vehicle", "Gauche/Droite : vehicule", "Links/Rechts: Fahrzeug",
                                        "Izq./Der.: vehiculo"};
static const char *const k_hintType[4] = {"Up/Down: type", "Haut/Bas : type", "Hoch/Runter: Art", "Arriba/Abajo: tipo"};

static int g_parsed, g_override = -1, g_menu, g_saved, g_shown, g_shownSet;
static int g_selActive;                 /* the player select screen's input is being handled */
static s32 g_selChoice[4], g_selState[4];
static s32 g_lastAnswer[4];             /* FrontEnd_Command 0..3's last answer per slot (a pick logged once) */
static const Entity *g_lastFollowed[4]; /* each human view's vehicle last tick (the spawn check) */

static int lang(void) { return g_language >= 0 && g_language < 4 ? g_language : 0; }
static int clamp_types(int t) { return t >= 0 && t < TYPES ? t : 0; }

int BattleVehicles_Types(void)
{
    if (!g_parsed) {
        const char *v = host_arg("--battle-vehicle-types");
        g_parsed = 1;
        if (v != NULL) g_override = clamp_types(atoi(v));
        g_menu = g_saved = g_shown = g_shownSet = clamp_types(port_setting_get_int("game.battle_vehicle_types", 0));
    }
    return g_override >= 0 ? g_override : g_menu;
}

/* --battle-vehicle-ui 0 (tests only; no setting, no menu): the screens as live: none of the select screen's and the
 * cards' added text, and the match setup screen without the Vehicle types row, its re-spacing or the moved Ok and Back
 * icons (battle_ai.c), so a replay compare against live shows these are the only picture changes. */
int BattleVehicles_Ui(void)
{
    static int s_ui = -1;
    if (s_ui < 0) {
        const char *v = host_arg("--battle-vehicle-ui");
        s_ui = v == NULL || atoi(v) != 0;
    }
    return s_ui;
}

int BattleVehicles_RowOf(s32 choice) { return choice < 18 ? 0 : choice < 24 ? 2 : 1; }
int BattleVehicles_KindOf(s32 choice) { return choice < 18 ? 11 : choice < 24 ? 10 : 12; }
s32 BattleVehicles_RowFirst(int row) { return k_rowFirst[row >= 0 && row < BV_ROWS ? row : 0]; }
int BattleVehicles_RowCount(int row) { return k_rowCount[row >= 0 && row < BV_ROWS ? row : 0]; }
const char *BattleVehicles_RowName(int row) { return k_rowNames[lang()][row >= 0 && row < BV_ROWS ? row : 0]; }
const char *BattleVehicles_UpDownHint(void) { return k_hintType[lang()]; }
const char *BattleVehicles_MenuLabel(void) { return k_labels[lang()]; }

static const char *class_name(int kind) { return kind == 10 ? "ground" : kind == 12 ? "helicopter" : "plane"; }

int BattleVehicles_KindAllowed(int kind)
{
    int t = BattleVehicles_Types();
    return t == 0 || (t == 1 && (kind == 11 || kind == 12)) || (t == 2 && kind == 10);
}

int BattleVehicles_Allowed(s32 choice)
{
    return choice >= 0 && choice < CHOICES && BattleVehicles_KindAllowed(BattleVehicles_KindOf(choice));
}

int BattleVehicles_CardPos(s32 choice)
{
    return choice < 18 ? (int)choice : choice >= 24 ? 18 + (int)(choice - 24) : 21 + (int)(choice - 18);
}

s32 BattleVehicles_CardAt(int pos)
{
    pos = ((pos % CHOICES) + CHOICES) % CHOICES;
    return pos < 18 ? pos : pos < 21 ? 24 + (pos - 18) : 18 + (pos - 21);
}

s32 BattleVehicles_CardStep(s32 choice, int dir)
{
    int p = BattleVehicles_CardPos(choice);
    for (int n = 1; n <= CHOICES; n++) {
        s32 c = BattleVehicles_CardAt(p + dir * n);
        if (BattleVehicles_Allowed(c)) return c;
    }
    return choice;
}

/* The next allowed choice in the game's own order (0..26, wrapping), the select screen's and the game's card's. */
static s32 choice_step(s32 choice, int dir)
{
    s32 c = choice;
    for (int n = 0; n < CHOICES; n++) {
        c = (c + dir + CHOICES) % CHOICES;
        if (BattleVehicles_Allowed(c)) return c;
    }
    return choice;
}

s32 BattleVehicles_RowStart(int row)
{
    s32 first = BattleVehicles_RowFirst(row);
    for (int i = 0; i < BattleVehicles_RowCount(row); i++) {
        if (BattleVehicles_Allowed(first + i)) return first + i;
    }
    return -1;
}

static s32 first_allowed(void)
{
    for (s32 c = 0; c < CHOICES; c++) {
        if (BattleVehicles_Allowed(c)) return c;
    }
    return 0;
}

void BattleVehicles_Snap(int slot, const char *where)
{
    PlayerSetup *s;
    s32 was;
    if (slot < 0 || slot >= 4) return;
    s = &g_playerSetups[slot];
    if (BattleVehicles_Allowed(s->choice)) return;
    was = s->choice;
    s->choice = first_allowed();
    game_log_line("battle-vehicles: rejected slot %d choice %d class %s -> choice %d class %s (%s)", slot, (int)was,
                  class_name(BattleVehicles_KindOf(was)), (int)s->choice, class_name(BattleVehicles_KindOf(s->choice)),
                  where);
}

static void snap_all(const char *where)
{
    if (BattleVehicles_Types() == 0) return;
    for (int p = 0; p < 4; p++) {
        if (g_playerSetups[p].state != 0) BattleVehicles_Snap(p, where);
    }
}

/* ---- The bots ---- */

int BattleVehicles_BotWant(int i)
{
    int t = BattleVehicles_Types();
    return t == 1 ? 11 + i % 2 : t == 2 ? 10 : 10 + i % 3;
}

void BattleVehicles_BotPicked(int bot, int kind, int fallback)
{
    game_log_line("battle-vehicles: bot %d kind %d class %s%s", bot, kind, class_name(kind),
                  fallback ? " (fallback: no free unit of an allowed class)" : "");
}

int BattleVehicles_BossCopyOk(int bot, int kind)
{
    if (BattleVehicles_KindAllowed(kind)) return 1;
    game_log_line("battle-vehicles: bot %d keeps its unit: the boss copy's kind %d is not allowed", bot, kind);
    return 0;
}

/* ---- The player select screen ---- */

void BattleVehicles_SelectBefore(void)
{
    g_selActive = (g_menuFlags & MENU_FLAG_PLAYER_SELECT) != 0 && g_sceneIsGroup9 == 0;
    if (!g_selActive) return;
    for (int p = 0; p < 4; p++) g_selChoice[p] = g_playerSetups[p].choice, g_selState[p] = g_playerSetups[p].state;
}

/* After the game's input: a step onto a disallowed choice goes on to the next allowed one the same way; a disallowed
 * choice otherwise (the screen opened, the option changed) snaps to the first allowed. A join is logged. */
void BattleVehicles_SelectAfter(void)
{
    if (!g_selActive) return;
    g_selActive = 0;
    for (int p = 0; p < 4; p++) {
        PlayerSetup *s = &g_playerSetups[p];
        if (s->state == 0) continue;
        if (BattleVehicles_Types() != 0 && !BattleVehicles_Allowed(s->choice)) {
            if (s->choice != g_selChoice[p]) {
                int back = s->choice == g_selChoice[p] - 1 || (g_selChoice[p] == 0 && s->choice == CHOICES - 1);
                s->choice = choice_step(s->choice, back ? -1 : 1);
            } else {
                BattleVehicles_Snap(p, "select");
            }
        }
        if (s->state == 3 && g_selState[p] != 3) {
            game_log_line("battle-vehicles: select slot %d choice %d class %s", p, (int)s->choice,
                          class_name(BattleVehicles_KindOf(s->choice)));
        }
    }
}

/* Under each choosing player's icon (Menu_DrawPlayerSelect's DrawJoinedPlayer: the icon's view is 100 x 90 at x + 1,
 * y + 113): the category and the place in it, and while choosing, how to change it, under the vehicle and above the
 * slot's lower edge (y + 198, the screen's divider for the top slots). */
void BattleVehicles_DrawSelect(void)
{
    char line[40];
    if (!BattleVehicles_Ui()) return;
    for (int p = 0; p < 4; p++) {
        const PlayerSetup *s = &g_playerSetups[p];
        int row;
        f32 x, y;
        if (s->state < 2 || s->choice < 0 || s->choice >= CHOICES) continue;
        row = BattleVehicles_RowOf(s->choice);
        x = g_playerSlotX[p] + 51.0f, y = g_playerSlotY[p];
        snprintf(line, sizeof line, "%s %d/%d", BattleVehicles_RowName(row),
                 (int)(s->choice - BattleVehicles_RowFirst(row)) + 1, BattleVehicles_RowCount(row));
        Menu_DrawShadowText(line, 0, TEXT_ALIGN_CENTER_X, TEXTBOX_COLOR_HIGHLIGHT, TEXTBOX_COLOR_SHADOW, 1, 0.45f, x,
                            y + 166.0f, 0.99899995f);
        if (s->state == 2) {
            Menu_DrawShadowText(k_hintUD[lang()], 0, TEXT_ALIGN_CENTER_X, TEXTBOX_COLOR_DEFAULT, TEXTBOX_COLOR_SHADOW, 1,
                                0.38f, x, y + 181.0f, 0.99899995f);
        }
    }
}

/* ---- The game's respawn card (boss streaks off) ---- */

void BattleVehicles_DrawCard(s32 player)
{
    PlayerSetup *s;
    Viewport *vp;
    u32 pressed;
    s32 before;
    int row;
    f32 cx, top;
    char line[24];
    if (player < 0 || player >= 4) {
        Hud_DrawPlayerCard(player);
        return;
    }
    s = &g_playerSetups[player];
    vp = &g_viewports[player];
    if (BattleVehicles_Types() != 0) BattleVehicles_Snap(player, "card");
    before = s->choice;
    pressed = vp->input_map != NULL ? vp->input_map->pressed : 0u;
    Hud_DrawPlayerCard(player);
    if (BattleVehicles_Types() != 0 && s->choice != before && !BattleVehicles_Allowed(s->choice)) {
        s->choice = choice_step(s->choice, (pressed & DIR_PREV) != 0 ? -1 : 1);
    }
    if (s->value_14 != 0 || s->choice < 0 || s->choice >= CHOICES) return; /* confirmed: the card closes */
    if (!BattleVehicles_Ui()) return;
    row = BattleVehicles_RowOf(s->choice);
    cx = (f32)vp->screen_x + (f32)vp->screen_w * 0.5f, top = (f32)vp->screen_y;
    Menu_DrawShadowText(BattleVehicles_RowName(row), 0, TEXT_ALIGN_CENTER_X, TEXTBOX_COLOR_HIGHLIGHT, TEXTBOX_COLOR_SHADOW,
                        0, 0.6f, cx, top + 10.0f, 0.99899995f);
    snprintf(line, sizeof line, "%d / %d", (int)(s->choice - BattleVehicles_RowFirst(row)) + 1,
             BattleVehicles_RowCount(row));
    Menu_DrawShadowText(line, 0, TEXT_ALIGN_CENTER_X, TEXTBOX_COLOR_DEFAULT, TEXTBOX_COLOR_SHADOW, 0, 0.45f, cx,
                        top + 34.0f, 0.99899995f);
    Menu_DrawShadowText(k_hintLR[lang()], 0, TEXT_ALIGN_CENTER_X, TEXTBOX_COLOR_DEFAULT, TEXTBOX_COLOR_SHADOW, 0, 0.4f,
                        cx, top + 54.0f, 0.99899995f);
}

/* ---- The arena ---- */

s32 BattleVehicles_SlotCommand(s32 cmd)
{
    s32 r;
    const PlayerSetup *s = &g_playerSetups[cmd & 3];
    if (cmd < 0 || cmd > 3) return FrontEnd_Command(cmd);
    if (BattleVehicles_Types() != 0 && s->state == 3 && s->value_14 != 0) BattleVehicles_Snap((int)cmd, "arena");
    r = FrontEnd_Command(cmd);
    if (r > 0 && r != g_lastAnswer[cmd]) {
        game_log_line("battle-vehicles: pick slot %d choice %d class %s", (int)cmd, (int)(r - 1),
                      class_name(BattleVehicles_KindOf(r - 1)));
    }
    g_lastAnswer[cmd] = r;
    return r;
}

void BattleVehicles_ArenaStart(void)
{
    int t = BattleVehicles_Types();
    for (int p = 0; p < 4; p++) g_lastAnswer[p] = 0, g_lastFollowed[p] = NULL;
    if (g_sceneIsGroup9 == 0) return;
    game_log_line("battle-vehicles: match types %d (%s)", t, k_typeLog[t]);
    snap_all("match");
}

void BattleVehicles_Tick(void)
{
    if (g_world != &g_levelWorld || g_sceneIsGroup9 == 0) return;
    for (int p = 0; p < 4; p++) {
        const PlayerSetup *s = &g_playerSetups[p];
        const Entity *e = g_viewports[p].followed;
        int kind, table;
        if (s->state != 3 || e == g_lastFollowed[p]) continue;
        g_lastFollowed[p] = e;
        if (e == NULL || e->desc == NULL || e->desc->kind < 10 || e->desc->kind > 12) continue;
        kind = e->desc->kind, table = BattleVehicles_KindOf(s->choice);
        game_log_line("battle-vehicles: spawn slot %d choice %d kind %d table %d%s", p, (int)s->choice, kind, table,
                      kind != table ? " mismatch" : "");
    }
}

/* ---- The match setup screen's seventh row ---- */

void BattleVehicles_MenuRow(s32 button, f32 x, f32 y)
{
    const char *values[TYPES];
    (void)BattleVehicles_Types();
    if (g_shown != g_shownSet) g_menu = clamp_types(g_shown); /* left or right since the last draw */
    g_shown = g_shownSet = g_menu;
    for (int i = 0; i < TYPES; i++) values[i] = k_typeNames[lang()][i];
    Menu_DrawOptionSelector(&g_shown, TYPES, values, button, x, y, 0.7f);
    if (g_shown != g_shownSet) g_menu = clamp_types(g_shown), g_shownSet = g_shown;
    if (g_menu != g_saved) {
        g_saved = g_menu;
        port_setting_set_int("game.battle_vehicle_types", g_menu);
        game_log_line("battle-vehicles: menu types %d (%s)", g_menu, k_typeLog[g_menu]);
        snap_all("option");
    }
}
