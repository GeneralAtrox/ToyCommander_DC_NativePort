/* Toy Commander: multiplayer balance (2026-11-14, the user's B1..B5 after playing battles). Battle arenas only
 * (MpBalance_Here: the level world of a group-9 scene); everywhere else every function here only calls the game's
 * own, so single-player and co-op missions and their recordings are unchanged. Every number is in one table,
 * port/mp_balance.json (tools/mp_balance_table.py writes mp_balance_table.h from it); no player setting.
 *
 *   B1 health    every vehicle (unit kinds 10..12; not the eight boss copies of guest_scene.c) gets one health: the
 *                strongest level-3 missile damage of the arena's vehicles' slot 1 (their rockets) times
 *                health_rocket_hits, or health_fixed. A direct hit deals a weapon's whole damage
 *                (Explosion_ApplyDesc: the unit hit is at distance 0), so two such hits destroy a vehicle. Set each
 *                tick before the game's physics: a unit whose max_health is not it gets it, its health scaled in
 *                proportion (a respawn that sets the game's own maximum again is caught on the next tick).
 *   B2 ammo      an ammo pickup (Pickup_Apply types 3..5) gives ammo_refill instead of its own amount (10); the game
 *                caps a slot at 99.
 *   B3 rockets   a vehicle's missiles: launch speed x rocket_speed_pct; the turn toward the target each tick x
 *                rocket_turn_pct (an extra Transform_TurnToward before the game's own, Projectiles_Update's wrap);
 *                rocket_keep_lock: a player's missile keeps homing when the player's lock moves away (the game's
 *                ProjUpd_SteerToTarget pauses while the lock is elsewhere; a bot's missiles never had a lock).
 *      bombs     a vehicle's ballistic weapons with a blast: radius x bomb_radius_pct.
 *      mines     a vehicle's mines: radius x mine_radius_pct; one press places mines_per_click of them, one ammo each,
 *                side by side mine_spread apart (fewer when the ammo runs short).
 *   B4 turrets   the arena turrets' (kind 8) missiles: launch speed x turret_missile_speed_pct.
 * Speeds and radii: a projectile spawned in an arena gets a copy of its WeaponDef with its own damage and launch
 * tables (the copy per weapon and owner class, made once per arena), so the game's data is never written.
 * Log: "mp-balance: arena ...", "mp-balance: weapon ...", "mp-balance: health ...", "mp-balance: ammo pickup ...",
 * "mp-balance: mines ...", "mp-balance: patched ...". */
#include "game.h"
#include "platform.h"
#include "game_log.h"
#include "mp_balance.h"
#include "mp_balance_table.h"

s32 GuestScene_BossUnit(int r); /* guest_scene.c */

#define BOSSES 8
#define PATCH_MAX 48
#define EXTRA_MAX 32
#define WEAPONS_LOGGED 64
#define IDS_MAX 2048

typedef struct Patch {
    const WeaponDef *orig;
    int turret;
    WeaponDef def;
    WeaponDamage damage[WEAPON_LEVEL_MAX];
    WeaponLaunch launch[WEAPON_LEVEL_MAX];
} Patch;

static Patch g_patch[PATCH_MAX];
static int g_patchN, g_patchFull;
static u32 g_arenas, g_tickArena; /* arenas started; the one the tick set up */
static s32 g_health;              /* this arena's common health (0: none found, nothing changed) */
static int g_healthAgain;         /* log only: units set again after the first tick (respawns) */
static u32 g_extraSeq[EXTRA_MAX];
static u8 g_extraK[EXTRA_MAX];
static int g_extraAt;
static int g_inSpawn, g_pickLogged, g_mineLogged;

int MpBalance_Here(void) { return g_world == &g_levelWorld && g_sceneIsGroup9 != 0; }
int MpBalance_StreakAt(int rung) { return MPB_STREAK_FIRST + rung * MPB_STREAK_STEP; }

static int is_vehicle(const Entity *e)
{
    return e != NULL && e->desc != NULL && e->desc->kind >= 10 && e->desc->kind <= 12 && e->body != NULL &&
           e->ext.base != NULL;
}

static int is_boss(s32 id)
{
    for (int r = 0; r < BOSSES; r++) {
        if (GuestScene_BossUnit(r) == id) return 1;
    }
    return 0;
}

