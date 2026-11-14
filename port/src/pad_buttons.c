/* Toy Commander's extra controller buttons (DecompPipeline docs/RUNTIME_TARGET.md, "Modern controllers"): LB, RB, the
 * stick clicks, Back, Guide and the right stick's four directions can each take any of the game's actions. The game has
 * no key screen of its own (16 fixed presets), so the choice is made in the menu bar: Input > Extra buttons: player, then
 * one entry per button. The kit keeps the choices (base/input_ex_assign.c: settings game.padex.p<N>.<row>, apart from the
 * game's save, and in a recording's "padex" note); every button starts unused, so original play and checks do not change.
 *
 * InputMap_Update (8c066598) turns a player's pad into the action word (held / pressed / released). The wrapper runs
 * it, then adds the actions of the extra buttons held, and works the pressed and released words out again from the
 * word before, as the game does. Only the four players' maps (g_playerInputMaps) are touched.
 *
 * --pad-buttons 1.lb=3,2.rsup=1 sets rows as the menu does (player.row=action number, 0 unused): for scripted proofs,
 * which have no menu bar.
 *
 * Boss streak (battle_ai.c, 2026-11-14): the buttons that take a boss, held together: L3 + R3 (the default), LB + RB,
 * Back or Guide. Input > "Boss streak: take the boss with", saved as game.battle_boss_button (0..3), the same for
 * every player. They are read from the pad as they are, whatever extra-button action they also carry. */
#include "game.h"
#include "platform.h"
#include "game_log.h"
#include "pad_buttons.h"
#include "right_stick.h"

#define ACTIONS 11u
#define ROWS 10u
#define PLAYERS 4

static const u32 k_codes[ACTIONS] = {
    INPUT_ACTION_ACCEL,    INPUT_ACTION_REVERSE,     INPUT_ACTION_MAIN,     INPUT_ACTION_SECONDARY,
    INPUT_ACTION_CYCLE,    INPUT_ACTION_SWITCH_UNIT, INPUT_ACTION_CAMERA_1, INPUT_ACTION_CAMERA_2,
    INPUT_ACTION_CAMERA_3, INPUT_ACTION_CAMERA_4,    INPUT_ACTION_PAUSE,
};
static const char *const k_names[ACTIONS + 1u] = {
    "not used", "accelerate", "brake / reverse", "fire main weapon", "fire selected weapon", "next weapon",
    "switch vehicle", "camera 1", "camera 2", "camera 3", "camera 4", "pause",
};
static const char *const k_choices[ACTIONS + 1u] = {
    "&Not used", "&Accelerate", "&Brake / reverse", "&Fire main weapon", "Fire &selected weapon", "Ne&xt weapon",
    "S&witch vehicle", "Camera &1", "Camera &2", "Camera &3", "Camera &4", "&Pause",
};
static const char *const k_values[ACTIONS + 1u] = {"0", "1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11"};
static const char *const k_rowKeys[ROWS] = {"lb", "rb", "l3", "r3", "back", "guide", "rsup", "rsdown", "rsleft", "rsright"};
static const char *const k_rowLabels[ROWS] = {
    "Extra button: LB",
    "Extra button: RB",
    "Extra button: left stick click",
    "Extra button: right stick click",
    "Extra button: Back",
    "Extra button: Guide",
    "Extra button: right stick up",
    "Extra button: right stick down",
    "Extra button: right stick left",
    "Extra button: right stick right",
};
static const char *const k_playerLabels[PLAYERS] = {"Player &1", "Player &2", "Player &3", "Player &4"};
static const char *const k_playerValues[PLAYERS] = {"1", "2", "3", "4"};

static const char *const k_comboChoices[4] = {"&L3 + R3 (both stick clicks)", "L&B + RB", "&Back", "&Guide"};
static const char *const k_comboValues[4] = {"0", "1", "2", "3"};
static const char *const k_comboNames[4] = {"L3+R3", "LB+RB", "Back", "Guide"};
static const u32 k_comboBits[4] = {HOST_PAD_L3 | HOST_PAD_R3, HOST_PAD_LB | HOST_PAD_RB, HOST_PAD_BACK, HOST_PAD_GUIDE};
static int g_combo = -1;

static int g_ready;
static int g_menuPlayer;
static u32 g_held[PLAYERS];
static char g_rowSetting[ROWS][32];

/* The settings key of a row for the menu's player: game.padex.p<N>.<row>, the kit's own (game.h declares the game's
 * string functions under the C library's names, so the text is put together here). */
static void row_settings(void)
{
    static const char head[] = "game.padex.p";
    for (unsigned row = 0u; row < ROWS; row++) {
        char *out = g_rowSetting[row];
        unsigned n = 0u;
        for (const char *c = head; *c; c++) out[n++] = *c;
        out[n++] = (char)('1' + g_menuPlayer);
        out[n++] = '.';
        for (const char *c = k_rowKeys[row]; *c; c++) out[n++] = *c;
        out[n] = 0;
    }
}

static int digits(const char **at)
{
    int value = 0;
    while (**at >= '0' && **at <= '9') {
        value = value * 10 + (**at - '0');
        (*at)++;
    }
    return value;
}

static void assign(int player, unsigned row, int action, const char *by)
{
    if (player < 0 || player >= PLAYERS || row >= ROWS || action < 0 || action > (int)ACTIONS) {
        return;
    }
    port_pad_ex_assign_set(player, row, action);
    game_log_line("pad buttons: P%d %s = %s (%s)", player + 1, k_rowKeys[row], k_names[action], by);
}

