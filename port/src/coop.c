/* Toy Commander's co-op campaign (docs/IDEA_VAULT.md, "Co-op campaign"; the mission table docs/COOP_MISSIONS.md).
 *
 * Level_Begin (8c026d90) is wrapped through game.json "wrap". With --coop-probe 1 the wrapper logs, once the level's
 * entities have spawned and their start scripts have run, the units the player can drive (the active viewport's
 * sorted list, Viewport_AddSortedEntity) and every other unit of kinds 10..12 with its health: what
 * tools/coop_table.py cannot see in the scene data, because start scripts set it. Without the option the wrapper
 * calls Level_Begin and changes nothing. Menu_HandleInput (8c031de0) is wrapped the same way, to log the menu's
 * screens as they change. */
#include "game.h"
#include "platform.h"

u8 *Coop_LevelBegin(void);
void Coop_MenuHandleInput(void);

static int coop_probe_on(void)
{
    const char *v = host_arg("--coop-probe");
    return v != NULL && v[0] == '1';
}

static void coop_probe_unit(const char *what, Entity *e)
{
    UnitExt *u = ENTITY_UNIT(e);
    port_log("coop-probe: %s id=%u kind=%d v148=%d v150=%u pidx=%d health=%d/%d fuel=%d/%d team=%d halted=%d\n",
             what, (unsigned)e->value_84, (int)e->desc->kind, (int)e->ext.b->value_148, (unsigned)u->value_150,
             (int)u->player_index, (int)u->health, (int)u->max_health, (int)u->fuel, (int)u->fuel_max, (int)u->team,
             (e->state_flags & ENTITY_STATE_HALTED) != 0);
}

static void coop_probe(void)
{
    Viewport *vp = g_activeViewport;
    Entity *e;
    s32 i;

    port_log("coop-probe: scene=(%d,%d) %s mode=%d views=%d mask=%u active=%d\n", (int)g_sceneGroup,
             (int)g_sceneNumber, (const char *)g_loadedScenePath, (int)g_gameMode, (int)g_viewCount,
             (unsigned)g_playerUnitMask, vp != NULL ? (int)(vp - g_viewports) : -1);
    if (vp != NULL) {
        for (i = 0; i < vp->unit_count; i++) {
            coop_probe_unit(vp->units[i] == vp->followed ? "player*" : "player", vp->units[i]);
        }
    }
    for (e = g_world->list_b; e != NULL; e = e->ext.b->next) {
        s32 kind = e->desc->kind;
        s32 own = 0;
        if (kind < 10 || kind > 12) {
            continue;
        }
        if (vp != NULL) {
            for (i = 0; i < vp->unit_count; i++) {
                own |= vp->units[i] == e;
            }
        }
        if (!own) {
            coop_probe_unit("other", e);
        }
    }
}

/* With --coop-probe 1: each change of the menu's screen (its flags but the per-frame slider bits), button count,
 * selection or record group, with the pressed bits that came with it, so the briefing's state can be named. */
void Coop_MenuHandleInput(void)
{
    static u32 last_flags, last_pressed;
    static s32 last_count = -1, last_button = -1, last_group = -1;
    u32 flags = g_menuFlags & ~(MENU_FLAG_SLIDER | MENU_FLAG_OPTION_SELECTED);
    u32 pressed = g_activeViewport != NULL ? g_activeViewport->input_map->pressed : 0u;

    if (coop_probe_on() && (flags != last_flags || g_overlayButtonCount != last_count ||
                            g_overlaySelectedButton != last_button || g_menuRecordGroup != last_group ||
                            (pressed != 0u && pressed != last_pressed))) {
        port_log("coop-probe: menu flags=%08x buttons=%d selected=%d group=%d record=%d marker=%d result_mode=%d "
                 "pressed=%04x choice=%d\n",
                 (unsigned)flags, (int)g_overlayButtonCount, (int)g_overlaySelectedButton, (int)g_menuRecordGroup,
                 (int)g_menuRecordIndex, g_menuDrawMarkerNode != 0, (int)g_levelResultMode, (unsigned)pressed,
                 (int)g_menuChoice);
        last_flags = flags;
        last_count = g_overlayButtonCount;
        last_button = g_overlaySelectedButton;
        last_group = g_menuRecordGroup;
    }
    last_pressed = pressed;
    Menu_HandleInput();
}

u8 *Coop_LevelBegin(void)
{
    u8 *result = Level_Begin();
    if (coop_probe_on()) {
        coop_probe();
    }
    return result;
}