static int weapon_id(const WeaponDef *d)
{
    for (s32 i = 0; i < g_world->weapon_def_count; i++) {
        if (g_world->weapon_defs[i] == d) return (int)i + 1;
    }
    return 0;
}

void MpBalance_ArenaStart(void)
{
    g_arenas++;
    g_patchN = g_patchFull = 0;
    g_extraAt = 0;
    for (int i = 0; i < EXTRA_MAX; i++) g_extraSeq[i] = 0, g_extraK[i] = 0;
}

/* ---- B1: the arena's weapons (log) and the common health ---- */

static void log_weapon(const WeaponDef *d, u32 slots, u32 kinds, int units, int turret)
{
    const WeaponDamage *dm[3];
    const WeaponLaunch *ln[3];
    for (int l = 0; l < 3; l++) dm[l] = WeaponDef_GetDamage(d, l + 1), ln[l] = WeaponDef_GetLaunch(d, l + 1);
    game_log_line("mp-balance: weapon %d kind %d%s slots %x unit kinds %x units %d damage %d/%d/%d radius %.0f/%.0f/%.0f "
                  "speed %.3g/%.3g/%.3g life %d/%d/%d", weapon_id(d), (int)WeaponDef_GetKind(d), turret ? " turret" : "",
                  (unsigned)slots, (unsigned)kinds, units, dm[0] ? (int)dm[0]->damage : 0, dm[1] ? (int)dm[1]->damage : 0,
                  dm[2] ? (int)dm[2]->damage : 0, dm[0] ? dm[0]->radius : 0.0f, dm[1] ? dm[1]->radius : 0.0f,
                  dm[2] ? dm[2]->radius : 0.0f, ln[0] ? ln[0]->speed : 0.0f, ln[1] ? ln[1]->speed : 0.0f,
                  ln[2] ? ln[2]->speed : 0.0f, (int)WeaponDef_GetLifetime(d, 1), (int)WeaponDef_GetLifetime(d, 2),
                  (int)WeaponDef_GetLifetime(d, 3));
}

static void arena_setup(void)
{
    const WeaponDef *defs[WEAPONS_LOGGED];
    u32 slots[WEAPONS_LOGGED], kinds[WEAPONS_LOGGED];
    int units[WEAPONS_LOGGED], turret[WEAPONS_LOGGED], n = 0;
    s32 best = 0, least = 0, hp_min = 0, hp_max = 0;
    int vehicles = 0, bosses = 0;
    WorldPool *pool = PROJECTILE_POOL(g_world);
    for (s32 i = 0; i < WORLD_ENTITY_COUNT(g_world) && i < IDS_MAX; i++) {
        Entity *e = g_world->entities[i];
        int veh = is_vehicle(e), tur;
        if (e == NULL || e->desc == NULL) continue;
        tur = e->desc->kind == ENTITY_KIND_TARGET && e->vars != NULL && e->ext.base != NULL &&
              e->ext.unit->max_health < 50000 && *(const s32 *)(e->vars + 412) > 0;
        if (!veh && !tur) continue;
        if (veh && is_boss(i + 1)) {
            bosses++;
            continue;
        }
        if (veh) {
            UnitExt *u = e->ext.unit;
            vehicles++;
            if (hp_min == 0 || u->max_health < hp_min) hp_min = u->max_health;
            if (u->max_health > hp_max) hp_max = u->max_health;
            if (u->slots[1].enabled != NULL && WeaponDef_GetKind(u->slots[1].enabled) == WEAPON_KIND_MISSILE) {
                const WeaponDamage *d = WeaponDef_GetDamage(u->slots[1].enabled, WEAPON_LEVEL_MAX);
                if (d != NULL && d->damage > best) best = d->damage;
                if (d != NULL && d->damage > 0 && (least == 0 || d->damage < least)) least = d->damage;
            }
        }
        for (int s = 0; s < (veh ? WEAPON_SLOT_COUNT : 1); s++) {
            const WeaponDef *d = NULL;
            int k;
            if (veh) d = e->ext.unit->slots[s].enabled;
            else {
                s32 w = *(const s32 *)(e->vars + 412);
                if (w > 0 && w <= g_world->weapon_def_count) d = g_world->weapon_defs[w - 1];
            }
            if (d == NULL) continue;
            for (k = 0; k < n && defs[k] != d; k++) {}
            if (k == n) {
                if (n == WEAPONS_LOGGED) continue;
                defs[n] = d, slots[n] = kinds[n] = 0, units[n] = turret[n] = 0, n++;
            }
            if (veh) slots[k] |= 1u << s, kinds[k] |= 1u << e->desc->kind, units[k]++;
            else turret[k] = 1;
        }
    }
    g_health = MPB_HEALTH_FIXED > 0 ? MPB_HEALTH_FIXED : best * MPB_HEALTH_ROCKET_HITS;
    game_log_line("mp-balance: arena %d: %d vehicles (bosses %d left as they are), health was %d..%d, rockets' level-3 damage "
                  "%d..%d -> common health %d (%s); projectile pool %d", (int)g_matchLevelChoice + 1, vehicles, bosses,
                  (int)hp_min, (int)hp_max, (int)least, (int)best, (int)g_health,
                  MPB_HEALTH_FIXED > 0 ? "health_fixed" : "health_rocket_hits x the strongest", (int)pool->capacity);
    game_log_line("mp-balance: table ammo_refill %d rocket_speed %d%% rocket_turn %d%% keep_lock %d bomb_radius %d%% "
                  "mine_radius %d%% mines_per_click %d spread %d turret_speed %d%% streak %d + %d per boss",
                  MPB_AMMO_REFILL, MPB_ROCKET_SPEED_PCT, MPB_ROCKET_TURN_PCT, MPB_ROCKET_KEEP_LOCK, MPB_BOMB_RADIUS_PCT,
                  MPB_MINE_RADIUS_PCT, MPB_MINES_PER_CLICK, MPB_MINE_SPREAD, MPB_TURRET_MISSILE_SPEED_PCT,
                  MPB_STREAK_FIRST, MPB_STREAK_STEP);
    for (int k = 0; k < n; k++) log_weapon(defs[k], slots[k], kinds[k], units[k], turret[k]);
}

