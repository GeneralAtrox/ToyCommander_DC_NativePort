/* Toy Commander's co-op campaign (docs/IDEA_VAULT.md, "Co-op campaign"; the mission table docs/COOP_MISSIONS.md).
 *
 * Level_Begin (8c026d90) is wrapped through game.json "wrap". With --coop-probe 1 the wrapper logs, once the level's
 * entities have spawned and their start scripts have run, the units the player can drive (the active viewport's
 * sorted list, Viewport_AddSortedEntity) and every other unit of kinds 10..12 with its health: what
 * tools/coop_table.py cannot see in the scene data, because start scripts set it. Without the option the wrapper
 * calls Level_Begin and changes nothing. */
#include "game.h"
#include "platform.h"

u8 *Coop_LevelBegin(void);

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

u8 *Coop_LevelBegin(void)
{
    u8 *result = Level_Begin();
    if (coop_probe_on()) {
        coop_probe();
    }
    return result;
}