static void ready(void)
{
    const char *v;
    if (g_ready) {
        return;
    }
    g_ready = 1;
    port_pad_ex_assign_load(ACTIONS);
    row_settings();
    for (int player = 0; player < PLAYERS; player++) {
        for (unsigned row = 0u; row < ROWS; row++) {
            int action = port_pad_ex_assign_get(player, row);
            if (action > 0 && action <= (int)ACTIONS) {
                game_log_line("pad buttons: P%d %s = %s (kept)", player + 1, k_rowKeys[row], k_names[action]);
            }
        }
    }
    v = host_arg("--pad-buttons");
    while (v != NULL && *v) { /* player.row=action, ... */
        int player = digits(&v) - 1;
        if (*v == '.') {
            v++;
            for (unsigned row = 0u; row < ROWS; row++) {
                const char *key = k_rowKeys[row];
                const char *c = v;
                while (*key && *c == *key) {
                    c++;
                    key++;
                }
                if (!*key && *c == '=') {
                    c++;
                    assign(player, row, digits(&c), "--pad-buttons");
                    v = c;
                    break;
                }
            }
        }
        while (*v && *v != ',') v++;
        if (*v == ',') v++;
    }
}

u32 PadButtons_InputMapUpdate(InputMap *map)
{
    u32 before, held, codes, changed;
    int player = -1;
    if (map == NULL) {
        return InputMap_Update(map);
    }
    for (int i = 0; i < PLAYERS; i++) {
        if (map == &g_playerInputMaps[i]) {
            player = i;
        }
    }
    if (player == 0) {
        MouseSteer_Frame(); /* mouse_steer.c: the kit's mouse steering on or off for this frame */
    }
    before = map->held;
    held = InputMap_Update(map);
    if (player < 0) {
        return held;
    }
    ready();
    codes = port_pad_ex_assign_codes(player, k_codes, ACTIONS);
    if (codes != g_held[player]) {
        game_log_line("pad buttons: P%d extra buttons hold action bits %#x", player + 1, (unsigned)codes);
        g_held[player] = codes;
    }
    if (!codes) {
        return held;
    }
    held |= codes;
    changed = held ^ before;
    map->held = held;
    map->pressed = held & changed;
    map->released = before & changed;
    return held;
}

/* ---- the menu bar ---- */
static int player_get(void) { return g_menuPlayer; }
static void player_set(int value)
{
    g_menuPlayer = value >= 0 && value < PLAYERS ? value : 0;
    row_settings();
}
static int row_get(unsigned row)
{
    ready();
    return port_pad_ex_assign_get(g_menuPlayer, row);
}
static void row_set(unsigned row, int value)
{
    ready();
    assign(g_menuPlayer, row, value, "menu");
}
#define ROW_FNS(n)                                         \
    static int row_get_##n(void) { return row_get(n##u); } \
    static void row_set_##n(int value) { row_set(n##u, value); }
ROW_FNS(0)
ROW_FNS(1)
ROW_FNS(2)
ROW_FNS(3)
ROW_FNS(4)
ROW_FNS(5)
ROW_FNS(6)
ROW_FNS(7)
ROW_FNS(8)
ROW_FNS(9)
static int (*const k_rowGet[ROWS])(void) = {row_get_0, row_get_1, row_get_2, row_get_3, row_get_4,
                                            row_get_5, row_get_6, row_get_7, row_get_8, row_get_9};
static void (*const k_rowSet[ROWS])(int) = {row_set_0, row_set_1, row_set_2, row_set_3, row_set_4,
                                            row_set_5, row_set_6, row_set_7, row_set_8, row_set_9};

static int combo_get(void)
{
    if (g_combo < 0) {
        int v = port_setting_get_int("game.battle_boss_button", 0);
        g_combo = v >= 0 && v < 4 ? v : 0;
    }
    return g_combo;
}
static void combo_set(int value)
{
    int v = value >= 0 && value < 4 ? value : 0;
    if (v != combo_get()) {
        port_setting_set_int("game.battle_boss_button", v);
        game_log_line("pad buttons: boss streak buttons %s", k_comboNames[v]);
    }
    g_combo = v;
}
u32 PadButtons_BossCombo(void) { return k_comboBits[combo_get()]; }
const char *PadButtons_BossComboName(void) { return k_comboNames[combo_get()]; }

unsigned PadButtons_Menu(PortMenuItem *out, unsigned cap)
{
    unsigned n = 0u;
    if (cap < PAD_BUTTONS_MENU_ITEMS) {
        return 0u;
    }
    row_settings();
    out[n].menu = "Input";
    out[n].label = "Extra buttons: pla&yer";
    out[n].kind = PORT_MENU_CHOICE;
    out[n].setting = "game.padex.menu_player";
    out[n].get = player_get;
    out[n].set = player_set;
    out[n].choices = k_playerLabels;
    out[n].values = k_playerValues;
    out[n].n_choices = PLAYERS;
    out[n].available = NULL;
    n++;
    for (unsigned row = 0u; row < ROWS; row++, n++) {
        out[n].menu = "Input";
        out[n].label = k_rowLabels[row];
        out[n].kind = PORT_MENU_CHOICE;
        out[n].setting = g_rowSetting[row];
        out[n].get = k_rowGet[row];
        out[n].set = k_rowSet[row];
        out[n].choices = k_choices;
        out[n].values = k_values;
        out[n].n_choices = ACTIONS + 1u;
        out[n].available = NULL;
    }
    out[n].menu = "Input";
    out[n].label = "Boss streak: take the boss &with";
    out[n].kind = PORT_MENU_CHOICE;
    out[n].setting = "game.battle_boss_button";
    out[n].get = combo_get;
    out[n].set = combo_set;
    out[n].choices = k_comboChoices;
    out[n].values = k_comboValues;
    out[n].n_choices = 4u;
    out[n].available = NULL;
    n++;
    return n;
}