/* Each vehicle's maximum health is the common one; its health keeps its share. */
static void health_tick(int first)
{
    s32 seen[3][8];
    int seenN[3] = {0, 0, 0};
    if (g_health <= 0) return;
    for (s32 i = 0; i < WORLD_ENTITY_COUNT(g_world) && i < IDS_MAX; i++) {
        Entity *e = g_world->entities[i];
        UnitExt *u;
        s32 h;
        if (!is_vehicle(e)) continue;
        u = e->ext.unit;
        if (u->max_health == g_health || u->max_health <= 0 || is_boss(i + 1)) continue;
        h = u->health <= 0 ? u->health : (s32)((long long)u->health * g_health / u->max_health);
        if (u->health > 0 && h <= 0) h = 1;
        if (first) {
            int k = e->desc->kind - 10, j;
            for (j = 0; j < seenN[k] && seen[k][j] != u->max_health; j++) {}
            if (j == seenN[k] && j < 8) {
                seen[k][seenN[k]++] = u->max_health;
                game_log_line("mp-balance: health kind %d max %d -> %d (unit %d health %d -> %d)", (int)e->desc->kind,
                              (int)u->max_health, (int)g_health, (int)(i + 1), (int)u->health, (int)h);
            }
        } else if (g_healthAgain++ < 6) {
            game_log_line("mp-balance: health unit %d kind %d max %d -> %d again (health %d -> %d)", (int)(i + 1),
                          (int)e->desc->kind, (int)u->max_health, (int)g_health, (int)u->health, (int)h);
        }
        u->max_health = g_health, u->health = h;
    }
}

void MpBalance_Tick(void)
{
    int first;
    if (!MpBalance_Here()) return;
    first = g_tickArena != g_arenas;
    if (first) {
        g_tickArena = g_arenas;
        g_healthAgain = 0;
        arena_setup();
    }
    health_tick(first);
}

/* ---- B2: ammo pickups ---- */

