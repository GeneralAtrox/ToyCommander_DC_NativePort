/* Toy Commander's extra controller buttons (DecompPipeline docs/RUNTIME_TARGET.md, "Modern controllers"): LB, RB, the
 * stick clicks, Back, Guide and the right stick's four directions can each take any of the game's actions. The game has
 * no key screen of its own (16 fixed presets), so the choice is made in the kit's menu bar: Input > Extra buttons (from
 * game.json extra_buttons: the actions, 4 players; base/menu_data.c). The kit keeps the choices (base/input_ex_assign.c: settings game.padex.p<N>.<row>, apart from the
 * game's save, and in a recording's "padex" note); every button starts unused, so original play and checks do not change.
 *
 * InputMap_Update (8c066598) turns a player's pad into the action word (held / pressed / released). The wrapper runs
 * it, then adds the actions of the extra buttons held, and works the pressed and released words out again from the
 * word before, as the game does. Only the four players' maps (g_playerInputMaps) are touched.
 *
 * --pad-buttons 1.lb=3,2.rsup=1 sets rows as that menu does (player.row=action number, 0 unused): for scripted proofs,
 * which have no menu bar. 
 *
 * Boss streak (battle_ai.c, 2026-11-14): the buttons that take a boss, held together: L3 + R3 (the default), LB + RB,
 * Back or Guide. The kit's Input > "Boss streak: take the boss with" (game.json menu_choices) saves it as
 * game.battle_boss_button (0..3), the same for every player; it is read again whenever the settings file changes
 * (port_settings_changes), so a choice applies at once. The buttons are read from the pad as they are, whatever
 * extra-button action they also carry. */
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
static const char *const k_rowKeys[ROWS] = {"lb", "rb", "l3", "r3", "back", "guide", "rsup", "rsdown", "rsleft", "rsright"};
static int g_ready;
static u32 g_held[PLAYERS];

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

/* ---- Boss streak's buttons ---- */
static const char *const k_comboNames[4] = {"L3+R3", "LB+RB", "Back", "Guide"};
static const u32 k_comboBits[4] = {HOST_PAD_L3 | HOST_PAD_R3, HOST_PAD_LB | HOST_PAD_RB, HOST_PAD_BACK, HOST_PAD_GUIDE};
static int g_combo = -1;
static unsigned g_comboSeen;

static int combo_get(void)
{
    unsigned now = port_settings_changes();
    if (g_combo < 0 || now != g_comboSeen) {
        int v = port_setting_get_int("game.battle_boss_button", 0);
        int was = g_combo;
        g_combo = v >= 0 && v < 4 ? v : 0;
        g_comboSeen = now;
        if (was >= 0 && was != g_combo) {
            game_log_line("pad buttons: boss streak buttons %s", k_comboNames[g_combo]);
        }
    }
    return g_combo;
}
u32 PadButtons_BossCombo(void) { return k_comboBits[combo_get()]; }
const char *PadButtons_BossComboName(void) { return k_comboNames[combo_get()]; }