s32 MpBalance_PickupApply(s32 type, s32 amount, Entity *unit)
{
    s32 before, r;
    if (!MpBalance_Here() || type < PICKUP_AMMO1 || type > PICKUP_AMMO3 || !is_vehicle(unit)) return Pickup_Apply(type, amount, unit);
    before = unit->ext.unit->slots[type - 2].ammo;
    r = Pickup_Apply(type, MPB_AMMO_REFILL, unit);
    if (r != 0 && g_pickLogged < 12) {
        g_pickLogged++;
        game_log_line("mp-balance: ammo pickup type %d slot %d amount %d -> %d, unit %d ammo %d -> %d", (int)type, (int)(type - 2),
                      (int)amount, MPB_AMMO_REFILL, (int)unit->value_84, (int)before, (int)unit->ext.unit->slots[type - 2].ammo);
    }
    return r;
}

/* ---- B3, B4: the projectiles' copies of their weapons ---- */

static Patch *patch_for(const WeaponDef *d, int turret, int speed_pct, int radius_pct)
{
    Patch *p;
    for (int i = 0; i < g_patchN; i++) {
        if (g_patch[i].orig == d && g_patch[i].turret == turret) return &g_patch[i];
    }
    if (g_patchN == PATCH_MAX) {
        if (!g_patchFull++) game_log_line("mp-balance: weapon copies full (%d): further weapons keep the game's", PATCH_MAX);
        return NULL;
    }
    p = &g_patch[g_patchN++];
    p->orig = d, p->turret = turret, p->def = *d;
    if ((d->flags & WEAPON_DEF_DAMAGE) != 0 && d->damage != NULL) {
        for (int l = 0; l < WEAPON_LEVEL_MAX; l++) {
            p->damage[l] = d->damage[l];
            p->damage[l].radius = d->damage[l].radius * (f32)radius_pct / 100.0f;
        }
        p->def.damage = p->damage;
    }
    if ((d->flags & WEAPON_DEF_LAUNCH) != 0 && d->launch != NULL) {
        for (int l = 0; l < WEAPON_LEVEL_MAX; l++) {
            p->launch[l] = d->launch[l];
            p->launch[l].speed = d->launch[l].speed * (f32)speed_pct / 100.0f;
        }
        p->def.launch = p->launch;
    }
    game_log_line("mp-balance: patched weapon %d kind %d for %s: speed %.3g -> %.3g, radius %.0f -> %.0f (level 3)", weapon_id(d),
                  (int)WeaponDef_GetKind(d), turret ? "turrets" : "vehicles",
                  p->def.launch == p->launch ? d->launch[2].speed : 0.0f, p->def.launch == p->launch ? p->launch[2].speed : 0.0f,
                  p->def.damage == p->damage ? d->damage[2].radius : 0.0f, p->def.damage == p->damage ? p->damage[2].radius : 0.0f);
    return p;
}

static void patch_projectile(Projectile *p)
{
    const WeaponDef *d = p->def;
    Entity *o = p->owner;
    int kind, veh, turret, speed = 100, radius = 100;
    Patch *pt;
    if (d == NULL || o == NULL || o->desc == NULL) return;
    kind = WeaponDef_GetKind(d);
    veh = is_vehicle(o), turret = o->desc->kind == ENTITY_KIND_TARGET;
    if (kind == WEAPON_KIND_MISSILE) speed = veh ? MPB_ROCKET_SPEED_PCT : turret ? MPB_TURRET_MISSILE_SPEED_PCT : 100;
    else if (kind == WEAPON_KIND_BALLISTIC && veh) radius = MPB_BOMB_RADIUS_PCT;
    else if (kind == WEAPON_KIND_MINE && veh) radius = MPB_MINE_RADIUS_PCT;
    if (speed == 100 && radius == 100) return;
    pt = patch_for(d, turret, speed, radius);
    if (pt != NULL) p->def = &pt->def;
}

/* The projectile Projectile_Spawn just made (the pool's head, numbered seq), or NULL when it made none. */
static Projectile *spawned(u32 seq)
{
    Projectile *p = (Projectile *)PROJECTILE_POOL(g_world)->active;
    return g_projectileSeq != seq && p != NULL && p->seq == seq ? p : NULL;
}

static void extra_mines(Entity *owner, s32 point, WeaponSlot *slot, Entity *target)
{
    s32 before = slot->ammo; /* the caller takes the first mine's ammo after this returns */
    int placed = 1;
    for (int k = 1; k < MPB_MINES_PER_CLICK && slot->ammo > 1; k++) {
        u32 seq = g_projectileSeq;
        Projectile *p;
        g_inSpawn = 1;
        Projectile_Spawn(owner, point, slot, target, 0);
        g_inSpawn = 0;
        p = spawned(seq);
        if (p == NULL) break;
        patch_projectile(p);
        slot->ammo--;
        g_extraSeq[g_extraAt] = p->seq, g_extraK[g_extraAt] = (u8)k;
        g_extraAt = (g_extraAt + 1) % EXTRA_MAX;
        placed++;
    }
    if (g_mineLogged < 8) {
        g_mineLogged++;
        game_log_line("mp-balance: mines unit %d placed %d at one press, ammo %d -> %d", (int)owner->value_84, placed,
                      (int)before, (int)(before - placed));
    }
}

s32 MpBalance_ProjectileSpawn(Entity *owner, s32 point, const WeaponSlot *slot, Entity *target, s32 play_sound)
{
    u32 seq = g_projectileSeq;
    Projectile *p;
    s32 r;
    if (!MpBalance_Here() || owner == NULL || slot == NULL || slot->enabled == NULL) {
        return Projectile_Spawn(owner, point, slot, target, play_sound);
    }
    r = Projectile_Spawn(owner, point, slot, target, play_sound);
    p = spawned(seq);
    if (p == NULL) return r;
    patch_projectile(p);
    if (!g_inSpawn && MPB_MINES_PER_CLICK > 1 && WeaponDef_GetKind(slot->enabled) == WEAPON_KIND_MINE && is_vehicle(owner) &&
        slot >= &owner->ext.unit->slots[1] && slot <= &owner->ext.unit->slots[3]) {
        extra_mines(owner, point, (WeaponSlot *)slot, target);
    }
    return r;
}

/* At its launch an extra mine moves to the side: k 1, 2, 3, 4 -> +1, -1, +2, -2 spreads along the owner's right. */
s32 MpBalance_PlaceMine(Entity *owner, Projectile *p)
{
    s32 r = Projectile_PlaceMine(owner, p);
    if (p == NULL || owner == NULL || owner->body == NULL || !MpBalance_Here()) return r;
    for (int i = 0; i < EXTRA_MAX; i++) {
        if (g_extraK[i] != 0 && g_extraSeq[i] == p->seq) {
            const Mat3 *m = &owner->body->xform.rot;
            int k = g_extraK[i];
            f32 off = (f32)MPB_MINE_SPREAD * (f32)((k + 1) / 2) * ((k & 1) ? 1.0f : -1.0f);
            p->xform.pos.x += m->row[0].x * off;
            p->xform.pos.y += m->row[1].x * off;
            p->xform.pos.z += m->row[2].x * off;
            g_extraK[i] = 0;
            break;
        }
    }
    return r;
}

/* A vehicle's homing missiles: the extra turn, and the lock kept. */
void MpBalance_ProjectilesUpdate(void)
{
    if (MpBalance_Here() && (MPB_ROCKET_TURN_PCT > 100 || MPB_ROCKET_KEEP_LOCK)) {
        for (Projectile *p = (Projectile *)PROJECTILE_POOL(g_world)->active; p != NULL; p = p->next) {
            s32 base, extra;
            if ((p->flags & (PROJECTILE_HOMING | PROJECTILE_PENDING)) != PROJECTILE_HOMING || p->target == NULL ||
                !is_vehicle(p->owner) || p->target->body == NULL || (p->target->state_flags & ENTITY_STATE_HALTED) != 0)
                continue;
            if (MPB_ROCKET_KEEP_LOCK) p->lock_player = NULL;
            base = p->level == WEAPON_LEVEL_MAX ? 8 : p->level == 2 ? 6 : 4;
            extra = (s32)g_frameTicks * (base * (MPB_ROCKET_TURN_PCT - 100) / 100);
            if (extra > 0) {
                Transform_TurnToward(&p->xform, &p->dyn.velocity, &p->target->body->xform.pos, extra, 0.0f, 0.0f, 0.0f, 0.0f,
                                     0.0f, 0.0f, 0.0f, 0.0f);
            }
        }
    }
    Projectiles_Update();
}
