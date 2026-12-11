/* Toy Commander's battle mode: computer opponents ("bots"), .work\battle-ai\DESIGN.md. Off unless asked for.
 *
 * A bot borrows a vehicle the arena already holds: every arena has 27 units per player slot (one per lobby choice), and
 * the slots no one joined keep theirs halted. Bot i takes a unit of a free slot (ground, plane, helicopter in turn,
 * the unit picked by the bots' own seeded generator), a team no human uses, and the arena's own spawn and respawn
 * locators of that unit. It ends the unit's waiting script, so the arena's scripts no longer drive it, and drives it
 * from here:
 *
 *   World_StepPhysics (8c03767e)  wrapped: before the game's physics substeps (Units_ControlListB reads the inputs),
 *                                 each bot writes its unit's steer, pitch and track throttle (meter_shown 0, so
 *                                 Unit_ApplyTrackThrottle ramps the throttle as it does for track-driven units).
 *
 * The brain, per bot, every game tick: Roam (to its goal, below), Get pickup (a pickup goal it needs now), Engage
 * (the nearest enemy in sight, or its goal's turret; aim with the game's Unit_SteerToward, fire guns and secondaries the way the player's
 * fire functions do), Evade (low health, an enemy close), Unstuck (no progress for 2 s: reverse and turn, or climb).
 * Routes come from battle_nav.c's maps, one search at a time across the bots and spread over game ticks (at most
 * PLAN_CASTS body ray casts a tick, so a long route never makes one tick slow); short feeler rays steer around what
 * is close. On a narrow way (the route map measures each ground link's width between drops) a car keeps to the link's
 * middle line and slows before it. Every car feels for the floor ahead of its wheels: with none on one side it aims
 * away from it, with none ahead it backs up and re-aims, except where its route drives off an edge on purpose (a drop
 * link of the maps, from a loft or a ledge to the floor below: such a drop is no fall). A teleport zone on a route (a
 * one-way link of the maps) is driven into slowly, and the route goes on where it lands (a move further in one tick
 * than any vehicle drives is a teleport, never a fall). A car drives straight at a target near across and on about
 * its level; a car target on a ledge above or below, or further off, it chases by route (with no route it gives that
 * target up a while), and a far aircraft it shoots at as it roams on. A roam goal is in the bot's own part of the
 * map, one in LOFT_GOALS in a part it reaches only one way (a loft); Evade's always in its own.
 * Aircraft lead their target (its speed from its last two positions). A plane attacks in passes: a run at
 * the target with its guns, then straight on and up (extend) until it is well past, then a turn back for the next
 * run, rather than circling over the target. Missiles home through the game's own Projectile_Spawn: a bot's unit is
 * not a player's (no ENTITY_STATE_PLAYER), so Projectile_SetLockPlayer keeps the homing.
 *
 * Goals (2026-11-08, .work\bots16\design, "The brain"): every BRAIN_MS, the bots in turn, a bot scores what it could
 * go for and takes the best: a turret its team could take (an ownerless one, or one another team took: a hit switches
 * it to the hitter's team), a pickup it needs (health or fuel when low, ammo for an empty slot, weapon levels), an
 * enemy to hunt (nearer and more wounded score more) or a zone of navstat.py's 4 x 4 grid it has not been in lately.
 * Goals no route map part reaches are skipped. The spread rule divides a goal's score by one plus the other bots
 * heading into its zone. A role (objective runner, hunter or collector, 4:8:3 at 15 bots) weights the kinds, height
 * weights the places (aircraft favour high ones, cars the floor). A goal is kept GOAL_HOLD_MS at least, then until it
 * is gone, reached or beaten by GOAL_MARGIN. A turret goal in sight is the bot's target until its team holds it.
 *
 * Death: a bot's health reaching 0 starts the arena's own death script on it (the one the arena gives each spawned
 * human unit in var[84]), so Deathmatch scoring, the kill table and the wreck are the game's: the attacker's team scores.
 * A bot kill of a human runs the human's own death script, which credits the bot's team. 3 s later (once the script
 * has halted the wreck) the bot respawns at one of its respawn locators with no unit within 200.
 *
 * Deterministic: the bots' own xorshift generator, seeded from a constant (or --battle-bots-seed) and the arena, never
 * rand() or the clock; every bot state changes only here, in the game tick. With --battle-bots 0 (the default) the
 * wrapper only calls World_StepPhysics.
 *
 * The switch: the battle options page's "Computer opponents" row (Off, 1..16), a fifth row this file adds to the match
 * setup screen (Menu_WaitChoice's count 4 -> 5, the row drawn after Menu_DrawMatchSetup's four). The game's own
 * Menu_HandleInput changes it with left and right, as it does the other rows' values. Its text follows the game's
 * language (g_language, as the disc's text files do): "Off" is the game's own text 419 (the Active Environment
 * row's), the label one of four. It is saved in the port's settings as game.battle_bots and read back at start.
 * --battle-bots N (0..15) overrides it, for tests. A battle holds 16 players in all (PLAYERS_MAX): the row offers
 * only the room beside the humans who joined, and a larger saved or asked-for count is cut to it. Bots beyond the
 * free player slots share them: each slot holds 27 units, so a bot takes a slot's unused one; with a human in every
 * slot the bots drive copies of the arena's units (see "The bots' own vehicles" below).
 *
 * Up to CLASSIC_MAX (4) bots the crowd rules below stay off, as before (the route maps' teleports and narrow ways,
 * 2026-11-08, and the goals' brain, do change the play at every count; with 0 bots nothing here runs and no map is built). Above it the
 * bots spawn at their team's garages and every slot's respawn points, keep their roam goals apart, steer apart from
 * a bot close ahead, and the 30 s summary logs the pools' peaks and how long bots were crowded. The game's 40 gun
 * tracers fill above about 12 bots and shots then go without one: the pool is made once at boot (Game_Main ->
 * World_InitAll), before a battle is known, so it is not raised here. Counts above CLASSIC_MAX run below the 150 fps target (the game's own code for the extra vehicles), so
 * the menu says so under the row and the log says so at the match's start.
 *
 * Boss streak (2026-11-14; before it, 2026-11-09's "Boss streaks" raised the player's own unit): a sixth row,
 * "Boss streak" (Off, On; the game's own texts 419 and 418, Active Environment's), saved as game.battle_boss_streaks;
 * --battle-boss-streaks 0|1 overrides it, for tests. Off (the default), nothing below runs: no game call, no change
 * to anyone's play, and guest_scene.c loads nothing. On, in a battle (humans, bots, or both):
 *   - guest_scene.c loads the final duel's mission (aire08Boss) on the arena's load screen and parks a copy of each
 *     of its eight bosses beside the arena, halted and out of every view (GuestScene_BossUnit; a boss whose textures
 *     did not all load is not offered).
 *   - a player is a human (slot 0..3, a joined pad) or a bot (slot 4 + its index). A kill is a unit of another team
 *     brought to 0 health with the player's unit as its attacker (Entity_GetAttackerId, as track_kills): the
 *     killer's streak grows. Dying ends it. The ladder (port/mp_balance.json's streak_first and streak_step, the
 *     user 2026-11-14: the first boss at 3 kills, then one more boss per kill): 3 kills Cyclone, 4 Roly Poly,
 *     5 Vroom-Vroom, 6 Blackjack, 7 Buggy-Wug, 8 Peggy, 9 Sir Aldarak XIII, 10 Huggy Bear (before: 3, 5, ... 17). The player gets the highest boss reached that is
 *     free (parked, not taken by another player, its kind allowed by Vehicle types), else the next lower free one.
 *   - a human takes it with the boss buttons (default L3 + R3 together; Input > "Boss streak: take the boss with",
 *     pad_buttons.c, setting game.battle_boss_button) while driving: the boss appears where the player's vehicle
 *     was, moving as it moved, with full health, fuel and 99 ammo in each weapon (slot 1 left as it is when locked).
 *     The player's own vehicle is parked, not killed: no life lost, no kill or death counted for anyone. Taking a
 *     boss spends the streak; while a boss, a new streak can take a higher boss (the old one is parked).
 *   - a bot takes it at once, the same way (its own unit parked); it goes back to its own unit when it respawns.
 *   - a boss runs no arena script. When a human's boss dies, the human's own unit takes its place and dies there
 *     through the arena's own death script (the explosion, the score, the kill table, the vehicle card and the
 *     respawn are the game's own). Killing a boss counts 3 kills (Huggy Bear 5) on the killer's team score, the
 *     game's own g_gameValues (Hud_DrawScore shows it, the match limit tests it): the death script adds 1 for a
 *     human's boss, Game_SetValue the rest; a bot's boss runs no death script, so all of it is added here.
 *   - bots score a boss higher as a hunting goal (boss_bonus; the spread rule still divides it).
 *   - each human's HUD (Hud_DrawTimeOrScore, 8c028bf8, wrapped) shows the streak as one pip per kill up to the last boss's
 *     (10 pips; taller at each boss, so every rung has a pip the player can see), and "<boss>: L3+R3" when one can be taken, the boss's name while the player is one, else
 *     "<next boss> at N"; the vehicle card names the first boss ("Kill streak 3: Cyclone"); a boss has its name drawn
 *     over it in every other view. The card's rows (planes, helicopters, ground) are as before.
 *   - tests: --battle-boss-grant S,K starts slot S's streak at K kills; --battle-boss-test-end MS ends a human's boss
 *     MS ms after it was taken (health 0, as if the first bot of another team shot it), to show the way back.
 * Log: "battle-ai: boss take slot S rung R <name> unit B from unit U health H/H fuel F/F ammo A A A take T ms",
 * "battle-ai: boss take tallies ...", "battle-ai: boss take +1 s ..." (the kill table and team scores at the take and
 * a second later), "battle-ai: boss take tick T ms", "battle-ai: bot B takes <name> ...", "battle-ai: bot B back in
 * unit U", "battle-ai: streak slot S kills K", "battle-ai: boss slot S (<name>) killed by slot K worth W" (K -1: no
 * player; W 0: no score added), "battle-ai: boss slot S back in unit U (death script D)", "battle-ai: card slot S
 * category C choice N" (a human confirmed the card: C 0 planes, 1 helicopters, 2 ground; N the game's choice,
 * 0..26). Deterministic: no randomness at all. */
#include "game.h"
#include "platform.h"
#include "game_log.h"
#include "battle_nav.h"
#include "battle_ai.h"
#include "mp_balance.h" /* the multiplayer balance and its table (streak ladder) */
#include "mp_balance_table.h"
#include "menu_pointer.h" /* the match setup rows by the mouse */
#include "game_fixes.h"
#include "battle_vehicles.h"
void GuestScene_DumpTick(void);
s32 GuestScene_BossUnit(int r); /* guest_scene.c: rung r's parked boss in this arena, or 0 */
#include "pad_buttons.h"

#define PLAYERS_MAX 16 /* humans and bots together in one battle */
#define BOT_MAX (PLAYERS_MAX - 1)
#define CLASSIC_MAX 4  /* up to this many bots play exactly as they did before (recordings stay identical) */
#define CROWD 250.0f   /* bots this close are crowded: the summary counts it; above CLASSIC_MAX they steer apart */
#define GOAL_APART 600.0f /* above CLASSIC_MAX, a roam goal keeps this far from the other bots' goals */
#define LOC_MAX 64
#define FALL_DROP 80.0f /* a car that drops this far in 500 ms fell off a ledge or walkway (log only) */
#define ROUTE_MAX 48
#define SAMPLES 7          /* position samples every 500 ms: 3 s */
#define IDS_MAX 2048
#define SCAN_MS 250
#define PLAN_MS 1000
#define RESPAWN_MS 3000
#define RESPAWN_MAX_MS 10000
#define RELAX_MS 5000       /* after this long without a free locator, any will do */
#define UNSTUCK_AFTER_MS 2000
#define UNSTUCK_MS 1500
#define STUCK_RESPAWN_MS 12000
#define HOVER_R 300.0f    /* a helicopter not fighting that stays within this of one spot ... */
#define HOVER_MS 20000    /* ... this long respawns: one spinning under a table moves enough to reset last_move */
#define SUMMARY_MS 30000
#define SIGHT 3500.0f
#define GUN_RANGE 3000.0f
#define LAUNCH_MS 1500
#define SPAWN_CLEAR 200.0f
#define PICKUP_MS 20000     /* a pickup not reached in this long is given up for as long */
#define AMMO_NEAR 1200.0f   /* with a target in sight, ammo is fetched only from this near */
#define TRIP_SPOT 600.0f    /* Unstuck trips this close to the last one, within TRIP_MS, are one spot (a corner, */
#define TRIP_MS 25000       /* or a wall it slides along) */
#define PLAN_CASTS 150      /* body ray casts the route search may spend in one game tick */
#define LEAD_MAX_MS 600     /* an aircraft leads its target by up to this long */
#define PASS_EXTEND_MS 4000 /* a plane's pass: straight on and up for this long at most, */
#define PASS_CLEAR 1500.0f  /* or until this far (across) from the target, */
#define PASS_TURN_MS 6000   /* then turns back for at most this long */
#define JUMP 150.0f         /* a vehicle further than this (plus JUMP_SPEED over the tick) from where it was a tick */
#define JUMP_SPEED 4.0f     /* before was teleported: no vehicle drives 4 units a ms */
#define NARROW_HOLD_MS 1000 /* a car keeps its narrow-way care this long after its route leaves one */
#define NARROW_NEAR 4.0f    /* car widths before a narrow way (or a teleport's entry) the care starts */
#define NARROW_FAST 0.6f    /* the most throttle on a narrow way, lined up with it */
#define NARROW_SLOW 0.35f   /* and while turning onto it */
#define EDGE_AHEAD 1.4f     /* edge feelers: this many car widths ahead, */
#define EDGE_SIDE 0.45f     /* at the wheels (this far to each side) and in the middle */
#define EDGE_SHIFT 0.35f    /* no floor on one side: the aim moves this many car widths the other way */
#define EDGE_BACK_MS 700    /* no floor ahead: back up this long, then re-aim */
#define DROP_HOLD_MS 1500   /* a car's drops this long after it last aimed at a drop link's foot are its route's, no falls */
#define SPAWN_DROP_MS 1000  /* nor are drops this soon after a spawn (a locator above the floor) */
#define TELE_SLOW 0.35f     /* the most throttle close to a teleport's entry: the zone keeps the car's speed */
#define ENGAGE_DIRECT 1200.0f /* a car drives straight at a target this near across, */
#define ENGAGE_DY 1.5f      /* and a car target no more car widths above or below it (else it chases by route) */
#define CHASE_MOVE 500.0f   /* a chase's route is planned again once the target is this far from its goal */
#define CHASE_HOLD_MS 4000  /* after the edge feelers turned it back on its way straight at a target: chase by route */
#define LOFT_GOALS 4        /* a roam goal from the main part is in a part reached only one way 1 in this many times */
#define BRAIN_MS 2000       /* a bot weighs its goals this often, the bots in turn (bot i at i * BRAIN_MS / bots) */
#define BRAIN_MIN_MS 250    /* and with its goal gone, no sooner than this after the last time */
#define GOAL_HOLD_MS 4000   /* a goal is kept this long at least (unless gone or reached), */
#define GOAL_MARGIN 1.25f   /* then until another scores this many times more */
#define SKIP_MS 10000       /* a turret or enemy no route reaches (or a turret reached with no shot at it) waits this long */
#define DIST_HALF 1500.0f   /* a goal this far scores half what it would close by */
#define HIGH_UP 400.0f      /* this far above the main floor is high: aircraft favour it, cars the floor */
#define HUNT_FAR 9000.0f    /* enemies further than this are not hunted */
#define ZONE_N 4            /* zones: navstat.py's 4 x 4 grid over the maps' nodes */
#define ZONES (ZONE_N * ZONE_N)
#define ZONE_PICKS 32       /* goal nodes kept per zone and layer */
#define ZONE_STALE_MS 60000 /* a zone not visited for this long scores in full */
#define TURRET_MAX 16
#define TURRET_NEAR 250.0f  /* a ray to a turret that stops this close to it reached it (turrets are solid scenery) */
#define TURRET_W 60.0f      /* the goals' scores close by, before need, role, height and the spread rule */
#define PICKUP_W 100.0f
#define ENEMY_W 40.0f
#define ZONE_W 25.0f
#define STREAK_PLAYERS (4 + BOT_MAX) /* humans 0..3, bots 4.. */
#define STREAK_PIPS (MPB_STREAK_FIRST + 7 * MPB_STREAK_STEP) /* the last boss's kills: every rung has its pip */
#define BOUNTY_W 40.0f      /* a boss's bounty per kill it is worth, added to an enemy's hunting score */
#define CARD_OK 0x10u       /* the respawn card's buttons (Hud_DrawPlayerCard's pressed bits) */
#define CARD_LEFT 0x1100u
#define CARD_RIGHT 0x2200u
#define CARD_UP 0x0440u     /* up and down: the game's vertical menus' bits (Menu_HandleInput) */
#define CARD_DOWN 0x0880u
#define CARD_ROWS 3         /* the card's categories with boss streaks on: planes, helicopters, ground */

enum { ST_DEAD, ST_ROAM, ST_PICKUP, ST_ENGAGE, ST_EVADE, ST_UNSTUCK };
enum { PASS_RUN, PASS_EXTEND, PASS_TURN }; /* a plane's attack pass */
static const char *const k_states[] = {"dead", "roam", "pickup", "engage", "evade", "unstuck"};
enum { GOAL_NONE, GOAL_FREE, GOAL_TURRET, GOAL_PICKUP, GOAL_ENEMY, GOAL_ZONE }; /* FREE: set outside the brain (evade,
                                                                                  * unstuck, a fallback node) */
static const char *const k_goals[] = {"none", "free", "turret", "pickup", "enemy", "zone"};
enum { ROLE_OBJECTIVE, ROLE_HUNTER, ROLE_COLLECTOR };
static const char *const k_roles[] = {"objective", "hunter", "collector"};
/* A role's weights on a turret, a pickup, an enemy and a zone: leanings, not rules (a pickup needed now scores at
 * least twice its plain weight whatever the role, so a hunter low on health still goes for health). */
static const float k_roleW[3][4] = {{3.0f, 1.0f, 0.7f, 1.0f}, {0.6f, 0.8f, 2.0f, 0.8f}, {0.8f, 2.5f, 0.7f, 1.2f}};

typedef struct Bot {
    Entity *e;
    s32 id;
    int slot, team, kind, layer;
    int state, alive, pending;
    u32 state_until, died_at, wait_from;
    float goal[3];
    int has_goal;
    float route[ROUTE_MAX][3];
    int route_n, route_i;
    u32 next_plan;
    s32 target;
    float target_d;
    u32 next_scan, next_launch;
    float samples[SAMPLES][3]; /* [0] newest */
    int sample_n;
    u32 next_sample, last_move, unstuck_ok;
    int turn_sign;
    Entity *pickup, *skip_pickup;
    u32 skip_until, fail_until;
    s32 eng_target, eng_hp, ignore; /* the target engaged, its health when last hurt; one given up on */
    u32 eng_since, ignore_until;
    int shots, launches;
    int kills, teamkills, deaths, trips, stuck_respawns, plans, plan_fails, aimed, fail_run;
    int reached, falls;        /* log only: roam or pickup goals reached; a car's drops of over FALL_DROP in 500 ms,
                                * but for its route's drop links and off a spawn locator (drops, spawn_drops) */
    u32 stuck_ms, pickup_since, fire_start, last_shot;
    float anchor[3]; /* a helicopter's spot since anchor_at (HOVER_R, HOVER_MS) */
    u32 anchor_at;
    s32 dealt;
    float trip_pos[3];
    u32 trip_at;
    int trip_repeat;
    int pass;                  /* PASS_*: the plane's attack pass */
    u32 pass_until;
    float pass_dir[3];
    s32 seen_id;               /* the target last seen, where and when: its speed (units per ms) for leading it */
    float seen_pos[3], tvel[3];
    u32 seen_at;
    u32 open_at; /* an aircraft's way to its route point: when it was last tested, for which point, and open */
    float open_aim[3];
    int open_ok;
    float route_w[ROUTE_MAX];  /* the narrowest free width between drops on the way to each route point (ground) */
    u8 route_t[ROUTE_MAX];     /* 1: the route point is a teleport's entry, passed only by being sent on */
    float last_pos[3];         /* the position a tick before (at last_at), to see a teleport */
    u32 last_at;
    int last_ok, jumped;       /* last_pos is set; teleported since the last progress sample */
    u32 narrow_until, back_until; /* a car's narrow-way care; its backing up from an edge */
    u32 narrow_ms;             /* log only: time with the narrow-way care on */
    int teleports, edge_backs; /* log only: teleports taken; backs from an edge */
    u8 route_d[ROUTE_MAX];     /* 1: the route point is a drop link's foot, reached by driving off an edge */
    u32 drop_until, spawn_at;  /* a car's planned drop (its drops till then are no falls); when it last spawned */
    u32 chase_until;           /* a car chases its target by route, never straight, till then */
    int direct, chase_plan;    /* the car drove straight at its target last tick; the search under way is a chase's */
    int drops, spawn_drops;    /* log only: a car's drops by its route's drop links, and off a spawn locator */
    int role;                  /* ROLE_*, from the bot's index */
    int goal_kind, goal_urgent; /* GOAL_*: what the goal is; 1: a pickup needed now (health or fuel low) */
    s32 goal_id;               /* a turret's or enemy's entity id, a pickup's type, a zone's number */
    float goal_score;          /* its score when chosen */
    u32 goal_since, goal_hold; /* chosen when; a FREE goal is kept until goal_hold */
    u32 next_brain, brain_min; /* the bot's next turn to weigh its goals; the soonest one with its goal gone */
    s32 skip_id;               /* a turret or enemy left until skip_id_until */
    u32 skip_id_until;
    u32 zone_seen[ZONES];      /* when the bot was last in each zone */
    int goals, taken, pickups, hunts, zone_goals; /* log only: goals chosen, turrets its shots took, pickup goals
                                                   * reached, enemy and zone goals chosen */
    s32 home_id;               /* while it drives the boss copy: its own unit (0: it drives its own), */
    Entity *home;              /* whose variables hold its locators, */
    int home_kind;             /* and that unit's kind */
} Bot;

static float sq(float x) { return x > 0.0f ? sh4_fsqrt_rm(x) : 0.0f; }

/* A number in decimal or 0x hex (game.h declares atoi but not strtoul). */
static u32 parse_u32(const char *v)
{
    u32 n = 0;
    if (v[0] == '0' && (v[1] == 'x' || v[1] == 'X')) {
        for (v += 2; *v; v++) {
            int d = *v >= '0' && *v <= '9' ? *v - '0' : *v >= 'a' && *v <= 'f' ? *v - 'a' + 10 : *v >= 'A' && *v <= 'F' ? *v - 'A' + 10 : -1;
            if (d < 0) break;
            n = n * 16u + (u32)d;
        }
        return n;
    }
    for (; *v >= '0' && *v <= '9'; v++) n = n * 10u + (u32)(*v - '0');
    return n;
}

static int g_parsed, g_override = -1, g_menuBots, g_menuSaved, g_trace;
static int g_grantS = -1, g_grantK, g_testEnd; /* tests: --battle-boss-grant S,K; --battle-boss-test-end MS */
static int g_hpTrace; /* test: --battle-boss-hp-trace, slot 0's unit's health and each hit on it (log only) */
static int g_streakOverride = -1, g_streakMenu, g_streakSaved; /* boss streaks: --battle-boss-streaks, the menu's */
static u32 g_nextTrace;
static u32 g_seed0 = 0x5eed7c01u, g_rng;
static int g_seenBakes = -1;
static Bot g_bots[BOT_MAX];
static int g_botCount;
static s32 g_deathScript;
static u8 g_wasAlive[IDS_MAX];
static s32 g_lastHp[IDS_MAX];
#define BAD_MAX 16
static float g_bad[BAD_MAX][3]; /* ground spots where a bot kept getting stuck: goals and routes keep away */
static int g_badCount;

static int near_bad(const float *p, float r)
{
    for (int i = 0; i < g_badCount; i++) {
        float x = p[0] - g_bad[i][0], y = p[1] - g_bad[i][1], z = p[2] - g_bad[i][2];
        if (x * x + y * y + z * z < r * r) return 1;
    }
    return 0;
}

static void add_bad(const float *p)
{
    if (near_bad(p, 150.0f)) return;
    if (g_badCount < BAD_MAX) g_badCount++;
    for (int i = g_badCount - 1; i > 0; i--) g_bad[i][0] = g_bad[i - 1][0], g_bad[i][1] = g_bad[i - 1][1], g_bad[i][2] = g_bad[i - 1][2];
    g_bad[0][0] = p[0], g_bad[0][1] = p[1], g_bad[0][2] = p[2];
}
static u32 g_nextSummary;
static int g_planBot = -1;            /* the bot whose route search is under way (-1: none) */
static float g_planGoal[3];             /* its goal when it started */
static float g_planRoute[ROUTE_MAX][3]; /* the search's result */
static float g_planWidth[ROUTE_MAX];    /* and its points' widths and teleport entries (BattleNav_PathInfo) */
static int g_planTele[ROUTE_MAX];
static int g_planDrop[ROUTE_MAX];
extern int g_prof_on;                   /* the kit's profiler (--prof on): time lines in the log, nothing else */
#define PICK_MAX 128
static Entity *g_pickEnt[PICK_MAX];     /* the ground map part each pickup is in (pickups stay put), once per arena */
static int g_pickPart[PICK_MAX], g_pickCount;

static int clamp_bots(int n) { return n < 0 ? 0 : n > BOT_MAX ? BOT_MAX : n; }

static int is_unit(const Entity *e);
static s32 var_at(const Entity *e, int off);
static Entity *entity_at(s32 id);

/* Humans in the match (joined pads), and the bots there is room for beside them: PLAYERS_MAX in all. */
static int humans(void)
{
    int n = 0;
    for (int p = 0; p < 4; p++) n += g_playerSetups[p].state == 3;
    return n;
}

static int bot_room(void) { int h = humans(); return PLAYERS_MAX - (h > 0 ? h : 1); }

/* With a human in every slot: the bots' own vehicles, entity ids g_copyFirst + 1 .. g_copyFirst + g_copyN. */
static s32 g_copyFirst, g_copyN;
static int g_copyFiltered;

static int is_copy(s32 id) { return g_copyN > 0 && id > g_copyFirst && id <= g_copyFirst + g_copyN; }

/* Above CLASSIC_MAX bots: every slot's spawn and respawn locators, gathered at setup, so 15 bots spread over the
 * arena's 36 rather than queueing at their own slot's 6. */
static s32 g_locs[4][LOC_MAX]; /* [team]: that team's garages in every slot, then every slot's respawn points */
static int g_locN[4], g_locCount;
static int g_crowdMs[BOT_MAX + 1];
static u32 g_nextCrowd;
static s32 g_peak[4], g_fullTicks[4]; /* projectiles, tracers, world objects, events: the most in use, ticks full */

static void add_loc(int team, s32 id)
{
    if (id <= 0 || g_locN[team] >= LOC_MAX) return;
    for (int i = 0; i < g_locN[team]; i++) {
        if (g_locs[team][i] == id) return;
    }
    g_locs[team][g_locN[team]++] = id;
}

/* One unit of each slot carries that slot's locators in its vars: 444 + 4 * team the garage, 488.. the respawns.
 * Each team gets its own garages first, then the respawn points every team shares. */
static void gather_locators(void)
{
    int seen = 0;
    s32 first[4] = {0, 0, 0, 0};
    g_locCount = 0;
    for (int t = 0; t < 4; t++) g_locN[t] = 0;
    for (s32 k = 0; k < WORLD_ENTITY_COUNT(g_world); k++) {
        Entity *e = g_world->entities[k];
        int slot;
        if (!is_unit(e)) continue;
        slot = e->ext.unit->player_index_init;
        if (slot < 0 || slot > 3 || (seen & (1 << slot))) continue;
        seen |= 1 << slot;
        first[slot] = k + 1;
        for (int t = 0; t < 4; t++) add_loc(t, var_at(e, 444 + 4 * t));
    }
    for (int slot = 0; slot < 4; slot++) {
        Entity *e = entity_at(first[slot]);
        if (e == NULL) continue;
        for (int i = 0; i < 5; i++) {
            for (int t = 0; t < 4; t++) add_loc(t, var_at(e, 488 + 4 * i));
        }
    }
    for (int t = 0; t < 4; t++) g_locCount += g_locN[t];
    game_log_line("battle-ai: shared locators %d %d %d %d", g_locN[0], g_locN[1], g_locN[2], g_locN[3]);
}

/* The scans' spacing: SCAN_MS over the bots in play, never over fewer than 4, so up to 4 bots keep the spacing
 * (and the play) they had when 4 was the most. */
static u32 g_scanStep = SCAN_MS / 4;

/* The bots asked for: --battle-bots when given, else the menu's choice (saved as game.battle_bots; a run that reads no
 * settings, such as a headless one, starts at 0). */
int BattleAi_Count(void)
{
    if (!g_parsed) {
        const char *v = host_arg("--battle-bots"), *s = host_arg("--battle-bots-seed");
        const char *bs = host_arg("--battle-boss-streaks");
        g_parsed = 1;
        if (v != NULL) g_override = clamp_bots(atoi(v));
        g_menuBots = g_menuSaved = clamp_bots(port_setting_get_int("game.battle_bots", 0));
        if (bs != NULL) g_streakOverride = atoi(bs) != 0;
        {
            const char *gr = host_arg("--battle-boss-grant"), *te = host_arg("--battle-boss-test-end");
            if (gr != NULL) {
                const char *c = gr;
                g_grantS = atoi(gr);
                while (*c && *c != ',') c++;
                g_grantK = *c == ',' ? atoi(c + 1) : 0;
            }
            if (te != NULL) g_testEnd = atoi(te);
            g_hpTrace = host_arg("--battle-boss-hp-trace") != NULL;
        }
        g_streakMenu = g_streakSaved = port_setting_get_int("game.battle_boss_streaks", 0) != 0;
        if (s != NULL) g_seed0 = parse_u32(s);
        g_trace = host_arg("--battle-bots-trace") != NULL;
    }
    return g_override >= 0 ? g_override : g_menuBots;
}

/* Boss streaks asked for: --battle-boss-streaks when given, else the menu's choice (game.battle_boss_streaks). */
static int streaks_on(void)
{
    (void)BattleAi_Count();
    return g_streakOverride >= 0 ? g_streakOverride : g_streakMenu;
}

/* The boss copies (guest_scene.c) are wanted in a battle: boss streak on, and not turned off
 * (--battle-boss-copy 0). */
int BattleAi_BossCopyWanted(void)
{
    static int s_off = -1;
    if (s_off < 0) {
        const char *v = host_arg("--battle-boss-copy");
        s_off = v != NULL && atoi(v) == 0;
    }
    return !s_off && streaks_on();
}

static u32 rnd(void)
{
    u32 x = g_rng;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    return g_rng = x;
}

static int rnd_n(int n) { return n > 0 ? (int)(rnd() % (u32)n) : 0; }

/* ---- Small helpers ---- */

static s32 var_at(const Entity *e, int off) { return *(const s32 *)(e->vars + off); }

static int is_unit(const Entity *e)
{
    return e != NULL && e->desc != NULL && e->desc->kind >= 10 && e->desc->kind <= 12 && e->body != NULL &&
           e->ext.base != NULL;
}

static Entity *entity_at(s32 id)
{
    if (id <= 0 || id > WORLD_ENTITY_COUNT(g_world)) return NULL;
    return g_world->entities[id - 1];
}

static int live(const Entity *e)
{
    return is_unit(e) && (e->state_flags & (ENTITY_STATE_HALTED | ENTITY_STATE_ACTIVE)) == ENTITY_STATE_ACTIVE &&
           e->ext.unit->health > 0;
}

static void pos_of(const Entity *e, float p[3])
{
    const Vec3 *v = &e->body->xform.pos;
    p[0] = v->x, p[1] = v->y, p[2] = v->z;
}

static void fwd_of(const Entity *e, float f[3])
{
    const Mat3 *m = &e->body->xform.rot;
    f[0] = m->row[0].z, f[1] = m->row[1].z, f[2] = m->row[2].z;
}

static float dist3(const float *a, const float *b)
{
    float x = a[0] - b[0], y = a[1] - b[1], z = a[2] - b[2];
    return sq(x * x + y * y + z * z);
}

static float distxz(const float *a, const float *b)
{
    float x = a[0] - b[0], z = a[2] - b[2];
    return sq(x * x + z * z);
}

/* dir rotated about the vertical by deg degrees (0, 35, 60, 90 or 100 either way), flattened and normalised. */
static void turn_xz(const float *dir, float deg, float *out)
{
    float a = deg < 0.0f ? -deg : deg, c, s, x = dir[0], z = dir[2], len;
    if (a < 1.0f) c = 1.0f, s = 0.0f;
    else if (a < 40.0f) c = 0.819152f, s = 0.573576f;
    else if (a < 70.0f) c = 0.5f, s = 0.866025f;
    else if (a < 95.0f) c = 0.0f, s = 1.0f;
    else c = -0.173648f, s = 0.984808f;
    if (deg < 0.0f) s = -s;
    out[0] = x * c - z * s, out[1] = 0.0f, out[2] = x * s + z * c;
    len = sq(out[0] * out[0] + out[2] * out[2]);
    if (len > 1e-6f) out[0] /= len, out[2] /= len;
}

static float eye_h(const Bot *b) { return b->layer == NAV_GROUND ? 33.0f : 0.0f; }

static int sight(const float *a, const float *b)
{
    float pa[3] = {a[0], a[1] + 30.0f, a[2]}, pb[3] = {b[0], b[1] + 30.0f, b[2]};
    return !BattleNav_Ray(pa, pb, NULL);
}

/* As sight(), to a solid target (a turret): the ray may end on the target itself. */
static int sight_solid(const float *a, const float *b)
{
    float pa[3] = {a[0], a[1] + 30.0f, a[2]}, pb[3] = {b[0], b[1] + 30.0f, b[2]}, hit[3];
    return !BattleNav_Ray(pa, pb, hit) || dist3(hit, pb) < TURRET_NEAR;
}

static Bot *bot_of(s32 id)
{
    for (int i = 0; i < g_botCount; i++) {
        if (g_bots[i].id == id) return &g_bots[i];
    }
    return NULL;
}

/* ---- Script threads ---- */

/* Ends the unit's main script thread (and its children) through the thread's own end section. */
static void end_thread(Entity *e)
{
    s32 t = ENTITY_SCRIPT_THREAD(e);
    if (t >= 0 && g_slotPool != NULL && t < g_slotPool->capacity) {
        ScriptThread *th = (ScriptThread *)(g_slotPool->items + t * SLOT_ITEM_SIZE);
        if (th->flags != 0 && th->entity_id == (s32)e->value_84 && th->end != NULL) {
            s32 was = g_currentEntityId;
            g_currentEntityId = (s32)e->value_84;
            (void)Script_Run(th->end, t);
            g_currentEntityId = was;
        }
    }
    ENTITY_SCRIPT_THREAD(e) = -1;
}

/* The arena's death script: what a spawned human unit has in var[84]. */
static void find_death_script(void)
{
    for (s32 i = 0; i < WORLD_ENTITY_COUNT(g_world) && i < IDS_MAX; i++) {
        Entity *e = g_world->entities[i];
        s32 p;
        if (!is_unit(e) || bot_of((s32)e->value_84) != NULL) continue;
        p = e->ext.unit->player_index_init;
        if (p < 0 || p > 3 || g_playerSetups[p].state != 3 || (e->state_flags & ENTITY_STATE_HALTED)) continue;
        if (var_at(e, 84) > 0) {
            g_deathScript = var_at(e, 84);
            game_log_line("battle-ai: death script %d (from unit %d)", (int)g_deathScript, (int)e->value_84);
            return;
        }
    }
}

/* ---- The brain's map, once per arena: turrets, zones, roles ----
 * Turrets (.work\bots16\DESIGN_FACTS.md, "Objectives"; arena 1's script blobs 87-99): kind-8 targets that fire
 * FireWeapon(var[412]) at the nearest enemy. Their team is UnitExt.team (ext word 0x124, SetValue124). One ownerless
 * at the start (team 8: the neutral ones) watches for hits (blob 92): a hit by another team switches it to the
 * hitter's team (blob 96), each time. Team turrets (team 0..3 from the start) never switch. Neutral ones are halted
 * with Active Environment off, team ones without their team or outside team games (blob 87): a halted or wrecked
 * turret is not there. Garages and flags are kind 8 too, with 100000 health and no weapon. */

static s32 g_turret[TURRET_MAX];         /* entity ids */
static u8 g_turretOwnerless[TURRET_MAX]; /* 1: ownerless at the start, so a team's hit takes it */
static u8 g_turretCar[TURRET_MAX];       /* 1: a car's map has floor at its height close by (a car's guns fire level) */
static int g_turretPart[TURRET_MAX][NAV_LAYERS]; /* the map part about it, per layer (-1: none) */
static int g_turretCount;
static float g_zone0[2], g_zoneInv[2];   /* zones: navstat.py's 4 x 4 grid over the maps' nodes, 400 wider each way */
static float g_floorY;                   /* the main floor: the median ground node's height (as navstat.py's) */
static int g_zoneN[NAV_LAYERS][ZONES];   /* goal nodes kept per zone, spread over the zone's nodes */
static int g_zoneNode[NAV_LAYERS][ZONES][ZONE_PICKS];
static float g_zoneMid[NAV_LAYERS][ZONES][3]; /* the middle of a zone's nodes */

/* Bot i's role: each bot in turn takes the role furthest behind its share (objective runner 4, hunter 8, collector 3
 * of 15), so every count keeps about those shares: 1 bot is a hunter, 2 add a runner, 4 add a hunter and a collector. */
static int role_of(int i)
{
    static const int share[3] = {4, 8, 3};                                     /* by ROLE_*, of 15 */
    static const int order[3] = {ROLE_HUNTER, ROLE_OBJECTIVE, ROLE_COLLECTOR}; /* ties */
    int got[3] = {0, 0, 0}, r = ROLE_HUNTER;
    for (int k = 0; k <= i; k++) {
        int best = -1000;
        for (int j = 0; j < 3; j++) {
            int c = order[j], behind = share[c] * (k + 1) - 15 * got[c];
            if (behind > best) best = behind, r = c;
        }
        got[r]++;
    }
    return r;
}

static int zone_of(const float *p)
{
    int x = (int)((p[0] - g_zone0[0]) * g_zoneInv[0]), z = (int)((p[2] - g_zone0[1]) * g_zoneInv[1]);
    x = x < 0 ? 0 : x >= ZONE_N ? ZONE_N - 1 : x;
    z = z < 0 ? 0 : z >= ZONE_N ? ZONE_N - 1 : z;
    return z * ZONE_N + x;
}

/* The bot's next turn to weigh its goals: bot i's turns are i * BRAIN_MS / bots into each BRAIN_MS, so the bots'
 * turns are spread over the ticks. */
static u32 brain_slot(const Bot *b, u32 now)
{
    u32 ph = (u32)(b - g_bots) * BRAIN_MS / (u32)(g_botCount > 0 ? g_botCount : 1);
    return now < ph ? ph : now + BRAIN_MS - (now - ph) % BRAIN_MS;
}

/* A turret: a kind-8 target with a turret's weapon (var[412]) and less than a garage's or flag's 100000 health
 * (checked first: their script variables may stop short of 412). */
static int is_turret(const Entity *e)
{
    return e != NULL && e->desc != NULL && e->desc->kind == ENTITY_KIND_TARGET && e->body != NULL && e->ext.base != NULL &&
           e->vars != NULL && e->ext.unit->max_health < 50000 && var_at(e, 412) > 0;
}

static int turret_up(const Entity *e) { return (e->state_flags & ENTITY_STATE_HALTED) == 0 && e->ext.unit->health > 0; }

static int turret_index(s32 id)
{
    for (int i = 0; i < g_turretCount; i++) {
        if (g_turret[i] == id) return i;
    }
    return -1;
}

/* The bot's team could take turret i: it is there, it was ownerless at the start (or is now), and its team is
 * another. */
static int turret_open(const Bot *b, int i)
{
    Entity *e = i >= 0 && i < g_turretCount ? entity_at(g_turret[i]) : NULL;
    s32 team;
    if (e == NULL || !turret_up(e)) return 0;
    team = e->ext.unit->team;
    return team != b->team && (g_turretOwnerless[i] || team >= 4);
}

/* id is the turret of the bot's goal and its team could take it: a target to shoot until it does. */
static int capture_target(const Bot *b, s32 id)
{
    return id != 0 && b->goal_kind == GOAL_TURRET && b->goal_id == id && turret_open(b, turret_index(id));
}

/* What a bot may keep as its target: an enemy unit alive, or its goal's turret. */
static int targetable(const Bot *b, s32 id, Entity *e) { return live(e) || (e != NULL && capture_target(b, id)); }

/* Once per arena with bots: the zones' grid and goal nodes, the main floor's height, and the turrets. Reads the maps
 * and the entities only. */
static void brain_setup(void)
{
    static int s_bins[256];
    float lo[2] = {1e30f, 1e30f}, hi[2] = {-1e30f, -1e30f}, ylo = 1e30f, yhi = -1e30f, p[3], span;
    int cnt[ZONES], seen[ZONES], ground = 0, ownerless = 0, by_car = 0, l, i, k, z;
    for (l = 0; l < NAV_LAYERS; l++) {
        for (i = 0; i < BattleNav_NodeCount(l); i++) {
            (void)BattleNav_Node(l, i, p);
            if (p[0] < lo[0]) lo[0] = p[0];
            if (p[0] > hi[0]) hi[0] = p[0];
            if (p[2] < lo[1]) lo[1] = p[2];
            if (p[2] > hi[1]) hi[1] = p[2];
            if (l != NAV_GROUND) continue;
            if (p[1] < ylo) ylo = p[1];
            if (p[1] > yhi) yhi = p[1];
            ground++;
        }
    }
    if (lo[0] > hi[0]) lo[0] = lo[1] = hi[0] = hi[1] = 0.0f;
    if (ground == 0) ylo = yhi = 0.0f;
    for (k = 0; k < 2; k++) {
        g_zone0[k] = lo[k] - 400.0f;
        g_zoneInv[k] = (float)ZONE_N / (hi[k] - lo[k] + 800.0f);
    }
    span = yhi - ylo + 1.0f; /* the median ground node's height, to a 256th of the heights' span */
    for (i = 0; i < 256; i++) s_bins[i] = 0;
    for (i = 0; i < BattleNav_NodeCount(NAV_GROUND); i++) {
        int bin;
        (void)BattleNav_Node(NAV_GROUND, i, p);
        bin = (int)((p[1] - ylo) * 256.0f / span);
        s_bins[bin < 0 ? 0 : bin > 255 ? 255 : bin]++;
    }
    g_floorY = ylo;
    for (i = 0, k = 0; i < 256; i++) {
        k += s_bins[i];
        if (2 * k >= ground) {
            g_floorY = ylo + ((float)i + 0.5f) * span / 256.0f;
            break;
        }
    }
    for (l = 0; l < NAV_LAYERS; l++) { /* each zone's goal nodes: up to ZONE_PICKS, evenly through its nodes */
        for (z = 0; z < ZONES; z++) {
            cnt[z] = seen[z] = g_zoneN[l][z] = 0;
            g_zoneMid[l][z][0] = g_zoneMid[l][z][1] = g_zoneMid[l][z][2] = 0.0f;
        }
        for (i = 0; i < BattleNav_NodeCount(l); i++) {
            if (BattleNav_Node(l, i, p) < 0) continue; /* in a teleport zone: never a goal */
            z = zone_of(p);
            cnt[z]++;
            g_zoneMid[l][z][0] += p[0], g_zoneMid[l][z][1] += p[1], g_zoneMid[l][z][2] += p[2];
        }
        for (z = 0; z < ZONES; z++) {
            if (cnt[z] > 0) for (k = 0; k < 3; k++) g_zoneMid[l][z][k] /= (float)cnt[z];
        }
        for (i = 0; i < BattleNav_NodeCount(l); i++) {
            if (BattleNav_Node(l, i, p) < 0) continue;
            z = zone_of(p);
            k = seen[z]++;
            if (k * ZONE_PICKS / cnt[z] != (k + 1) * ZONE_PICKS / cnt[z] && g_zoneN[l][z] < ZONE_PICKS)
                g_zoneNode[l][z][g_zoneN[l][z]++] = i;
        }
    }
    g_turretCount = 0;
    for (k = 0; k < WORLD_ENTITY_COUNT(g_world); k++) {
        Entity *e = g_world->entities[k];
        float q[3];
        if (!is_turret(e) || g_turretCount == TURRET_MAX) continue;
        i = g_turretCount++;
        g_turret[i] = k + 1;
        g_turretOwnerless[i] = (u8)(e->ext.unit->team >= 4);
        pos_of(e, q);
        for (l = 0; l < NAV_LAYERS; l++) g_turretPart[i][l] = BattleNav_Part(l, q);
        g_turretCar[i] = 0;
        for (z = 0; z < BattleNav_NodeCount(NAV_GROUND) && !g_turretCar[i]; z++) {
            if (BattleNav_Node(NAV_GROUND, z, p) >= 0 && distxz(p, q) < 600.0f && p[1] > q[1] - 250.0f && p[1] < q[1] + 100.0f)
                g_turretCar[i] = 1;
        }
        ownerless += g_turretOwnerless[i], by_car += g_turretCar[i];
        if (g_trace) {
            game_log_line("battle-ai: turret %d unit %d team %d at %.0f %.0f %.0f health %d parts %d %d car %d", i, k + 1,
                          (int)e->ext.unit->team, q[0], q[1], q[2], (int)e->ext.unit->health, g_turretPart[i][NAV_GROUND],
                          g_turretPart[i][NAV_AIR], g_turretCar[i]);
        }
    }
    game_log_line("battle-ai: brain turrets %d (%d ownerless, %d at a car's height) floor %.0f zones %.0f x %.0f from %.0f %.0f",
                  g_turretCount, ownerless, by_car, g_floorY, 1.0f / g_zoneInv[0], 1.0f / g_zoneInv[1], g_zone0[0], g_zone0[1]);
}

/* ---- Spawning ---- */

static int unit_near(const float *p, float r, const Entity *self)
{
    for (s32 i = 0; i < WORLD_ENTITY_COUNT(g_world); i++) {
        Entity *e = g_world->entities[i];
        float q[3];
        if (e == self || !live(e)) continue;
        pos_of(e, q);
        if (dist3(p, q) < r) return 1;
    }
    return 0;
}

static s32 pick_pooled(Bot *b, int relax)
{
    const s32 *locs = g_locs[b->team & 3];
    int n = g_locN[b->team & 3], start = rnd_n(n);
    for (int i = 0; i < n; i++) {
        s32 id = locs[(start + i) % n];
        const Vec3 *lp = &World_GetLocator(id)->pos;
        float p[3] = {lp->x, lp->y, lp->z};
        if (b->layer == NAV_GROUND && BattleNav_Part(NAV_GROUND, p) != BattleNav_MainPart(NAV_GROUND)) continue;
        if (!relax && unit_near(p, SPAWN_CLEAR, b->e)) continue;
        return id;
    }
    return relax && n > 0 ? locs[start] : 0;
}

static s32 pick_locator(Bot *b, int relax)
{
    s32 c[6];
    int n = 0, start, i;
    const Entity *le = b->home != NULL ? b->home : b->e; /* the boss copy's variables are its own mission's */
    s32 g = var_at(le, 444 + 4 * b->team);
    if (g_botCount > CLASSIC_MAX && g_locN[b->team & 3] > 0) return pick_pooled(b, relax);
    if (g > 0) c[n++] = g;
    for (i = 0; i < 5; i++) {
        s32 v = var_at(le, 488 + 4 * i);
        if (v > 0) c[n++] = v;
    }
    if (n == 0) return 0;
    start = rnd_n(n);
    for (i = 0; i < n; i++) {
        s32 id = c[(start + i) % n];
        const Vec3 *lp = &World_GetLocator(id)->pos;
        float p[3] = {lp->x, lp->y, lp->z};
        if (!relax) {
            if (b->layer == NAV_GROUND && BattleNav_Part(NAV_GROUND, p) != BattleNav_MainPart(NAV_GROUND)) continue;
            if (unit_near(p, SPAWN_CLEAR, b->e)) continue;
        }
        return id;
    }
    return relax ? c[start] : 0;
}

static void reset_motion(Bot *b, u32 now)
{
    b->route_n = b->route_i = 0;
    b->has_goal = 0;
    b->next_plan = now;
    b->target = 0;
    b->next_scan = now + (u32)(b - g_bots) * g_scanStep; /* the bots' scans in turn, not all in one tick */
    b->sample_n = 0;
    b->next_sample = now;
    b->last_move = now;
    b->unstuck_ok = now + UNSTUCK_AFTER_MS;
    b->trip_repeat = 0;
    b->fail_run = 0;
    b->fire_start = 0;
    b->last_ok = b->jumped = 0;
    b->narrow_until = b->back_until = 0;
    b->drop_until = b->chase_until = 0;
    b->direct = b->chase_plan = 0;
    b->goal_kind = GOAL_NONE;
    b->next_brain = b->brain_min = brain_slot(b, now); /* its first weighing in its turn: a fallback node until then */
}

static int spawn(Bot *b, u32 now)
{
    Entity *e = b->e;
    UnitExt *u = e->ext.unit;
    const s32 *ext = (const s32 *)e->ext.base;
    s32 id = b->id, was = g_currentEntityId, loc = pick_locator(b, now - b->wait_from >= RELAX_MS);
    if (loc == 0) return 0;
    end_thread(e);
    g_currentEntityId = id;
    Entity_ResumeById(id);
    Unit_ResetById(id);
    Entity_SetValue124(id, (u32)b->team);
    Entity_SetPosToLocator(id, loc);
    Entity_ResetRot(id, ext[3], (s32)(rnd() & 0xffffu), ext[5]);
    Unit_SetThrottleById(id, 0.0f);
    Entity_SetValue158(id, 1); /* no pad rumbles for it */
    Entity_SetValue150(id, 1);
    Entity_SetBlocking(id, 1);
    Entity_SetActive(id, 1);
    g_currentEntityId = was;
    u->meter_shown = 0;
    u->track_throttle = 0.0f;
    e->state_flags |= ENTITY_STATE_HALTED_A; /* steered: Unit_ApplyTrackThrottle ramps its throttle */
    b->alive = 1, b->pending = 0, b->state = ST_ROAM;
    reset_motion(b, now);
    b->spawn_at = now;
    game_log_line("battle-ai: bot %d spawns unit %d kind %d team %d at locator %d", (int)(b - g_bots), (int)id,
                  b->kind, b->team, (int)loc);
    return 1;
}

static void die(Bot *b, u32 now)
{
    Entity *e = b->e;
    s32 s = g_deathScript > 0 ? g_deathScript : var_at(e, 84), was = g_currentEntityId, t;
    b->alive = 0, b->state = ST_DEAD, b->died_at = now, b->deaths++;
    game_log_line("battle-ai: bot %d dies, attacker %d", (int)(b - g_bots), (int)Entity_GetAttackerId(b->id));
    end_thread(e);
    if (b->home_id != 0) { /* the boss copy: no arena script runs on it (its variables are its own mission's) */
        Entity_HaltById(b->id);
        return;
    }
    if (s <= 0) {
        Entity_HaltById(b->id);
        return;
    }
    g_currentEntityId = b->id;
    t = Script_StartThread(b->id, s, SCRIPT_NO_THREAD, SCRIPT_START_CHILD);
    g_currentEntityId = was;
    if (ENTITY_SCRIPT_THREAD(e) < 0 && t >= 0 && t < g_slotPool->capacity) {
        ScriptThread *th = (ScriptThread *)(g_slotPool->items + t * SLOT_ITEM_SIZE);
        if (th->flags != 0 && th->entity_id == b->id) ENTITY_SCRIPT_THREAD(e) = t;
    }
}

/* ---- Setup, once per arena ---- */

static void setup(u32 now)
{
    int members[4] = {0, 0, 0, 0}, freeSlots[4], nfree = 0, count = BattleAi_Count(), room = bot_room(), i, p;
    static u8 taken[IDS_MAX];
    static Bot zero;
    for (i = 0; i < BOT_MAX; i++) g_bots[i] = zero;
    for (i = 0; i < IDS_MAX; i++) taken[i] = 0;
    g_botCount = 0;
    g_badCount = 0;
    g_planBot = -1;
    g_pickCount = 0;
    g_deathScript = 0;
    if (count > room) {
        game_log_line("battle-ai: %d bots asked for, room for %d beside %d humans", count, room, humans());
        count = room;
    }
    g_scanStep = SCAN_MS / (u32)(count > CLASSIC_MAX ? count : CLASSIC_MAX);
    g_locCount = 0;
    for (i = 0; i <= BOT_MAX; i++) g_crowdMs[i] = 0;
    g_rng = g_seed0 ^ ((u32)(g_matchLevelChoice + 1) * 0x9e3779b9u);
    if (g_rng == 0) g_rng = 1;
    for (p = 0; p < 4; p++) {
        if (g_playerSetups[p].state == 3) members[g_playerSetups[p].team & 3]++;
        else freeSlots[nfree++] = p;
    }
    if (nfree == 0 && g_copyN == 0) {
        game_log_line("battle-ai: no free player slot, no bots");
        return;
    }
    for (i = 0; i < count; i++) {
        Bot *b = &g_bots[g_botCount];
        /* the kinds in turn (Vehicle types: only the allowed ones); pass 1 any allowed kind, pass 2 (only with a filter
         * on: with All pass 1 is already any) any kind, so a bot is never left without a vehicle */
        int want = BattleVehicles_BotWant(i), slot = nfree > 0 ? freeSlots[i % nfree] : -1, n = 0, pass, team = 0;
        int passes = BattleVehicles_Types() != 0 ? 3 : 2, fallback = 0;
        s32 ids[64];
        if (nfree == 0) { /* every slot has a human: the bots' own vehicles */
            if (i < g_copyN && is_unit(entity_at(g_copyFirst + 1 + i))) ids[n++] = g_copyFirst + 1 + i;
            pass = 3;
        } else {
            pass = 0;
        }
        for (; pass < passes && n == 0; pass++) {
            for (s32 k = 0; k < WORLD_ENTITY_COUNT(g_world) && k < IDS_MAX && n < 64; k++) {
                Entity *e = g_world->entities[k];
                if (!is_unit(e) || taken[k] || e->ext.unit->player_index_init != slot) continue;
                if (pass == 0 && e->desc->kind != want) continue;
                if (pass == 1 && !BattleVehicles_KindAllowed(e->desc->kind)) continue;
                ids[n++] = k + 1;
            }
            fallback = pass == 2;
        }
        if (n == 0) continue;
        b->id = ids[rnd_n(n)];
        taken[b->id - 1] = 1;
        b->e = entity_at(b->id);
        b->slot = slot;
        for (p = 1; p < 4; p++) { /* each bot joins the smallest team, the lowest number of equals */
            if (members[p] < members[team]) team = p;
        }
        members[team]++;
        b->team = team;
        b->kind = b->e->desc->kind;
        b->layer = b->kind == 10 ? NAV_GROUND : NAV_AIR;
        b->turn_sign = (i & 1) ? -1 : 1;
        b->role = role_of(g_botCount);
        b->pending = 1;
        b->wait_from = now;
        g_botCount++;
        game_log_line("battle-ai: bot %d takes unit %d (slot %d, kind %d, team %d)", i, (int)b->id, slot, b->kind,
                      b->team);
        BattleVehicles_BotPicked(i, b->kind, fallback || !BattleVehicles_KindAllowed(b->kind));
    }
    if (g_botCount > CLASSIC_MAX) gather_locators();
    for (i = 0; i < 4; i++) g_peak[i] = g_fullTicks[i] = 0;
    for (i = 0; i < WORLD_ENTITY_COUNT(g_world) && i < IDS_MAX; i++) {
        Entity *e = g_world->entities[i];
        g_wasAlive[i] = (u8)(is_unit(e) && e->ext.unit->health > 0);
        g_lastHp[i] = is_unit(e) ? e->ext.unit->health : 0;
    }
    g_nextSummary = now + SUMMARY_MS;
    game_log_line("battle-ai: arena %d, %d bots, seed %08x", (int)g_matchLevelChoice + 1, g_botCount, (unsigned)g_rng);
    if (g_botCount > CLASSIC_MAX) {
        game_log_line("battle-ai: %d bots is above %d: below the 150 fps target (2026-11-08, 16 vehicles on the user's laptop: "
                      "p99 11.42 ms against 6.67; each bot about 0.56 ms at p99, mostly the game's own vehicle code)",
                      g_botCount, CLASSIC_MAX);
    }
    if (g_copyN > 0) game_log_line("battle-ai: %d humans, the bots drive %d copies", humans(), (int)g_copyN);
    if (g_botCount > 0) brain_setup();
}

/* ---- Kills ---- */

static void track_kills(void)
{
    for (s32 i = 0; i < WORLD_ENTITY_COUNT(g_world) && i < IDS_MAX; i++) {
        Entity *e = g_world->entities[i];
        int alive;
        if (!is_unit(e)) continue;
        alive = e->ext.unit->health > 0;
        if (e->ext.unit->health < g_lastHp[i]) { /* the damage each bot deals, by the game's own attacker record */
            Bot *db = bot_of(Entity_GetAttackerId(i + 1));
            if (db != NULL && db->id != i + 1) db->dealt += g_lastHp[i] - e->ext.unit->health;
        }
        g_lastHp[i] = e->ext.unit->health;
        if (g_wasAlive[i] && !alive) {
            s32 a = Entity_GetAttackerId(i + 1);
            Bot *ab = bot_of(a);
            Entity *ae = entity_at(a);
            if (ab != NULL) {
                if (a == i + 1 || (is_unit(ae) && ae->ext.unit->team == e->ext.unit->team)) ab->teamkills++;
                else ab->kills++;
            }
            game_log_line("battle-ai: unit %d (team %d) killed by %d", (int)(i + 1), (int)e->ext.unit->team, (int)a);
        }
        g_wasAlive[i] = (u8)alive;
    }
}

/* ---- Boss streak (the header's last part) ---- */

#define RUNGS 8
#define k_rungAt(r) MpBalance_StreakAt(r) /* kills for rung r: port/mp_balance.json */
static const char *const k_rungName[RUNGS] = {"Cyclone", "Roly Poly",  "Vroom-Vroom",      "Blackjack",
                                              "Buggy-Wug", "Peggy",    "Sir Aldarak XIII", "Huggy Bear"};

typedef struct Streak {
    int kills;          /* kills in a row since the player last died or took a boss */
    int rung;           /* the boss the player is now (-1: none), */
    s32 boss_id;        /* its unit (0: none), */
    s32 home_id;        /* a human's own unit, parked meanwhile (0: none), */
    u32 boss_since;     /* and when it was taken */
    int held;           /* a human's boss buttons were held last tick */
} Streak;

static Streak g_sk[STREAK_PLAYERS];
static u8 g_skHp[IDS_MAX];  /* each unit's health above 0, last tick */
static u32 g_arenaStarts;   /* Scripts_StartAll calls (BattleAi_ArenaStart): a new arena each */
static u32 g_skArena;       /* the arena the streaks were set up for */
static u32 g_botsArena;     /* the arena the bots were set up for: g_bots is this arena's */
static int g_skLive;        /* the streaks run in this arena */
static u32 g_tickNo;        /* game ticks with the streaks on: the card's input is weighed once a tick */
static u32 g_cardTick[4];
static int g_check = -1;    /* a human's take, checked again a second later: its slot, when, what it was */
static u32 g_checkAt;
static s32 g_checkTally[4][5], g_checkScore[4];
static int g_checkDeaths;
static int g_took;          /* a human took a boss this tick (log: the tick's time) */
static double g_takeMs;

static int lang(void) { return g_language >= 0 && g_language < 4 ? g_language : 0; }

static int worth_of(int rung) { return rung >= RUNGS - 1 ? 5 : 3; }

static const char *rung_name(int r) { return r >= 0 && r < RUNGS ? k_rungName[r] : "Boss"; }

/* The player a unit is: a bot's (4 + its index), a human's (the joined slot its units are), else -1. */
static int player_of(s32 id)
{
    Entity *e = entity_at(id);
    int p;
    if (!is_unit(e)) return -1;
    if (g_botsArena == g_arenaStarts) {
        Bot *b = bot_of(id);
        if (b != NULL) return 4 + (int)(b - g_bots);
    }
    p = e->ext.unit->player_index_init;
    return p >= 0 && p < 4 && g_playerSetups[p].state == 3 ? p : -1;
}

/* The player whose boss the unit is, or -1. */
static int boss_player(s32 id)
{
    for (int s = 0; s < STREAK_PLAYERS; s++) {
        if (g_sk[s].boss_id != 0 && g_sk[s].boss_id == id) return s;
    }
    return -1;
}

/* Rung r's boss is parked here and nobody has it, and Vehicle types allows its kind. */
static int rung_free(int r)
{
    s32 id = GuestScene_BossUnit(r);
    Entity *e = entity_at(id);
    return id > 0 && id <= IDS_MAX && is_unit(e) && (e->state_flags & ENTITY_STATE_HALTED) != 0 && boss_player(id) < 0 &&
           BattleVehicles_KindAllowed(e->desc->kind);
}

/* The boss the streak gives: the highest reached that is free, above the one the player is (-1: none). */
static int rung_for(const Streak *k)
{
    for (int r = RUNGS - 1; r > k->rung; r--) {
        if (k->kills >= k_rungAt(r) && rung_free(r)) return r;
    }
    return -1;
}

static f32 body_r(const RigidBody *b)
{
    if (b != NULL && b->model != NULL) {
        const BodyShape *s = (const BodyShape *)((const u8 *)b->model + b->model->shape_offset);
        if (s->radius > 1.0f) return s->radius;
    }
    return 150.0f;
}

/* dst takes src's place: its pose (raised by the difference of their sizes) and its speed. */
static void put_at(Entity *dst, const Entity *src)
{
    RigidBody *d = dst->body;
    const RigidBody *s = src->body;
    UnitExt *u = dst->ext.unit;
    f32 lift = body_r(d) - body_r(s);
    d->xform = s->xform;
    if (lift > 0.0f) d->xform.pos.y += lift;
    d->dyn.velocity = s->dyn.velocity;
    d->rest_pos = d->xform.pos;
    u->start_xf = d->xform;
    u->start_xf_b = d->xform;
    dst->event_flags |= ENTITY_EVENT_XFORM_SET;
    Entity_UpdateMesh(dst, 1u);
}

/* A unit into play, as the arena's respawn script (and spawn) puts one. */
static void unit_on(s32 id, u32 team, int rumble_off)
{
    s32 was = g_currentEntityId;
    g_currentEntityId = id;
    Entity_ResumeById(id);
    Unit_ResetById(id);
    Entity_SetValue124(id, team);
    Unit_SetThrottleById(id, 0.0f);
    Entity_SetValue158(id, rumble_off ? 1u : 0u);
    Entity_SetValue150(id, 1);
    Entity_SetBlocking(id, 1);
    Entity_SetActive(id, 1);
    g_currentEntityId = was;
}

/* A unit out of play without dying: inactive, out of the way, halted. */
static void unit_off(s32 id)
{
    s32 was = g_currentEntityId;
    g_currentEntityId = id;
    Entity_SetValue158(id, 1);
    Entity_SetValue150(id, 0);
    Entity_SetBlocking(id, 0);
    Entity_SetActive(id, 0);
    Entity_HaltById(id);
    g_currentEntityId = was;
}

/* Full health and fuel, 99 ammo in each weapon (slot 1 left as it is when locked, as the pickups leave it). */
static void fill(Entity *e)
{
    UnitExt *u = e->ext.unit;
    int locked = (e->state_flags & ENTITY_STATE_SLOT1_LOCKED) != 0;
    u->health = u->max_health;
    u->fuel = u->fuel_max;
    for (int w = 1; w < WEAPON_SLOT_COUNT; w++) {
        if (u->slots[w].enabled == NULL || (w == 1 && locked)) continue;
        u->slots[w].ammo = WEAPON_AMMO_MAX;
    }
}

static void view_remove(const Entity *e)
{
    for (int v = 0; v < 4; v++) {
        Viewport *vp = &g_viewports[v];
        for (s32 i = 0; i < vp->unit_count && i < 30; i++) {
            if (vp->units[i] != e) continue;
            for (s32 j = i; j + 1 < vp->unit_count && j + 1 < 30; j++) vp->units[j] = vp->units[j + 1];
            vp->unit_count--;
            i--;
        }
    }
}

/* A boss back to its park: halted, nobody's, in no view. */
static void boss_park(s32 id)
{
    Entity *e = entity_at(id);
    if (!is_unit(e)) return;
    unit_off(id);
    e->ext.unit->player_index_init = -1;
    e->ext.unit->meter_shown = 0;
    e->ext.b->value_148 = 0;
    e->state_flags &= ~ENTITY_STATE_HALTED_A;
    view_remove(e);
}

static void tallies(s32 t[4][5], s32 sc[4])
{
    for (int p = 0; p < 4; p++) {
        for (int c = 0; c < 4; c++) t[p][c] = g_playerTallies[p].counts[c];
        t[p][4] = g_playerTallies[p].team_count;
        sc[p] = g_gameValues[p];
    }
}

static void log_tallies(const char *what, s32 t[4][5], s32 sc[4])
{
    game_log_line("battle-ai: boss take %s tallies %d %d %d %d %d / %d %d %d %d %d / %d %d %d %d %d / %d %d %d %d %d "
                  "team scores %d %d %d %d", what, (int)t[0][0], (int)t[0][1], (int)t[0][2], (int)t[0][3], (int)t[0][4],
                  (int)t[1][0], (int)t[1][1], (int)t[1][2], (int)t[1][3], (int)t[1][4], (int)t[2][0], (int)t[2][1],
                  (int)t[2][2], (int)t[2][3], (int)t[2][4], (int)t[3][0], (int)t[3][1], (int)t[3][2], (int)t[3][3],
                  (int)t[3][4], (int)sc[0], (int)sc[1], (int)sc[2], (int)sc[3]);
}

static void log_cam(const char *what, const Entity *e);

/* A human's chase camera on a boss. The camera sits at the followed unit's camera mount (Entity_GetCamMount: back
 * mount cam_index of the unit definition at ext word 0x20c (UNIT_DEF; s11.h's CamMountSet is its first 0x7c bytes,
 * the back mounts its word 0x74), its distance and two angles; Viewport_UpdateCamera passes it to
 * Camera_UpdateKind10/11 and the default, which keep that distance). The bosses' own mounts are from 1.85 to 2.7
 * times their radius (Cyclone 900 for 332, Peggy 1000 for 540, Sir Aldarak XIII 441 for 207), but Huggy Bear's is
 * a toy plane's (150 at angles 2500/700 for a radius of 545: the camera inside its model). A boss whose chase mount
 * is nearer than CAM_NEAR radii has that one mount set to CAM_BACK radii at CAM_UP (an eighth turn up, looking down
 * CAM_LOOK), in its own definition: the guest scene's copy, which only the boss copy uses and
 * the next arena's load replaces. The definition stays where it is: its later words (the HUD's meters at 0x80 and
 * 0x84, the engine at 0x8c) are read through the same pointer. Only a human's take runs it, so a game without Boss
 * streak never reaches it.
 * At an eighth turn up, CAM_BACK radii puts the camera under one radius behind and one above the boss's centre, so
 * it is outside the model yet never further out than the boss's own collision sphere: it cannot pass a wall or a
 * ceiling the boss itself cannot. At 2.0 radii and 4300/2600 (to 2026-11-14) Huggy Bear's camera stood 1000 behind
 * it, through the house's walls whenever it flew near one (the picture black or the sky outside), and so low that
 * its box hid the middle of the screen (the user: "not rendering properly"). */
#define CAM_NEAR 1.8f
#define CAM_BACK 1.4f
#define CAM_UP 8192
#define CAM_LOOK 3500

static void boss_cam(int r, Entity *be)
{
    CamMountSet *m = be->ext.b->cam_mounts;
    f32 rad = body_r(be->body);
    s32 ci = be->ext.unit->cam_index;
    CamMount *c;
    if (m == NULL || (m->flags & CAM_MOUNT_BACK) == 0u || m->back == NULL || ci < 1) return;
    c = &m->back[ci];
    if (!(c->distance > 1.0f) || !(c->distance < CAM_NEAR * rad) || c->angle_a == CAM_UP) return; /* outside it, or set */
    c->distance = CAM_BACK * rad;
    c->angle_a = CAM_UP;
    c->angle_b = CAM_LOOK;
    game_log_line("battle-ai: boss %s chase camera mount %d set back to %.0f (radius %.0f) at %d %d", k_rungName[r], (int)ci,
                  c->distance, rad, (int)c->angle_a, (int)c->angle_b);
}
/* Bosses whose own flight tuning suits their mission's script, not a pad: at a human's take, rung `rung` flies with
 * rung `like`'s copy's K11 values (yaw, thrust at mid and full throttle, boost). Huggy Bear's start values in aire08Boss
 * (yaw 3.0, mid 0.0, full 0.8, no boost) are for the final duel's script, which only hovers it about the hangar: a
 * human on it crawls and stalls (no thrust at all at the idle throttle). Blackjack is the other kind-11 boss a
 * player drives. Bots keep the copy's own values. */
static const struct { int rung, like; } k_bossDrive[] = {{7, 3}};

static void boss_drive(int r, Entity *be)
{
    for (u32 k = 0; k < sizeof k_bossDrive / sizeof k_bossDrive[0]; k++) {
        Entity *src;
        UnitExt *u, *s;
        RigidBody *b = be->body;
        f32 was[4], ms, imp, hover;
        if (k_bossDrive[k].rung != r) continue;
        src = entity_at(GuestScene_BossUnit(k_bossDrive[k].like));
        if (src == NULL || src->desc == NULL || src->desc->kind != 11 || be->desc == NULL || be->desc->kind != 11 || b == NULL)
            return;
        u = be->ext.unit, s = src->ext.unit;
        was[0] = UNIT_K11_YAW(u), was[1] = UNIT_K11_THRUST_LOW(u), was[2] = u->k11_speed, was[3] = UNIT_K11_BOOST(u);
        if (was[1] == UNIT_K11_THRUST_LOW(s) && was[2] == s->k11_speed) return; /* taken before */
        /* Body_InitK11Dynamics (8c03c864)'s scales again with the new values; the body's size and mass stay. */
        if (was[0] != 0.0f) BODY_K11_YAW_SCALE(b) *= UNIT_K11_YAW(s) / was[0];
        UNIT_K11_YAW(u) = UNIT_K11_YAW(s), UNIT_K11_THRUST_LOW(u) = UNIT_K11_THRUST_LOW(s);
        u->k11_speed = s->k11_speed, UNIT_K11_BOOST(u) = UNIT_K11_BOOST(s);
        ms = BODY_K11_MASS_SCALE(b);
        imp = b->dyn.mass * RIGID_IMPULSE_MASS_SCALE;
        BODY_K11_THRUST_LOW(b) = UNIT_K11_THRUST_LOW(u) * ms;
        BODY_K11_THRUST_HIGH(b) = u->k11_speed * ms;
        BODY_K11_THRUST_BOOST(b) = UNIT_K11_BOOST(u) * ms;
        hover = (BODY_K11_THRUST_LOW(b) + BODY_K11_THRUST_HIGH(b)) * 0.5f;
        BODY_K11_HOVER_THRUST(b) = hover;
        if (hover != 0.0f) BODY_K11_LIFT_GAIN(b) = -(imp * imp * ms * 9.809999f) / hover;
        game_log_line("battle-ai: boss-ctl %s flies as %s: yaw %.2f -> %.2f, mid thrust %.2f -> %.2f, full %.2f -> %.2f, "
                      "boost %.2f -> %.2f", k_rungName[r], k_rungName[k_bossDrive[k].like], was[0], UNIT_K11_YAW(u), was[1],
                      UNIT_K11_THRUST_LOW(u), was[2], u->k11_speed, was[3], UNIT_K11_BOOST(u));
        return;
    }
}

/* Human p takes rung r's boss in place of the vehicle it drives (its own unit, or a lower boss). */
static void human_take(int p, int r, Entity *from, u32 now)
{
    Streak *k = &g_sk[p];
    s32 fid = (s32)from->value_84, b = GuestScene_BossUnit(r);
    Entity *be = entity_at(b), *home;
    UnitExt *u = be->ext.unit;
    double t0 = BattleNav_Ms();
    if (k->rung < 0) {
        k->home_id = fid;
        end_thread(from); /* its arena script: it is parked, not dead */
    }
    home = entity_at(k->home_id);
    unit_off(fid);
    u->player_index_init = p;
    u->meter_shown = home->ext.unit->meter_shown;
    u->player_num = home->ext.unit->player_num;
    be->ext.b->value_148 = home->ext.b->value_148;
    unit_on(b, (u32)home->ext.unit->team, 0);
    put_at(be, from);
    fill(be);
    boss_cam(r, be); /* a camera outside its model */
    boss_drive(r, be); /* a pad's flight tuning */
    if (g_hpTrace) {
        const UnitDef *d = UNIT_DEF(be->ext.base);
        game_log_line("hp-trace: hud at the take: unit %d def flags %08x meters_alt %s (fuel tex %d health tex %d) health %d/%d fuel %d/%d", (int)b,
                      d != NULL ? (unsigned)d->flags : 0u, d != NULL && d->meters_alt != NULL ? "yes" : "no",
                      d != NULL && d->meters_alt != NULL ? (int)d->meters_alt->fuel_tex : 0, d != NULL && d->meters_alt != NULL ? (int)d->meters_alt->health_tex : 0,
                      (int)u->health, (int)u->max_health, (int)u->fuel, (int)u->fuel_max);
    }
    if (g_viewports[p].unit_count < 30) g_viewports[p].units[g_viewports[p].unit_count++] = be;
    Entity_DropViewsById(b);
    if (fid != k->home_id) boss_park(fid);
    k->rung = r, k->boss_id = b, k->boss_since = now, k->kills = 0;
    g_skHp[b - 1] = 1;
    g_takeMs = BattleNav_Ms() - t0;
    g_took = 1;
    game_log_line("battle-ai: boss take slot %d rung %d %s unit %d from unit %d health %d/%d fuel %d/%d ammo %d %d %d "
                  "take %.2f ms", p, r, k_rungName[r], (int)b, (int)fid, (int)u->health, (int)u->max_health, (int)u->fuel,
                  (int)u->fuel_max, (int)u->slots[1].ammo, (int)u->slots[2].ammo, (int)u->slots[3].ammo, g_takeMs);
    tallies(g_checkTally, g_checkScore);
    log_tallies("at", g_checkTally, g_checkScore);
    g_check = p, g_checkAt = now + 1000u, g_checkDeaths = 0;
    if (g_hpTrace) {
        log_cam("boss", be);
        log_cam("own", home);
        game_log_line("hp-trace: cam view %d mount_override %d", p, (int)g_viewports[p].mount_override);
    }
}

/* Starts the arena's death script on a unit, as die() does for a bot. */
static void start_death(Entity *e, s32 id, s32 s)
{
    s32 was = g_currentEntityId, t;
    g_currentEntityId = id;
    t = Script_StartThread(id, s, SCRIPT_NO_THREAD, SCRIPT_START_CHILD);
    g_currentEntityId = was;
    if (ENTITY_SCRIPT_THREAD(e) < 0 && t >= 0 && t < g_slotPool->capacity) {
        ScriptThread *th = (ScriptThread *)(g_slotPool->items + t * SLOT_ITEM_SIZE);
        if (th->flags != 0 && th->entity_id == id) ENTITY_SCRIPT_THREAD(e) = t;
    }
}

/* Human p's boss b died: its own unit takes the boss's place and dies there by the arena's own death script. */
static void human_back(int p, s32 b)
{
    Streak *k = &g_sk[p];
    Entity *be = entity_at(b), *home = entity_at(k->home_id);
    s32 id = k->home_id, s;
    k->home_id = 0;
    if (!is_unit(home)) {
        boss_park(b);
        return;
    }
    unit_on(id, (u32)home->ext.unit->team, 0);
    put_at(home, be);
    home->ext.unit->attacker = be->ext.unit->attacker;
    home->ext.unit->health = 0;
    g_skHp[id - 1] = 0, g_wasAlive[id - 1] = 0, g_lastHp[id - 1] = 0;
    Entity_DropViewsById(id);
    boss_park(b);
    s = g_deathScript > 0 ? g_deathScript : var_at(home, 84);
    if (s > 0) start_death(home, id, s);
    game_log_line("battle-ai: boss slot %d back in unit %d (death script %d)", p, (int)id, (int)s);
}

/* Unit id's health reached 0: the killer's streak, a boss's worth and way back, the victim's streak ended. */
static void unit_died(s32 id, Entity *e)
{
    s32 a = Entity_GetAttackerId(id);
    Entity *ae = entity_at(a);
    int v = player_of(id), b = boss_player(id), k = a != id ? player_of(a) : -1;
    int enemy = k >= 0 && is_unit(ae) && ae->ext.unit->team != e->ext.unit->team;
    g_checkDeaths++;
    if (enemy) {
        g_sk[k].kills++;
        game_log_line("battle-ai: streak slot %d kills %d", k, g_sk[k].kills);
    }
    if (b >= 0) {
        s32 team = enemy ? ae->ext.unit->team : -1;
        int w = worth_of(g_sk[b].rung), r = g_sk[b].rung;
        if (team >= 0 && team < 4) Game_SetValue(g_gameValues[team] + w - (b < 4 ? 1 : 0), (u32)team); /* a human's: the death script adds 1 */
        else w = 0;
        game_log_line("battle-ai: boss slot %d (%s) killed by slot %d worth %d (attacker unit %d team %d, the boss's team %d)", b,
                      rung_name(r), enemy ? k : -1, w, (int)a, is_unit(ae) ? (int)ae->ext.unit->team : -1, (int)e->ext.unit->team);
        g_sk[b].rung = -1, g_sk[b].boss_id = 0;
        if (b < 4) human_back(b, id);
    }
    if (v >= 0) {
        if (g_sk[v].kills > 0) game_log_line("battle-ai: streak slot %d kills 0", v);
        g_sk[v].kills = 0;
    }
}

/* Bot b takes rung r's boss in place of the vehicle it drives. */
static void bot_take(Bot *b, int r, u32 now)
{
    int i = (int)(b - g_bots);
    Streak *k = &g_sk[4 + i];
    s32 fid = b->id, id = GuestScene_BossUnit(r);
    Entity *be = entity_at(id), *from = b->e;
    UnitExt *u = be->ext.unit;
    if (b->home_id == 0) {
        b->home_id = b->id, b->home = b->e, b->home_kind = b->kind;
        end_thread(from);
    }
    unit_off(fid);
    unit_on(id, (u32)b->team, 1);
    put_at(be, from);
    fill(be);
    u->meter_shown = 0;
    u->track_throttle = 0.0f;
    be->state_flags |= ENTITY_STATE_HALTED_A; /* steered: Unit_ApplyTrackThrottle ramps its throttle */
    if (fid != b->home_id) boss_park(fid);
    b->id = id, b->e = be, b->kind = be->desc->kind;
    b->layer = b->kind == 10 ? NAV_GROUND : NAV_AIR;
    reset_motion(b, now);
    k->rung = r, k->boss_id = id, k->boss_since = now, k->kills = 0;
    g_skHp[id - 1] = 1, g_wasAlive[id - 1] = 1, g_lastHp[id - 1] = u->health;
    game_log_line("battle-ai: bot %d takes %s (rung %d), unit %d kind %d from unit %d, health %d", i, k_rungName[r], r,
                  (int)id, b->kind, (int)fid, (int)u->health);
}

/* A live bot with a streak that reaches a boss takes it. */
static void bot_boss(Bot *b, u32 now)
{
    int r;
    if (!g_skLive || g_skArena != g_arenaStarts || g_botsArena != g_arenaStarts) return;
    r = rung_for(&g_sk[4 + (int)(b - g_bots)]);
    if (r >= 0) bot_take(b, r, now);
}

/* A dead bot about to respawn: back to its own unit after its boss died under it (the boss parked). */
static void boss_swap(Bot *b)
{
    s32 boss = b->id;
    if (b->home_id == 0) return;
    b->id = b->home_id, b->e = b->home, b->kind = b->home_kind;
    b->layer = b->kind == 10 ? NAV_GROUND : NAV_AIR;
    b->home_id = 0, b->home = NULL;
    boss_park(boss);
    game_log_line("battle-ai: bot %d back in unit %d", (int)(b - g_bots), (int)b->id);
}

/* A human pressed the boss buttons: the vehicle it drives (its own, or its boss) becomes the boss its streak gives. */
static void human_try(int p, u32 now)
{
    Streak *k = &g_sk[p];
    Entity *f = g_viewports[p].followed;
    s32 fid;
    int r;
    if (!live(f)) return;
    fid = (s32)f->value_84;
    if (k->rung >= 0 ? fid != k->boss_id : player_of(fid) != p) return;
    r = rung_for(k);
    if (r < 0) {
        game_log_line("battle-ai: boss buttons slot %d, kills %d: no boss to take", p, k->kills);
        return;
    }
    human_take(p, r, f, now);
}

/* Every game tick with the streaks on, after the bots: the units' deaths, the humans' boss buttons. The arena's first
 * tick only takes the units' state. */
static void streak_tick(void)
{
    int first = g_skArena != g_arenaStarts || !g_skLive;
    u32 now = g_gameTime, combo = PadButtons_BossCombo();
    static Streak zero;
    g_tickNo++;
    if (first) {
        for (int s = 0; s < STREAK_PLAYERS; s++) g_sk[s] = zero, g_sk[s].rung = -1;
        for (int p = 0; p < 4; p++) g_cardTick[p] = 0;
        g_skArena = g_arenaStarts;
        g_skLive = 1;
        g_check = -1;
        if (g_grantS >= 0 && g_grantS < STREAK_PLAYERS) g_sk[g_grantS].kills = g_grantK;
        game_log_line("battle-ai: boss streak on, arena %d%s, ladder %d %d %d %d %d %d %d %d kills, %d pips", (int)g_matchLevelChoice + 1,
                      g_grantS >= 0 ? " (test grant)" : "", k_rungAt(0), k_rungAt(1), k_rungAt(2), k_rungAt(3), k_rungAt(4),
                      k_rungAt(5), k_rungAt(6), k_rungAt(7), STREAK_PIPS);
        for (int r = 0; r < RUNGS && g_hpTrace; r++) {
            if (is_unit(entity_at(GuestScene_BossUnit(r)))) log_cam(k_rungName[r], entity_at(GuestScene_BossUnit(r)));
        }
    }
    /* The test end comes before the death check: set a tick later, its attacker was
     * gone (attacker unit 0, 5f39b29's b1), so the check sees it in this tick, as it sees a real kill. */
    for (int p = 0; p < 4 && !first && g_testEnd > 0; p++) {
        Streak *k = &g_sk[p];
        Entity *be = k->rung >= 0 && now - k->boss_since >= (u32)g_testEnd ? entity_at(k->boss_id) : NULL;
        if (g_playerSetups[p].state == 3 && is_unit(be) && be->ext.unit->health > 0) {
            Entity *by = be; /* as if the first bot of another team shot it (else by itself) */
            for (int i = 0; i < g_botCount && g_botsArena == g_arenaStarts; i++) {
                if (g_bots[i].team != be->ext.unit->team && is_unit(g_bots[i].e)) {
                    by = g_bots[i].e;
                    break;
                }
            }
            be->ext.unit->attacker = by;
            be->ext.unit->health = 0;
            game_log_line("battle-ai: boss slot %d test end after %d ms, as if unit %d (team %d) shot it; bots %d, of this arena %d", p,
                          (int)(now - k->boss_since), (int)by->value_84, (int)by->ext.unit->team, g_botCount, g_botsArena == g_arenaStarts);
        }
    }
    for (s32 i = 0; i < WORLD_ENTITY_COUNT(g_world) && i < IDS_MAX; i++) {
        Entity *e = g_world->entities[i];
        int alive;
        if (!is_unit(e)) {
            g_skHp[i] = 0;
            continue;
        }
        alive = e->ext.unit->health > 0;
        if (!first && g_skHp[i] && !alive) unit_died(i + 1, e);
        g_skHp[i] = (u8)alive;
    }
    if (first) return;
    for (int p = 0; p < 4; p++) {
        Streak *k = &g_sk[p];
        int held, port = g_viewports[p].port;
        if (g_playerSetups[p].state != 3) continue;
        held = (port_pad_ex_held(port >= 0 && port < 4 ? port : p) & combo) == combo; /* the view's pad, as right_stick.c */
        if (held && !k->held) human_try(p, now);
        k->held = held;
    }
    if (g_check >= 0 && (s32)(now - g_checkAt) >= 0) {
        s32 t[4][5], sc[4];
        const Streak *k = &g_sk[g_check];
        Entity *home = entity_at(k->home_id);
        int same = 1;
        tallies(t, sc);
        for (int p = 0; p < 4; p++) {
            for (int c = 0; c < 5; c++) same &= t[p][c] == g_checkTally[p][c];
            same &= sc[p] == g_checkScore[p];
        }
        log_tallies("+1 s", t, sc);
        game_log_line("battle-ai: boss take +1 s slot %d: tallies and scores %s, %d units died meanwhile, own unit %d health %d %s, "
                      "boss %d health %d", g_check, same ? "the same" : "CHANGED", g_checkDeaths, (int)k->home_id,
                      home != NULL && home->ext.base != NULL ? (int)home->ext.unit->health : -1,
                      home != NULL && (home->state_flags & ENTITY_STATE_HALTED) ? "parked" : "not parked", (int)k->boss_id,
                      k->boss_id != 0 && is_unit(entity_at(k->boss_id)) ? (int)entity_at(k->boss_id)->ext.unit->health : -1);
        g_check = -1;
    }
}

/* ---- Test: --battle-boss-hp-trace (log only) ----
 * Every game tick after the physics step: slot 0's followed unit's health, when it changes, with the attacker and
 * tracer owner the game recorded; every 500 ms a line anyway; each new attacker described once. The wraps of
 * Entity_Explode, Entity_Damage and Locator_Explode name the script hits on it. */
static s32 g_hpUnit, g_hpLast, g_hpSeen[8];
static u32 g_hpNext, g_hpEv;

static void hp_describe(s32 id, const Entity *me)
{
    Entity *a = entity_at(id);
    float p[3] = {0, 0, 0}, q[3] = {0, 0, 0};
    if (a == NULL) return;
    for (int i = 0; i < 8; i++) {
        if (g_hpSeen[i] == id) return;
        if (g_hpSeen[i] == 0) {
            g_hpSeen[i] = id;
            break;
        }
    }
    if (a->body != NULL) pos_of(a, p);
    if (me != NULL && me->body != NULL) pos_of(me, q);
    game_log_line("hp-trace: entity %d kind %d layers %d state %08x desc script var %d value_84 %d body %s r %.0f at %.0f %.0f %.0f, "
                  "%.0f from the unit; vars %s; ext team %d health %d max %d; a turret %d (weapon var[412] %d)",
                  (int)id, (int)a->desc->kind, (int)a->desc->layer_count, (unsigned)a->state_flags, (int)a->desc->script_var,
                  (int)a->value_84, a->body != NULL ? "yes" : "no", a->body != NULL ? body_r(a->body) : 0.0f, p[0], p[1], p[2],
                  a->body != NULL && me != NULL ? dist3(p, q) : -1.0f, a->vars != NULL ? "yes" : "no",
                  a->desc->kind >= 7 && a->ext.base != NULL ? (int)a->ext.unit->team : -9,
                  a->desc->kind >= 7 && a->ext.base != NULL ? (int)a->ext.unit->health : -9,
                  a->desc->kind >= 7 && a->ext.base != NULL ? (int)a->ext.unit->max_health : -9, is_turret(a),
                  is_turret(a) ? (int)var_at(a, 412) : 0);
}

static void hp_trace(void)
{
    Entity *e = g_viewports[0].followed;
    s32 id, at, sb;
    UnitExt *u;
    float p[3];
    if (!g_hpTrace || g_world != &g_levelWorld || g_sceneIsGroup9 == 0 || !is_unit(e)) return;
    id = (s32)e->value_84;
    u = e->ext.unit;
    at = u->attacker != NULL ? (s32)u->attacker->value_84 : 0;
    sb = e->ext.base->shot_by != NULL ? (s32)e->ext.base->shot_by->value_84 : 0;
    pos_of(e, p);
    if (id != g_hpUnit || u->health != g_hpLast || (s32)(g_gameTime - g_hpNext) >= 0) {
        game_log_line("hp-trace: t %u unit %d kind %d health %d/%d d %d attacker %d shot_by %d hit_t %u state %08x team %d "
                      "pos %.0f %.0f %.0f speed %.1f boss %d", (unsigned)g_gameTime, (int)id, (int)e->desc->kind, (int)u->health,
                      (int)u->max_health, id == g_hpUnit ? (int)(u->health - g_hpLast) : 0, (int)at, (int)sb,
                      (unsigned)e->hit_time, (unsigned)e->state_flags, (int)u->team, p[0], p[1], p[2],
                      sq(e->body->dyn.velocity.x * e->body->dyn.velocity.x + e->body->dyn.velocity.y * e->body->dyn.velocity.y +
                            e->body->dyn.velocity.z * e->body->dyn.velocity.z), boss_player(id) >= 0);
        g_hpNext = g_gameTime + 500u;
    }
    if (at > 0) hp_describe(at, e);
    if (sb > 0) hp_describe(sb, e);
    g_hpUnit = id, g_hpLast = u->health;
}

/* game.json wraps 8c020be0, 8c01fb80, 8c020c48: the game's own call, logged when the trace is on. */
void BattleAi_EntityExplode(s32 entity_id, s32 point, s32 damage, f32 radius, f32 force)
{
    if (g_hpTrace && g_hpEv < 400u) {
        g_hpEv++;
        game_log_line("hp-trace: t %u explode entity %d (current %d) point %d damage %d radius %.0f force %.3g", (unsigned)g_gameTime,
                      (int)(entity_id == -1 ? g_currentEntityId : entity_id), (int)g_currentEntityId, (int)point, (int)damage, radius, force);
    }
    Entity_Explode(entity_id, point, damage, radius, force);
}

void BattleAi_EntityDamage(s32 entity_id, s32 amount)
{
    if (g_hpTrace && g_hpEv < 400u) {
        g_hpEv++;
        game_log_line("hp-trace: t %u damage entity %d amount %d by the script of entity %d", (unsigned)g_gameTime,
                      (int)(entity_id == -1 ? g_currentEntityId : entity_id), (int)amount, (int)g_currentEntityId);
    }
    Entity_Damage(entity_id, amount);
}

/* game.json wrap 8c016ff0: a projectile's impact, logged when it lands within its blast of slot 0's unit. */
Projectile *BattleAi_ProjectileHit(Projectile *p, Entity *hit, const Vec3 *pos)
{
    Entity *me = g_viewports[0].followed;
    if (g_hpTrace && g_hpEv < 400u && is_unit(me) && p != NULL && pos != NULL) {
        const WeaponDamage *d = WeaponDef_GetDamage(p->def, p->level);
        float q[3], at[3] = {pos->x, pos->y, pos->z};
        pos_of(me, q);
        if (d != NULL && (hit == me || dist3(at, q) < d->radius + body_r(me->body))) {
            g_hpEv++;
            game_log_line("hp-trace: t %u projectile of entity %d (kind %d) hits entity %d, %.0f from unit %d: damage %d radius %.0f",
                          (unsigned)g_gameTime, p->owner != NULL ? (int)p->owner->value_84 : 0,
                          p->owner != NULL ? (int)p->owner->desc->kind : -1, hit != NULL ? (int)hit->value_84 : 0, dist3(at, q),
                          (int)me->value_84, (int)d->damage, d->radius);
        }
    }
    return Projectile_Hit(p, hit, pos);
}

void BattleAi_LocatorExplode(s32 locator_id, s32 damage, f32 radius, f32 force)
{
    if (g_hpTrace && g_hpEv < 400u) {
        g_hpEv++;
        game_log_line("hp-trace: t %u locator explode %d damage %d radius %.0f (current entity %d)", (unsigned)g_gameTime,
                      (int)locator_id, (int)damage, radius, (int)g_currentEntityId);
    }
    Locator_Explode(locator_id, damage, radius, force);
}

/* Test (log only): the camera mounts of a unit (Entity_GetCamMount's data). */
static void log_cam(const char *what, const Entity *e)
{
    const CamMountSet *m = e->ext.b->cam_mounts;
    const CamMount *b = m != NULL && (m->flags & CAM_MOUNT_BACK) ? m->back : NULL;
    game_log_line("hp-trace: cam %s unit %d kind %d r %.0f mode %d index %d mounts %s flags %08x back0 %.0f %d %d back1 %.0f %d %d",
                  what, (int)e->value_84, (int)e->desc->kind, body_r(e->body), (int)e->ext.unit->cam_mode, (int)e->ext.unit->cam_index,
                  m != NULL ? "yes" : "no", m != NULL ? (unsigned)m->flags : 0u, b ? b[0].distance : 0.0f, b ? (int)b[0].angle_a : 0,
                  b ? (int)b[0].angle_b : 0, b ? b[1].distance : 0.0f, b ? (int)b[1].angle_a : 0, b ? (int)b[1].angle_b : 0);
}

/* Called after the game's Scripts_StartAll (battle_nav.c's wrapper): a new arena, for the streaks. Counts only. */
void BattleAi_ArenaStart(void)
{
    g_arenaStarts++;
    g_skLive = 0;
    BattleVehicles_ArenaStart();
    MpBalance_ArenaStart();
}

/* ---- Goals and routes ---- */

/* The map part a point is in: the bot's own position's, or the main part's when it is in none. */
static int part_at(Bot *b, const float *pos)
{
    int part = BattleNav_Part(b->layer, pos);
    return part >= 0 ? part : BattleNav_MainPart(b->layer);
}

/* Another bot's goal is near p (above CLASSIC_MAX bots, so 15 don't all roam to one corner). */
static int goal_taken(const Bot *b, const float *p)
{
    if (g_botCount <= CLASSIC_MAX) return 0;
    for (int k = 0; k < g_botCount; k++) {
        const Bot *o = &g_bots[k];
        if (o != b && o->alive && o->has_goal && dist3(o->goal, p) < GOAL_APART) return 1;
    }
    return 0;
}

/* A random node of the part given (with one_way: or of a part it reaches one way, through a teleport or a drop), at
 * least min_d from pos. */
static int random_node(Bot *b, const float *pos, int part, float min_d, float *out, int one_way)
{
    int n = BattleNav_NodeCount(b->layer), tries;
    float p[3];
    if (n <= 0) return 0;
    for (tries = 0; tries < 24; tries++) {
        int k = rnd_n(n), pk = BattleNav_Node(b->layer, k, p);
        if ((part < 0 ? pk >= 0 : one_way ? BattleNav_Reaches(b->layer, part, pk) : pk == part) && dist3(p, pos) >= min_d &&
            !(b->layer == NAV_GROUND && near_bad(p, 700.0f)) &&
            !(tries < 16 && goal_taken(b, p))) {
            out[0] = p[0], out[1] = p[1], out[2] = p[2];
            return 1;
        }
    }
    return 0;
}

static int far_node(Bot *b, const float *pos, const float *threat, float *out)
{
    float best = -1.0f, p[3];
    int found = 0, part = part_at(b, pos);
    for (int k = 0; k < 8; k++) {
        if (!random_node(b, pos, part, 600.0f, p, 0)) continue; /* its own part: a loft is a long way round */
        if (dist3(p, threat) > best) best = dist3(p, threat), out[0] = p[0], out[1] = p[1], out[2] = p[2], found = 1;
    }
    return found;
}

static int pickup_part(Entity *p, const float *q)
{
    for (int i = 0; i < g_pickCount; i++) {
        if (g_pickEnt[i] == p) return g_pickPart[i];
    }
    if (g_pickCount == PICK_MAX) return BattleNav_Part(NAV_GROUND, q);
    g_pickEnt[g_pickCount] = p;
    return g_pickPart[g_pickCount++] = BattleNav_Part(NAV_GROUND, q);
}

static void set_goal(Bot *b, const float *g, u32 now)
{
    b->goal[0] = g[0], b->goal[1] = g[1], b->goal[2] = g[2];
    b->has_goal = 1;
    b->route_n = b->route_i = 0;
    b->next_plan = now;
}

static void give_up_pickup(Bot *b, u32 now)
{
    b->skip_pickup = b->pickup, b->skip_until = now + PICKUP_MS;
    b->state = ST_ROAM, b->has_goal = 0, b->route_n = 0;
    b->goal_kind = GOAL_NONE;
}

/* ---- The brain: goals ---- */

/* The goal failed (no route, a route through a spot where bots get stuck, or the bot kept getting stuck on its way):
 * a turret or enemy waits SKIP_MS, a pickup PICKUP_MS. */
static void goal_failed(Bot *b, u32 now)
{
    if (b->goal_kind == GOAL_TURRET || b->goal_kind == GOAL_ENEMY) b->skip_id = b->goal_id, b->skip_id_until = now + SKIP_MS;
    if (b->state == ST_PICKUP || b->goal_kind == GOAL_PICKUP) give_up_pickup(b, now);
    b->goal_kind = GOAL_NONE;
}

static int pickup_up(const Entity *p)
{
    return p != NULL && (p->state_flags & ENTITY_STATE_HALTED) == 0 && p->body != NULL && ENTITY_PICKUP_EXT(p)->respawn_time == 0;
}

/* How much the bot needs a pickup of this type, 0..1 (Pickup_Apply's effects, s06.h); urgent: health or fuel low,
 * fetched from anywhere and whatever the bot's role. */
static float pickup_need(const Bot *b, int type, int hp, int *urgent)
{
    const UnitExt *u = b->e->ext.unit;
    int locked = (b->e->state_flags & ENTITY_STATE_SLOT1_LOCKED) != 0; /* slot 1 takes no ammo or levels */
    *urgent = 0;
    switch (type) {
    case PICKUP_HEALTH:
        if (hp < 60) {
            *urgent = 1;
            return hp < 35 ? 1.0f : 0.8f;
        }
        return hp < 85 ? 0.2f : 0.0f;
    case PICKUP_FUEL: {
        int f = u->fuel_max > 0 ? u->fuel * 100 / u->fuel_max : 100;
        if (f < 25) {
            *urgent = 1;
            return 0.9f;
        }
        return f < 50 ? 0.3f : 0.0f;
    }
    case PICKUP_AMMO1:
    case PICKUP_AMMO2:
    case PICKUP_AMMO3: { /* Unit_AddAmmo1..3: slots 1..3 */
        const WeaponSlot *s = &u->slots[type - PICKUP_AMMO1 + 1];
        if (s->enabled == NULL || (type == PICKUP_AMMO1 && locked)) return 0.0f;
        return s->ammo <= 0 ? 0.6f : s->ammo < 3 ? 0.25f : 0.0f;
    }
    case PICKUP_MAIN_LEVEL:
        return u->slots[0].enabled != NULL && u->slots[0].level < WEAPON_LEVEL_MAX ? 0.45f : 0.0f;
    case PICKUP_LEVELS:
        for (int k = 1; k < WEAPON_SLOT_COUNT; k++) {
            if (k == 1 && locked) continue;
            if (u->slots[k].enabled != NULL && u->slots[k].level < WEAPON_LEVEL_MAX) return 0.4f;
        }
        return 0.0f;
    }
    return 0.0f;
}

static float dist_w(float d) { return DIST_HALF / (DIST_HALF + d); }

/* Aircraft favour high places (the high pickups and turrets only they reach easily), cars the floor and ramps. */
static float height_w(const Bot *b, float y)
{
    int high = y - g_floorY > HIGH_UP;
    return b->layer == NAV_AIR ? (high ? 1.4f : 0.8f) : (high ? 0.7f : 1.2f);
}

/* Added to an enemy's hunting score: a boss player's bounty (step 4 of the design), BOUNTY_W per kill it is worth.
 * 0 with boss streak off. */
static float boss_bonus(const Entity *target)
{
    if (!g_skLive) return 0.0f;
    for (int s = 0; s < STREAK_PLAYERS; s++) {
        if (g_sk[s].boss_id != 0 && entity_at(g_sk[s].boss_id) == target) return BOUNTY_W * (float)worth_of(g_sk[s].rung);
    }
    return 0.0f;
}

static int skipped(const Bot *b, s32 id, u32 now)
{
    return (id == b->ignore && now < b->ignore_until) || (id == b->skip_id && now < b->skip_id_until);
}

typedef struct BrainPick {
    int kind, urgent;
    s32 id;
    Entity *ent;
    float pos[3], score;
} BrainPick;

static void offer(BrainPick *best, int kind, s32 id, Entity *ent, const float *p, float score, int urgent)
{
    if (score <= best->score) return;
    best->kind = kind, best->id = id, best->ent = ent, best->score = score, best->urgent = urgent;
    best->pos[0] = p[0], best->pos[1] = p[1], best->pos[2] = p[2];
}

/* A goal node in zone z that part reaches, away from the bot and from spots where bots get stuck. */
static int zone_node(Bot *b, int z, int part, const float *pos, float *out)
{
    int n = g_zoneN[b->layer][z];
    float p[3];
    for (int t = 0; t < 8 && n > 0; t++) {
        int pk = BattleNav_Node(b->layer, g_zoneNode[b->layer][z][rnd_n(n)], p);
        if (pk < 0 || (part >= 0 && !BattleNav_Reaches(b->layer, part, pk)) || dist3(p, pos) < 600.0f ||
            (b->layer == NAV_GROUND && near_bad(p, 700.0f)))
            continue;
        out[0] = p[0], out[1] = p[1], out[2] = p[2];
        return 1;
    }
    return 0;
}

/* The bot's turn to weigh its goals (every BRAIN_MS, or sooner with its goal gone): every candidate is scored, as the
 * header says, and the best taken unless the goal held still stands (see GOAL_HOLD_MS, GOAL_MARGIN). Reads only. */
static void brain(Bot *b, const float *pos, u32 now)
{
    UnitExt *u = b->e->ext.unit;
    const float *rw = k_roleW[b->role];
    int heading[ZONES], hp = u->max_health > 0 ? u->health * 100 / u->max_health : 100;
    int part = BattleNav_Part(b->layer, pos), here = zone_of(pos), valid = b->has_goal, k, z;
    float cur = -1.0f, q[3], d, sc;
    BrainPick best;
    best.kind = GOAL_NONE, best.urgent = 0, best.id = 0, best.ent = NULL, best.score = 0.0f;
    best.pos[0] = best.pos[1] = best.pos[2] = 0.0f;
    b->next_brain = brain_slot(b, now);
    b->brain_min = now + BRAIN_MIN_MS;
    for (z = 0; z < ZONES; z++) heading[z] = 0;
    for (k = 0; k < g_botCount; k++) { /* the spread rule: the other bots' goals, by zone */
        const Bot *o = &g_bots[k];
        if (o != b && o->alive && o->has_goal) heading[zone_of(o->goal)]++;
    }

    /* the goal held: taken, gone, or one of the candidates below (its score again), else it ends */
    if (b->goal_kind == GOAL_TURRET) {
        Entity *e = entity_at(b->goal_id);
        if (e != NULL && turret_up(e) && e->ext.unit->team == b->team) {
            valid = 0;
            if (b->eng_target == b->goal_id) { /* it was shooting it: its shots took it */
                b->taken++;
                if (g_trace) game_log_line("battle-ai: bot %d captures turret %d", (int)(b - g_bots), (int)b->goal_id);
            }
        }
    } else if (b->goal_kind == GOAL_PICKUP && !pickup_up(b->pickup)) {
        if (valid && dist3(pos, b->goal) < 400.0f) b->pickups++; /* gone as the bot got there: taken by it */
        valid = 0;
    } else if (b->goal_kind == GOAL_FREE) {
        cur = now < b->goal_hold ? 1e30f : 0.0f;
    } else if (b->goal_kind == GOAL_ZONE) {
        cur = b->goal_score;
    } else if (b->goal_kind == GOAL_NONE) {
        valid = 0;
    }

    for (k = 0; k < g_turretCount; k++) { /* (a) turrets its team could take */
        Entity *e = entity_at(g_turret[k]);
        int tp = g_turretPart[k][b->layer];
        if (!turret_open(b, k) || skipped(b, g_turret[k], now)) continue;
        if (b->layer == NAV_GROUND && (!g_turretCar[k] || tp < 0)) continue;
        if (part >= 0 && tp >= 0 && !BattleNav_Reaches(b->layer, part, tp)) continue;
        pos_of(e, q);
        sc = (e->ext.unit->team >= 4 ? TURRET_W : 0.75f * TURRET_W) * rw[0] * height_w(b, q[1]) * dist_w(dist3(pos, q)) /
             (float)(1 + heading[zone_of(q)]);
        if (valid && b->goal_kind == GOAL_TURRET && b->goal_id == g_turret[k]) cur = sc;
        offer(&best, GOAL_TURRET, g_turret[k], e, q, sc, 0);
    }
    for (Entity *p = g_world->pickups; p != NULL; p = ENTITY_PICKUP_EXT(p)->next) { /* (b) pickups it needs */
        int type = ENTITY_PICKUP_EXT(p)->type, urgent;
        float need;
        const Vec3 *v;
        if (!pickup_up(p) || (p == b->skip_pickup && now < b->skip_until)) continue;
        need = pickup_need(b, type, hp, &urgent);
        if (need <= 0.0f) continue;
        v = &((const Transform *)p->body)->pos;
        q[0] = v->x, q[1] = v->y, q[2] = v->z;
        if (b->layer == NAV_GROUND && part >= 0 && !BattleNav_Reaches(NAV_GROUND, part, pickup_part(p, q))) continue;
        sc = PICKUP_W * need * (urgent && rw[1] < 2.0f ? 2.0f : rw[1]) * height_w(b, q[1]) * dist_w(dist3(pos, q)) /
             (float)(1 + heading[zone_of(q)]);
        if (valid && b->goal_kind == GOAL_PICKUP && b->pickup == p) cur = sc, b->goal_urgent = urgent;
        offer(&best, GOAL_PICKUP, type, p, q, sc, urgent);
    }
    for (k = 0; k < WORLD_ENTITY_COUNT(g_world); k++) { /* (c) enemies to hunt */
        Entity *e = g_world->entities[k];
        float frac;
        int mine;
        if (e == b->e || !live(e) || e->ext.unit->team == b->team || skipped(b, k + 1, now)) continue;
        pos_of(e, q);
        d = dist3(pos, q);
        if (d > HUNT_FAR) continue;
        frac = e->ext.unit->max_health > 0 ? (float)e->ext.unit->health / (float)e->ext.unit->max_health : 1.0f;
        if (frac > 1.0f) frac = 1.0f;
        sc = (ENEMY_W * (2.0f - frac) + boss_bonus(e)) * rw[2] * dist_w(d) / (float)(1 + heading[zone_of(q)]);
        if (b->layer == NAV_GROUND && e->desc->kind != 10) sc *= 0.4f; /* a car can only wait under an aircraft */
        mine = valid && b->goal_kind == GOAL_ENEMY && b->goal_id == k + 1;
        if (sc <= best.score && !mine) continue; /* the route check only for one that could win */
        if (b->layer == NAV_GROUND && part >= 0) { /* a car, or the floor under an aircraft, this car's routes reach */
            int ep = BattleNav_Part(NAV_GROUND, q);
            if (ep < 0 || !BattleNav_Reaches(NAV_GROUND, part, ep)) continue;
        }
        if (mine) cur = sc;
        offer(&best, GOAL_ENEMY, k + 1, e, q, sc, 0);
    }
    if (b->goal_kind >= GOAL_TURRET && b->goal_kind <= GOAL_ENEMY && cur < 0.0f) valid = 0; /* no longer a candidate */
    for (z = 0; z < ZONES; z++) { /* (d) zones it has not been in lately */
        u32 since = now - b->zone_seen[z];
        float stale = since >= ZONE_STALE_MS ? 1.0f : (float)since / (float)ZONE_STALE_MS, g[3];
        if (z == here || g_zoneN[b->layer][z] == 0) continue;
        sc = ZONE_W * stale * rw[3] * dist_w(dist3(pos, g_zoneMid[b->layer][z])) / (float)(1 + heading[z]);
        if (sc <= best.score || !zone_node(b, z, part >= 0 ? part : BattleNav_MainPart(b->layer), pos, g)) continue;
        offer(&best, GOAL_ZONE, z, NULL, g, sc, 0);
    }

    if (valid && (best.kind == GOAL_NONE ||
                  (best.kind == b->goal_kind && (best.kind == GOAL_PICKUP ? best.ent == b->pickup : best.id == b->goal_id)) ||
                  (b->goal_kind >= GOAL_TURRET && now - b->goal_since < GOAL_HOLD_MS) || best.score <= cur * GOAL_MARGIN)) {
        if (b->goal_kind == GOAL_ENEMY) { /* the goal stays: a hunted enemy's moves move it */
            pos_of(entity_at(b->goal_id), q);
            if (dist3(q, b->goal) > 600.0f) {
                int ep = b->layer == NAV_GROUND && part >= 0 ? BattleNav_Part(NAV_GROUND, q) : part;
                if (b->layer == NAV_GROUND && part >= 0 && (ep < 0 || !BattleNav_Reaches(NAV_GROUND, part, ep))) {
                    b->has_goal = 0, b->route_n = b->route_i = 0; /* it moved where this car's routes don't go */
                    goal_failed(b, now);
                    return;
                }
                set_goal(b, q, now);
            }
        }
        return;
    }
    if (best.kind == GOAL_NONE) { /* nothing to go for: the route's fallback node */
        if (b->state == ST_PICKUP) b->state = ST_ROAM;
        b->has_goal = 0, b->route_n = b->route_i = 0, b->goal_kind = GOAL_NONE;
        return;
    }
    if (g_trace) {
        game_log_line("battle-ai: bot %d goal %s %d at %.0f %.0f %.0f score %.1f heading %d (was %s)", (int)(b - g_bots),
                      k_goals[best.kind], (int)best.id, best.pos[0], best.pos[1], best.pos[2], best.score,
                      heading[zone_of(best.pos)], k_goals[b->goal_kind]);
    }
    if (b->state == ST_PICKUP && best.kind != GOAL_PICKUP) b->state = ST_ROAM;
    set_goal(b, best.pos, now);
    b->goal_kind = best.kind, b->goal_id = best.id, b->goal_score = best.score, b->goal_urgent = best.urgent;
    b->goal_since = now;
    if (best.kind == GOAL_PICKUP) b->pickup = best.ent, b->pickup_since = now;
    b->goals++;
    b->hunts += best.kind == GOAL_ENEMY;
    b->zone_goals += best.kind == GOAL_ZONE;
}

/* Starts the bot's route search (the one search under way, worked on in update() each tick). */
static void plan_start(Bot *b, const float *pos, u32 now)
{
    BattleNav_PathBegin(b->layer, pos, b->goal);
    g_planBot = (int)(b - g_bots);
    g_planGoal[0] = b->goal[0], g_planGoal[1] = b->goal[1], g_planGoal[2] = b->goal[2];
    b->next_plan = now + 0x40000000u; /* until it ends */
    b->plans++;
}

/* The search ended with n route points (or -1): the bot's new route, unless its goal changed meanwhile (then it
 * plans again). */
static void plan_end(Bot *b, int n, u32 now)
{
    float pos[3];
    g_planBot = -1;
    if (!b->alive || !b->has_goal || b->goal[0] != g_planGoal[0] || b->goal[1] != g_planGoal[1] || b->goal[2] != g_planGoal[2]) {
        b->next_plan = now;
        return;
    }
    pos_of(b->e, pos);
    b->route_i = 0;
    if (n <= 0) {
        b->plan_fails++;
        b->route_n = 0;
        b->has_goal = 0;
        b->fail_until = now + 500;
        if (!b->chase_plan) {
            b->fail_run++;
        } else if (b->target != 0) { /* a chased target this car has no route to: another, for a while */
            b->ignore = b->target, b->ignore_until = now + 6000, b->target = 0;
        }
        goal_failed(b, now); /* not reachable from here: no retrying it (a pickup, turret or enemy) */
        return;
    }
    if (b->layer == NAV_GROUND) {
        for (int i = 0; i < n; i++) { /* a route through a spot where bots get stuck: another goal */
            if (dist3(pos, g_planRoute[i]) > 300.0f && near_bad(g_planRoute[i], 250.0f)) {
                b->route_n = 0, b->has_goal = 0, b->fail_until = now + 250;
                goal_failed(b, now);
                return;
            }
        }
    }
    if (BattleNav_PathInfo(g_planWidth, g_planTele, g_planDrop, ROUTE_MAX) != n) {
        for (int i = 0; i < n; i++) g_planWidth[i] = 1e30f, g_planTele[i] = g_planDrop[i] = 0;
    }
    for (int i = 0; i < n; i++) {
        b->route[i][0] = g_planRoute[i][0], b->route[i][1] = g_planRoute[i][1], b->route[i][2] = g_planRoute[i][2];
        b->route_w[i] = g_planWidth[i], b->route_t[i] = (u8)(g_planTele[i] != 0), b->route_d[i] = (u8)(g_planDrop[i] != 0);
    }
    b->route_n = n;
    b->fail_run = 0;
    b->next_plan = now + PLAN_MS + (u32)((b - g_bots) * 137 % 400);
}

/* A route point is passed: a car within reach of it across; an aircraft within reach, or over or under it within
 * twice that (the feelers keep a helicopter off a low point, and it circled one for 40 s in arena 6). */
static int passed(const Bot *b, const float *pos, const float *p, float reach)
{
    float dy = pos[1] - p[1];
    if (b->layer == NAV_GROUND) return distxz(pos, p) < reach;
    return dist3(pos, p) < reach || (distxz(pos, p) < reach * 0.75f && dy * dy < 4.0f * reach * reach);
}

/* How far along the level line a..p pos is: 0 at a, 1 at p (1 for a line too short to have a direction). */
static float seg_t(const float *a, const float *p, const float *pos)
{
    float dx = p[0] - a[0], dz = p[2] - a[2], l2 = dx * dx + dz * dz;
    return l2 < 1.0f ? 1.0f : ((pos[0] - a[0]) * dx + (pos[2] - a[2]) * dz) / l2;
}

/* The way to route point i, or on from it, is narrow (a car's route). */
static int narrow_at(const Bot *b, int i)
{
    float lim = BATTLE_NAV_NARROW * BattleNav_Size(NAV_GROUND);
    return b->route_w[i] < lim || (i + 1 < b->route_n && b->route_w[i + 1] < lim);
}

/* The bot is past its current route point: as passed(), but on a narrow way a car only close to the point, or beyond
 * it along its way there, so it never cuts a corner over a drop. A teleport's entry is passed only by being sent on
 * (teleported()). */
static int route_passed(const Bot *b, const float *pos, float reach)
{
    const float *p = b->route[b->route_i];
    float w = BattleNav_Size(NAV_GROUND);
    if (b->route_t[b->route_i]) return 0;
    if (b->layer != NAV_GROUND || !narrow_at(b, b->route_i)) return passed(b, pos, p, reach);
    if (distxz(pos, p) < 0.6f * w) return 1;
    return b->route_i > 0 && seg_t(b->route[b->route_i - 1], p, pos) >= 1.0f && distxz(pos, p) < 1.5f * w;
}

/* A car's route on or toward a narrow way (or a teleport's entry): it keeps its care (slow, edge feelers) a while,
 * and on the narrow part aims along the way's middle line (the map's link, whose width was measured) two car widths
 * ahead of itself rather than straight at the point. */
static void narrow_way(Bot *b, const float *pos, float *aim, u32 now)
{
    float w = BattleNav_Size(NAV_GROUND), lim = BATTLE_NAV_NARROW * w;
    int i = b->route_i, on = b->route_w[i] < lim;
    int close_by = distxz(pos, b->route[i]) < NARROW_NEAR * w;
    const float *a, *p;
    float t;
    if (!on && !(close_by && (b->route_t[i] || (i + 1 < b->route_n && b->route_w[i + 1] < lim)))) return;
    b->narrow_until = now + NARROW_HOLD_MS;
    if (!on || i == 0) return;
    a = b->route[i - 1], p = b->route[i];
    t = seg_t(a, p, pos) + 2.0f * w / (distxz(a, p) > 1.0f ? distxz(a, p) : 1.0f);
    if (t >= 1.0f) return;
    if (t < 0.0f) t = 0.0f;
    aim[0] = a[0] + (p[0] - a[0]) * t, aim[1] = a[1] + (p[1] - a[1]) * t, aim[2] = a[2] + (p[2] - a[2]) * t;
}

/* The vehicle moved further in one tick than any drives: a teleport zone sent it on. On a route through that
 * teleport the route goes on from the point after the entry; else it plans again from here. */
static void teleported(Bot *b, const float *pos, u32 now)
{
    b->teleports++;
    b->jumped = 1;
    game_log_line("battle-ai: bot %d teleported from %.0f %.0f %.0f to %.0f %.0f %.0f", (int)(b - g_bots),
                  b->last_pos[0], b->last_pos[1], b->last_pos[2], pos[0], pos[1], pos[2]);
    if (b->route_i < b->route_n && b->route_t[b->route_i]) {
        b->route_i++;
    } else {
        b->route_n = b->route_i = 0;
        if (g_planBot != (int)(b - g_bots)) b->next_plan = now;
    }
}

/* A car's route drives off an edge here: it aims at a drop link's foot, or is close to the drop's top. */
static int drop_ahead(const Bot *b, const float *pos)
{
    int i = b->route_i;
    if (i >= b->route_n) return 0;
    if (b->route_d[i]) return 1;
    return i + 1 < b->route_n && b->route_d[i + 1] && distxz(pos, b->route[i]) < 3.0f * BattleNav_Size(NAV_GROUND);
}

/* A car drives straight at its target only when it is near across and, a car target, on about the car's level (else
 * the car chases it by route), and not for a while after the edge feelers turned it back on its way there. */
static int car_direct(const Bot *b, const float *pos, const Entity *t, const float *tp, u32 now)
{
    float dy = tp[1] - pos[1], lim = ENGAGE_DY * BattleNav_Size(NAV_GROUND);
    if (now < b->chase_until || distxz(pos, tp) > ENGAGE_DIRECT) return 0;
    return t->desc->kind != 10 || (dy < lim && dy > -lim);
}

/* ---- Targets ---- */

static void scan(Bot *b, const float *pos, u32 now)
{
    float best = 1e30f;
    s32 pick = 0;
    b->next_scan = now + SCAN_MS;
    if (b->kind == 11 && b->pass != PASS_RUN && targetable(b, b->target, entity_at(b->target))) return; /* a pass ends on its target */
    for (s32 i = 0; i < WORLD_ENTITY_COUNT(g_world); i++) {
        Entity *e = g_world->entities[i];
        float q[3], d, score;
        int chasers = 0;
        if (e == b->e || !live(e) || e->ext.unit->team == b->team) continue;
        if (i + 1 == b->ignore && now < b->ignore_until) continue;
        pos_of(e, q);
        d = dist3(pos, q);
        if (d > SIGHT || !sight(pos, q)) continue;
        for (int k = 0; k < g_botCount; k++) {
            if (&g_bots[k] != b && g_bots[k].alive && g_bots[k].target == i + 1) chasers++;
        }
        score = d + 800.0f * (float)chasers;
        if (i + 1 == b->target) score *= 0.6f; /* the one engaged stays, unless another is much nearer */
        if (score < best) best = score, pick = i + 1;
    }
    if (capture_target(b, b->goal_id) && !(b->goal_id == b->ignore && now < b->ignore_until)) {
        /* the goal's turret in sight: shot until its team holds it, first unless an enemy is much nearer */
        float q[3], d, score;
        pos_of(entity_at(b->goal_id), q);
        d = dist3(pos, q);
        score = d * 0.5f;
        if (b->goal_id == b->target) score *= 0.6f;
        if (d < SIGHT && score < best && sight_solid(pos, q)) best = score, pick = b->goal_id;
    }
    b->target = pick;
}

/* ---- Driving ---- */

static void steer_at(Bot *b, const float *pos, const float *aim)
{
    Vec3 facing, offset;
    const Mat3 *m = &b->e->body->xform.rot;
    facing.x = m->row[0].z, facing.y = m->row[1].z, facing.z = m->row[2].z;
    if (b->e->ext.unit->track_throttle < 0.0f) facing.x = -facing.x, facing.y = -facing.y, facing.z = -facing.z;
    offset.x = aim[0] - pos[0], offset.y = aim[1] - pos[1], offset.z = aim[2] - pos[2];
    Unit_SteerToward(b->e, &facing, &offset, b->kind == 11);
    if (b->kind == 12) { /* a helicopter's pitch input climbs (< 0) or descends (> 0) */
        float pitch = (pos[1] - aim[1]) * (1.0f / 250.0f);
        b->e->ext.unit->pitch_input = pitch > 1.0f ? 1.0f : pitch < -1.0f ? -1.0f : pitch;
    }
}

/* Feeler rays ahead and to either side (and below and above for aircraft): moves aim away from what they hit. */
static void feelers(Bot *b, const float *pos, const float *fwd, float *aim, int attack)
{
    float len = b->layer == NAV_GROUND ? 3.5f * BattleNav_Size(NAV_GROUND) : 8.0f * BattleNav_Size(NAV_AIR);
    float eye[3] = {pos[0], pos[1] + eye_h(b), pos[2]}, d[3], c[3], l[3], r[3], end[3];
    int hc, hl, hr;
    if (b->layer == NAV_AIR && !attack) {
        /* an aircraft on its route with the way to the point open: the map's link is clear for its size, so no
         * feeler turns it aside (side feelers at a narrow gap kept a helicopter circling short of it for 45 s in
         * arena 6). The long ray is cast again every quarter second or for a new point, not every tick. */
        u32 now = g_gameTime;
        if (now >= b->open_at || dist3(aim, b->open_aim) > 50.0f) {
            b->open_ok = !BattleNav_Ray(eye, aim, NULL);
            b->open_at = now + 250u;
            b->open_aim[0] = aim[0], b->open_aim[1] = aim[1], b->open_aim[2] = aim[2];
        }
        if (b->open_ok) return;
    }
    turn_xz(fwd, 0.0f, c);
    turn_xz(fwd, 35.0f, l);
    turn_xz(fwd, -35.0f, r);
#define HIT(dir) (end[0] = eye[0] + (dir)[0] * len, end[1] = eye[1], end[2] = eye[2] + (dir)[2] * len, \
                  BattleNav_Ray(eye, end, NULL))
    hc = HIT(c), hl = HIT(l), hr = HIT(r);
#undef HIT
    if (hc || hl || hr) {
        float deg;
        if (hl && !hr) deg = -60.0f;
        else if (hr && !hl) deg = 60.0f;
        else if (hl && hr && hc) deg = 100.0f * (float)b->turn_sign;
        else deg = 60.0f * (float)b->turn_sign;
        turn_xz(fwd, deg, d);
        aim[0] = pos[0] + d[0] * len, aim[2] = pos[2] + d[2] * len;
        if (b->layer == NAV_AIR && hl && hr && hc) aim[1] = pos[1] + len;
    }
    if (b->layer == NAV_AIR) {
        float drop = b->kind == 11 ? 300.0f : 3.0f * BattleNav_Size(NAV_AIR), ahead = b->kind == 11 ? 600.0f : len * 0.5f;
        if (attack) { /* attacking a target in sight: only the ground close below and ahead pulls it up */
            drop = b->kind == 11 ? 120.0f : 1.2f * BattleNav_Size(NAV_AIR);
            ahead = b->kind == 11 ? 250.0f : 0.0f;
        }
        float down[3] = {eye[0] + fwd[0] * ahead, eye[1] - drop, eye[2] + fwd[2] * ahead};
        float up[3] = {eye[0], eye[1] + 3.0f * BattleNav_Size(NAV_AIR), eye[2]};
        if (BattleNav_Ray(eye, down, NULL)) aim[1] = pos[1] + len;
        else if (BattleNav_Ray(eye, up, NULL) && aim[1] > pos[1]) aim[1] = pos[1] - len * 0.5f;
    }
}

/* Above CLASSIC_MAX bots: the nearest bot ahead within CROWD turns this one aside (the feelers, after, still keep it
 * off walls), and aircraft also part in height. */
static void keep_apart(Bot *b, const float *pos, const float *fwd, float *aim)
{
    float best = CROWD * CROWD, bx = 0.0f, bz = 0.0f, by = 0.0f, d[3], len;
    int found = 0;
    if (g_botCount <= CLASSIC_MAX) return;
    for (int k = 0; k < g_botCount; k++) {
        Bot *o = &g_bots[k];
        float q[3], dx, dy, dz, d2;
        if (o == b || !o->alive) continue;
        pos_of(o->e, q);
        dx = q[0] - pos[0], dy = q[1] - pos[1], dz = q[2] - pos[2];
        if (dy * dy > CROWD * CROWD || dx * fwd[0] + dz * fwd[2] <= 0.0f) continue;
        d2 = dx * dx + dz * dz;
        if (d2 < best) best = d2, bx = dx, by = dy, bz = dz, found = 1;
    }
    if (!found) return;
    len = distxz(pos, aim);
    if (len < 300.0f) len = 300.0f;
    turn_xz(fwd, fwd[0] * bz - fwd[2] * bx > 0.0f ? -35.0f : 35.0f, d);
    aim[0] = pos[0] + d[0] * len, aim[2] = pos[2] + d[2] * len;
    if (b->layer == NAV_AIR) aim[1] += by > 0.0f ? -150.0f : 150.0f;
}

static void set_throttle(Bot *b, float t)
{
    if (b->kind == 11 && t < 0.0f) t = 0.0f;
    if (t > 1.0f) t = 1.0f;
    if (t < -1.0f) t = -1.0f;
    b->e->ext.unit->track_throttle = t;
}

/* Edge feelers for the floor ahead of a car's wheels, on every car (2026-11-09: in f1b74bd's runs most falls were cars
 * in Engage or Evade driving straight off a ledge, away from any narrow way, where the feelers then were). With none
 * ahead in the middle, or on both sides, it backs up toward its last route point (routed: on its route; else straight
 * back) for EDGE_BACK_MS, then re-aims, and a car that was driving straight at its target chases it by route a while;
 * with none on one side its aim moves the other way. Not where the route drives off the edge on purpose (a drop link).
 * Returns 1 while backing (its controls are set). */
static int edge_guard(Bot *b, const float *pos, const float *fwd, float *aim, int routed, u32 now)
{
    float w = BattleNav_Size(NAV_GROUND), f[3], back[3];
    int bits;
    if (b->layer != NAV_GROUND || (routed && drop_ahead(b, pos))) return 0;
    if (routed && b->route_i > 0 && b->route_i <= b->route_n) {
        back[0] = b->route[b->route_i - 1][0], back[1] = b->route[b->route_i - 1][1], back[2] = b->route[b->route_i - 1][2];
    } else {
        back[0] = pos[0] - fwd[0] * 4.0f * w, back[1] = pos[1], back[2] = pos[2] - fwd[2] * 4.0f * w;
    }
    if (now >= b->back_until) {
        turn_xz(fwd, 0.0f, f);
        bits = BattleNav_FloorAhead(pos, f, EDGE_AHEAD * w, EDGE_SIDE * w);
        if (bits < 0) return 0;
        if ((bits & 2) && (bits & 5)) {
            float s = EDGE_SHIFT * w;
            if (!(bits & 1)) aim[0] += f[2] * s, aim[2] -= f[0] * s;      /* no floor at (-f.z, f.x): the other way */
            else if (!(bits & 4)) aim[0] -= f[2] * s, aim[2] += f[0] * s;
            return 0;
        }
        b->back_until = now + EDGE_BACK_MS;
        b->edge_backs++;
        if (b->state == ST_ENGAGE) b->chase_until = now + CHASE_HOLD_MS;
        game_log_line("battle-ai: bot %d edge at %.0f %.0f %.0f, backs up (floor ahead %d)", (int)(b - g_bots), pos[0],
                      pos[1], pos[2], bits);
    }
    set_throttle(b, -0.5f);
    steer_at(b, pos, back);
    return 1;
}

/* The aircraft holds the game's player drive functions keep: a plane lets go of its landing hold once its thrust is
 * up (or it is off the ground), a helicopter's tilt hold ends in the air and it cannot descend on the ground. */
static void air_holds(Bot *b)
{
    Entity *e = b->e;
    UnitExt *u = e->ext.unit;
    RigidBody *body = e->body;
    if (b->kind == 11 && (e->state_flags & ENTITY_STATE_HOLD_TILT) != 0) {
        u->pitch_input = 0.0f;
        if (Unit_FirstTwoWheelsOnGround(e) == 0 || !(BODY_K11_THRUST_LOW(body) > *(const f32 *)((const u8 *)body + 0x140))) {
            e->state_flags &= ~ENTITY_STATE_HOLD_TILT;
            Body_UseStabilizeStep(body);
        }
    } else if (b->kind == 12) {
        if (Unit_AllWheelsOnGround(e) == 0) e->state_flags &= ~ENTITY_STATE_HOLD_TILT;
        else if (u->pitch_input > 0.0f) u->pitch_input = 0.0f;
    }
}

/* The first gun's tracer ray, as Tracer_Fire makes it: the gun point's transform, its z axis and the weapon's range.
 * 0 when the unit has no gun. */
static int gun_ray(Bot *b, float o[3], float dir[3], float *range)
{
    UnitExt *u = b->e->ext.unit;
    const UnitDef *def = u->def;
    WeaponSlot *s0 = &u->slots[0];
    Transform xf;
    if (def == NULL || def->gun_count <= 0 || def->guns == NULL || s0->enabled == NULL) return 0;
    (void)RigidBody_GetPointTransform(&xf, b->e->body, def->guns[0].point);
    o[0] = xf.pos.x, o[1] = xf.pos.y, o[2] = xf.pos.z;
    dir[0] = xf.rot.row[0].z, dir[1] = xf.rot.row[1].z, dir[2] = xf.rot.row[2].z;
    *range = WeaponDef_GetRange(s0->enabled, s0->level);
    if (*range <= 0.0f || *range > GUN_RANGE) *range = GUN_RANGE;
    return 1;
}

/* An aircraft's guns are on: the gun ray passes the target's middle within its size (plus the tracers' spread), in
 * range, with nothing between (a solid target, a turret: nothing but itself). */
static int gun_on(Bot *b, const float *tp, int solid)
{
    float o[3], dir[3], range, to[3], along, miss[3], m, hit[3];
    if (!gun_ray(b, o, dir, &range)) return 0;
    to[0] = tp[0] - o[0], to[1] = tp[1] + 10.0f - o[1], to[2] = tp[2] - o[2];
    along = to[0] * dir[0] + to[1] * dir[1] + to[2] * dir[2];
    if (along <= 0.0f || along > range) return 0;
    miss[0] = to[0] - dir[0] * along, miss[1] = to[1] - dir[1] * along, miss[2] = to[2] - dir[2] * along;
    m = sq(miss[0] * miss[0] + miss[1] * miss[1] + miss[2] * miss[2]);
    if (m > 60.0f + 0.03f * along) return 0;
    to[0] = tp[0], to[1] = tp[1] + 10.0f, to[2] = tp[2];
    if (!BattleNav_Ray(o, to, solid ? hit : NULL)) return 1;
    return solid && dist3(hit, to) < TURRET_NEAR;
}

static void fire(Bot *b, Entity *t, float dot, float d, int guns, u32 now)
{
    float cone = b->layer == NAV_AIR ? 0.8f : 0.9f, min_d = b->layer == NAV_AIR ? 300.0f : 500.0f; /* missiles home */
    Entity *e = b->e;
    UnitExt *u = e->ext.unit;
    WeaponSlot *s0 = &u->slots[0];
    if (s0->enabled != NULL && guns) { /* held fire, as the player's: the period ramps from start to end */
        const WeaponFireRate *r = WeaponDef_GetFireRate(s0->enabled, s0->level);
        u32 ps = r != NULL && r->period_start > 0 ? (u32)r->period_start : 150u;
        u32 pe = r != NULL && r->period_end > 0 ? (u32)r->period_end : ps, period = ps, held;
        if (b->fire_start == 0 || now - b->last_shot > ps + 100u) {
            b->fire_start = b->last_shot = now;
            Unit_FireGuns(e, s0);
            b->shots++;
        } else {
            held = now - b->fire_start;
            if (r != NULL && r->ramp_ticks > 0 && held > (u32)r->delay) {
                u32 n = held - (u32)r->delay;
                period = n >= (u32)r->ramp_ticks ? pe : (u32)((s32)ps + ((s32)pe - (s32)ps) * (s32)n / r->ramp_ticks);
            }
            if (period < 16u) period = 16u;
            for (int k = 0; k < 8 && now - b->last_shot >= period; k++) {
                Unit_FireGuns(e, s0);
                b->shots++;
                b->last_shot += period;
            }
        }
    }
    if (dot > cone && d > min_d && d < SIGHT && now >= b->next_launch) {
        for (int k = 1; k < 3; k++) {
            WeaponSlot *s = &u->slots[k];
            if (s->enabled == NULL) continue;
            if (k == 1) {
                if ((e->state_flags & ENTITY_STATE_SLOT1_LOCKED) == 0 && s->ammo <= 0) continue;
                Unit_FireLaunchers(e, s, t);
            } else {
                UnitDef *def = u->def;
                s32 point = 0;
                if (s->ammo <= 0) continue;
                if (def != NULL && (def->flags & UNIT_DEF_HAS_LAUNCH_POINTS) != 0 && UNIT_DEF_LAUNCH_POINTS(def) != NULL)
                    point = UNIT_DEF_LAUNCH_POINTS(def)->projectile;
                (void)MpBalance_ProjectileSpawn(e, point, s, t, 1); /* the arena's rocket speed (mp_balance.c) */
                s->ammo--;
            }
            b->next_launch = now + LAUNCH_MS;
            b->launches++;
            break;
        }
    }
}

/* Progress samples: stuck seconds (no progress over 3 s), Unstuck after 2 s, a respawn after 12 s. Returns 1 when the
 * bot was respawned. */
static int progress(Bot *b, const float *pos, u32 now)
{
    float thr = b->layer == NAV_GROUND ? BattleNav_Size(NAV_GROUND) : 2.0f * BattleNav_Size(NAV_AIR);
    int k;
    int jumped = b->jumped;
    if (now < b->next_sample) return 0;
    b->next_sample = now + 500;
    b->jumped = 0;
    if (b->layer == NAV_GROUND && now < b->narrow_until) b->narrow_ms += 500;
    for (k = SAMPLES - 1; k > 0; k--) {
        b->samples[k][0] = b->samples[k - 1][0], b->samples[k][1] = b->samples[k - 1][1], b->samples[k][2] = b->samples[k - 1][2];
    }
    b->samples[0][0] = pos[0], b->samples[0][1] = pos[1], b->samples[0][2] = pos[2];
    if (b->sample_n < SAMPLES) b->sample_n++;
    if (b->kind == 10 && b->sample_n >= 2 && !jumped && b->samples[1][1] - pos[1] > FALL_DROP) { /* a teleport is no fall */
        if (now < b->drop_until || now - b->spawn_at <= SPAWN_DROP_MS) { /* its route's own drop, or off a spawn locator */
            int planned = now < b->drop_until;
            if (planned) b->drops++;
            else b->spawn_drops++;
            game_log_line("battle-ai: bot %d drops %.0f from %.0f %.0f %.0f (%s)", (int)(b - g_bots), b->samples[1][1] - pos[1],
                          b->samples[1][0], b->samples[1][1], b->samples[1][2], planned ? "route" : "spawn");
        } else {
            b->falls++;
            game_log_line("battle-ai: bot %d falls %.0f from %.0f %.0f %.0f narrow %d", (int)(b - g_bots),
                          b->samples[1][1] - pos[1], b->samples[1][0], b->samples[1][1], b->samples[1][2],
                          b->narrow_until != 0 && now < b->narrow_until + 500u);
        }
    }
    if (b->kind == 12 && (b->anchor_at == 0 || b->anchor_at < b->spawn_at || b->state == ST_ENGAGE || dist3(pos, b->anchor) > HOVER_R)) {
        b->anchor[0] = pos[0], b->anchor[1] = pos[1], b->anchor[2] = pos[2], b->anchor_at = now | 1u;
    } else if (b->kind == 12 && now - b->anchor_at >= HOVER_MS) {
        b->stuck_respawns++;
        game_log_line("battle-ai: bot %d stayed within %.0f of %.0f %.0f %.0f for %u ms (%s), respawns", (int)(b - g_bots), HOVER_R,
                      b->anchor[0], b->anchor[1], b->anchor[2], (unsigned)(now - b->anchor_at), k_states[b->state]);
        b->anchor_at = 0;
        b->wait_from = now;
        if (spawn(b, now)) return 1;
        b->alive = 0, b->pending = 1, b->state = ST_DEAD;
        Entity_HaltById(b->id);
        return 1;
    }
    if (b->kind != 11 && b->state == ST_ENGAGE && b->target != 0 && b->target_d < 1500.0f && (b->kind == 12 || b->direct)) {
        b->last_move = now;
        return 0;
    }
    if (b->layer == NAV_GROUND && b->fail_run >= (b->fail_run >= 3 && BattleNav_Part(NAV_GROUND, pos) < 0 ? 3 : 10)) {
        /* off every route: no map node reaches it (after 3 failed plans), or 10 failed plans in a row; start over */
        b->fail_run = 0;
        b->stuck_respawns++;
        game_log_line("battle-ai: bot %d at %.0f %.0f %.0f has no route, respawns", (int)(b - g_bots), pos[0], pos[1], pos[2]);
        b->wait_from = now;
        if (spawn(b, now)) return 1;
        b->alive = 0, b->pending = 1, b->state = ST_DEAD;
        Entity_HaltById(b->id);
        return 1;
    }
    if (b->sample_n >= SAMPLES && dist3(pos, b->samples[SAMPLES - 1]) < thr) b->stuck_ms += 500;
    if (b->sample_n < 5) return 0;
    if (dist3(pos, b->samples[4]) >= thr) {
        b->last_move = now;
        return 0;
    }
    if (now - b->last_move >= STUCK_RESPAWN_MS) {
        b->stuck_respawns++;
        game_log_line("battle-ai: bot %d stuck %u ms, respawns", (int)(b - g_bots), (unsigned)(now - b->last_move));
        b->wait_from = now;
        if (spawn(b, now)) return 1;
        b->alive = 0, b->pending = 1, b->state = ST_DEAD;
        Entity_HaltById(b->id);
        return 1;
    }
    if (b->state != ST_UNSTUCK && now >= b->unstuck_ok) {
        if (dist3(pos, b->trip_pos) < TRIP_SPOT && now - b->trip_at < TRIP_MS && b->trip_at != 0) b->trip_repeat++;
        else b->trip_repeat = 0;
        b->trip_pos[0] = pos[0], b->trip_pos[1] = pos[1], b->trip_pos[2] = pos[2];
        b->trip_at = now;
        game_log_line("battle-ai: bot %d unstuck at %.0f %.0f %.0f (%s, repeat %d) goal %.0f %.0f %.0f route %d/%d",
                      (int)(b - g_bots), pos[0], pos[1], pos[2], k_states[b->state], b->trip_repeat, b->goal[0],
                      b->goal[1], b->goal[2], b->route_i, b->route_n);
        if (b->trip_repeat >= 3) { /* the same spot again and again: start over somewhere else */
            b->stuck_respawns++;
            b->trip_repeat = 0;
            b->wait_from = now;
            if (spawn(b, now)) return 1;
            b->alive = 0, b->pending = 1, b->state = ST_DEAD;
            Entity_HaltById(b->id);
            return 1;
        }
        if (b->trip_repeat >= 2) { /* its goal leads through here: a new one, away from this spot */
            if (b->layer == NAV_GROUND) add_bad(pos);
            float g[3];
            const float *blocked = b->route_i < b->route_n ? b->route[b->route_i] : b->goal;
            float away[3] = {blocked[0], blocked[1], blocked[2]};
            goal_failed(b, now); /* a turret or enemy goal waits, a pickup is given up */
            if (far_node(b, pos, away, g)) set_goal(b, g, now), b->goal_kind = GOAL_FREE, b->goal_hold = now + GOAL_HOLD_MS;
            if (b->target != 0) b->ignore = b->target, b->ignore_until = now + 6000, b->target = 0;
        }
        b->trips++;
        b->turn_sign = -b->turn_sign;
        b->state = ST_UNSTUCK;
        b->state_until = now + UNSTUCK_MS;
        b->unstuck_ok = now + UNSTUCK_MS + UNSTUCK_AFTER_MS;
    }
    return 0;
}

static void think(Bot *b, u32 now)
{
    Entity *e = b->e, *t;
    UnitExt *u = e->ext.unit;
    float pos[3], fwd[3], aim[3], tp[3] = {0, 0, 0}, g[3], dir[3], len, dot, throttle;
    int hp, attack, backing, routed, direct;

    if (!b->alive) {
        if (b->pending ||
            (now - b->died_at >= RESPAWN_MS && ((e->state_flags & ENTITY_STATE_HALTED) || now - b->died_at >= RESPAWN_MAX_MS))) {
            if (!b->pending) {
                b->pending = 1, b->wait_from = now;
                boss_swap(b); /* back to its own unit after its boss died */
            }
            (void)spawn(b, now);
        }
        return;
    }
    if (u->health <= 0) {
        die(b, now);
        return;
    }
    if (g_skLive) {
        bot_boss(b, now); /* its streak reached a boss: into it */
        e = b->e, u = e->ext.unit;
    }
    u->meter_shown = 0;
    pos_of(e, pos);
    fwd_of(e, fwd);
    if (b->last_ok && dist3(pos, b->last_pos) > JUMP + JUMP_SPEED * (float)(now - b->last_at)) teleported(b, pos, now);
    b->last_pos[0] = pos[0], b->last_pos[1] = pos[1], b->last_pos[2] = pos[2], b->last_ok = 1, b->last_at = now;
    b->zone_seen[zone_of(pos)] = now;
    if (progress(b, pos, now)) return;

    if (b->state == ST_UNSTUCK) {
        if (now < b->state_until) {
            if (b->layer == NAV_GROUND) { /* back out turning; at a spot it keeps coming back to, every other time forward */
                set_throttle(b, (b->trip_repeat & 1) ? 1.0f : -1.0f);
                u->steer_input = (float)b->turn_sign;
            } else {
                turn_xz(fwd, 90.0f * (float)b->turn_sign, dir);
                aim[0] = pos[0] + dir[0] * 600.0f, aim[1] = pos[1] + 600.0f, aim[2] = pos[2] + dir[2] * 600.0f;
                steer_at(b, pos, aim);
                set_throttle(b, b->kind == 11 ? 1.0f : 0.5f);
                air_holds(b);
            }
            return;
        }
        b->state = ST_ROAM;
        if (b->trip_repeat < 2) b->has_goal = 0; /* else keep the goal away from the spot */
    }

    if (now >= b->next_scan) scan(b, pos, now);
    t = entity_at(b->target);
    if (b->target != 0 && !targetable(b, b->target, t)) b->target = 0, t = NULL;
    if (t != NULL) {
        if (b->target != b->eng_target || t->ext.unit->health < b->eng_hp) {
            b->eng_target = b->target, b->eng_hp = t->ext.unit->health, b->eng_since = now;
        } else if (now - b->eng_since > 8000) {
            b->ignore = b->target, b->ignore_until = now + 8000;
            b->target = 0, b->eng_target = 0, t = NULL;
        }
    }
    if (t != NULL) {
        pos_of(t, tp), b->target_d = dist3(pos, tp);
        if (b->seen_id == b->target && now > b->seen_at && now - b->seen_at <= 100) {
            float inv = 1.0f / (float)(now - b->seen_at), v2;
            for (int k = 0; k < 3; k++) b->tvel[k] = (tp[k] - b->seen_pos[k]) * inv;
            v2 = b->tvel[0] * b->tvel[0] + b->tvel[1] * b->tvel[1] + b->tvel[2] * b->tvel[2];
            if (v2 > 9.0f) b->tvel[0] = b->tvel[1] = b->tvel[2] = 0.0f; /* a respawn or a teleport, not a speed */
        } else {
            b->tvel[0] = b->tvel[1] = b->tvel[2] = 0.0f;
        }
        if (b->seen_id != b->target) b->pass = PASS_RUN; /* a new target: a fresh run */
        b->seen_id = b->target, b->seen_at = now;
        b->seen_pos[0] = tp[0], b->seen_pos[1] = tp[1], b->seen_pos[2] = tp[2];
    }
    hp = u->max_health > 0 ? u->health * 100 / u->max_health : 100;

    if (!(b->state == ST_EVADE && now < b->state_until) &&
        (now >= b->next_brain ||
         (now >= b->brain_min && (!b->has_goal || (b->goal_kind == GOAL_TURRET && !capture_target(b, b->goal_id))))))
        brain(b, pos, now); /* its turn to weigh its goals, or its goal is gone (a turret its team now holds) */

    if (b->state == ST_EVADE && now < b->state_until) {
        /* keep going */
    } else if (t != NULL && hp < 35 && b->target_d < 1500.0f && far_node(b, pos, tp, g)) {
        b->state = ST_EVADE;
        b->state_until = now + 4000;
        set_goal(b, g, now);
        b->goal_kind = GOAL_FREE, b->goal_hold = b->state_until;
    } else if (b->state == ST_PICKUP && b->has_goal && now - b->pickup_since > PICKUP_MS) {
        give_up_pickup(b, now); /* not reached in time (an aircraft over a pickup on the ground) */
        if (t != NULL) b->state = ST_ENGAGE;
    } else if (b->goal_kind == GOAL_PICKUP && b->has_goal && (b->goal_urgent || t == NULL || dist3(pos, b->goal) < AMMO_NEAR)) {
        /* the brain's pickup: one needed now (health or fuel low) from anywhere, else only with nothing in sight or
         * when it is near: otherwise fight on */
        b->state = ST_PICKUP;
    } else if (t != NULL) {
        b->state = ST_ENGAGE;
    } else if (b->state != ST_ROAM) {
        b->state = ST_ROAM;
        if (b->has_goal && b->goal_kind >= GOAL_TURRET) set_goal(b, b->goal, now); /* the brain's goal stays: a new route */
        else b->has_goal = 0;
    }

    attack = 0;
    routed = 0;
    direct = b->state == ST_ENGAGE && t != NULL && (b->layer != NAV_GROUND || car_direct(b, pos, t, tp, now));
    b->direct = direct;
    if (direct) {
        float lp[3]; /* where the target will be: an aircraft turns onto that (its guns hit at once, as rays) */
        float lead = b->layer == NAV_AIR ? b->target_d * 0.25f : 0.0f;
        if (lead > (float)LEAD_MAX_MS) lead = (float)LEAD_MAX_MS;
        for (int k = 0; k < 3; k++) lp[k] = tp[k] + b->tvel[k] * lead;
        aim[0] = lp[0], aim[1] = lp[1], aim[2] = lp[2];
        attack = b->layer == NAV_AIR && b->target_d < SIGHT;
        if (b->layer == NAV_GROUND) {
            aim[1] = pos[1];
        } else if (b->kind == 11) { /* a plane attacks in passes: run in, extend past, turn back */
            float dxz = distxz(pos, lp), up = 0.3f * dxz, to[3] = {lp[0] - pos[0], 0.0f, lp[2] - pos[2]}, ahead;
            float tl = sq(to[0] * to[0] + to[2] * to[2]), fl = sq(fwd[0] * fwd[0] + fwd[2] * fwd[2]);
            ahead = tl > 1e-3f && fl > 1e-3f ? (fwd[0] * to[0] + fwd[2] * to[2]) / (tl * fl) : 1.0f; /* facing it: 1 */
            if (b->pass == PASS_RUN && (dxz < 450.0f || (dxz < 1200.0f && ahead < 0.3f))) { /* past it, or overshot */
                b->pass = PASS_EXTEND, b->pass_until = now + PASS_EXTEND_MS;
                turn_xz(fwd, 0.0f, b->pass_dir);
            } else if (b->pass == PASS_EXTEND && (now >= b->pass_until || distxz(pos, tp) > PASS_CLEAR)) {
                b->pass = PASS_TURN, b->pass_until = now + PASS_TURN_MS;
            } else if (b->pass == PASS_TURN && (ahead > 0.85f || now >= b->pass_until)) {
                b->pass = PASS_RUN;
            }
            if (b->pass == PASS_RUN) {
                /* far off it closes from above; within 2500 it dives straight at the target, nose (and guns) on it */
                aim[1] = dxz < 2500.0f ? lp[1] + 10.0f : lp[1] + (up > 700.0f ? 700.0f : up);
            } else if (b->pass == PASS_EXTEND) { /* straight on and up, away from the target */
                aim[0] = pos[0] + b->pass_dir[0] * 1500.0f, aim[2] = pos[2] + b->pass_dir[2] * 1500.0f;
                aim[1] = (tp[1] + 600.0f > pos[1] ? tp[1] + 600.0f : pos[1]);
                attack = 0;
            } else { /* turning back toward it, at a height to dive from */
                aim[1] = lp[1] + 400.0f;
                attack = 0;
            }
        } else { /* a helicopter holds the height that puts its gun level with the target */
            float o[3], gd[3], range;
            aim[1] = gun_ray(b, o, gd, &range) ? lp[1] + 10.0f + (pos[1] - o[1]) : lp[1] + 40.0f;
        }
    } else {
        float reach = b->layer == NAV_GROUND ? 1.5f * BattleNav_Size(NAV_GROUND) : (b->kind == 11 ? 400.0f : 200.0f);
        int chase = b->state == ST_ENGAGE && t != NULL && t->desc->kind == 10; /* a car target off its level or far */
        routed = 1;
        if (chase && (!b->has_goal || (dist3(b->goal, tp) > CHASE_MOVE && now >= b->next_plan))) set_goal(b, tp, now);
        if (!b->has_goal) {
            int part = part_at(b, pos), one_way = part != BattleNav_MainPart(b->layer) || rnd_n(LOFT_GOALS) == 0;
            if (!random_node(b, pos, part, 1500.0f, g, one_way) && !random_node(b, pos, part, 0.0f, g, one_way) &&
                !random_node(b, pos, part, 0.0f, g, 1)) {
                g[0] = pos[0] + fwd[0] * 500.0f, g[1] = pos[1], g[2] = pos[2] + fwd[2] * 500.0f;
            }
            set_goal(b, g, now);
            b->goal_kind = GOAL_FREE, b->goal_hold = now; /* a fallback: the brain's next turn replaces it */
        }
        if (now >= b->next_plan && now >= b->fail_until && g_planBot < 0) { /* else wait a turn */
            plan_start(b, pos, now);
            b->chase_plan = chase;
        }
        while (b->route_i < b->route_n && route_passed(b, pos, reach)) b->route_i++;
        if (b->layer == NAV_GROUND && b->route_i < b->route_n && b->route_d[b->route_i]) b->drop_until = now + DROP_HOLD_MS;
        if (b->route_i >= b->route_n) {
            aim[0] = b->goal[0], aim[1] = b->goal[1], aim[2] = b->goal[2];
            if (b->route_n > 0 && dist3(pos, b->goal) < reach * 2.0f) {
                if (!chase) b->reached++; /* a chase's goal is where its target was: no roam or pickup goal */
                b->has_goal = 0, b->route_n = 0;
                if (b->state == ST_PICKUP) b->skip_pickup = b->pickup, b->skip_until = now + 10000, b->state = ST_ROAM;
                if (b->goal_kind == GOAL_PICKUP) b->pickups++;
                else if (b->goal_kind == GOAL_TURRET) b->skip_id = b->goal_id, b->skip_id_until = now + SKIP_MS; /* no shot at it */
                b->goal_kind = GOAL_NONE;
            }
        } else {
            aim[0] = b->route[b->route_i][0], aim[1] = b->route[b->route_i][1], aim[2] = b->route[b->route_i][2];
            if (b->layer == NAV_GROUND) narrow_way(b, pos, aim, now);
        }
    }
    if (!attack && !(b->layer == NAV_GROUND && now < b->narrow_until)) keep_apart(b, pos, fwd, aim); /* not aside off a ledge */
    feelers(b, pos, fwd, aim, attack);
    backing = edge_guard(b, pos, fwd, aim, routed, now);

    if (!backing) {
        dir[0] = aim[0] - pos[0], dir[1] = 0.0f, dir[2] = aim[2] - pos[2];
        len = sq(dir[0] * dir[0] + dir[2] * dir[2]);
        dot = len > 1e-3f ? (fwd[0] * dir[0] + fwd[2] * dir[2]) / len : 1.0f;
        if (b->kind == 10) throttle = dot > 0.5f ? 1.0f : dot > -0.2f ? 0.6f : 0.35f;
        else if (b->kind == 11) throttle = 1.0f;
        else throttle = dot > 0.7f ? 0.8f : len < 400.0f ? 0.15f : 0.3f; /* near a point: slow, a tight turn */
        if (direct && b->kind == 10 && b->target_d < 500.0f) throttle = 0.3f;
        if (b->state == ST_ENGAGE && b->kind == 12) { /* stand off: close in, hold, back away */
            float dxz = distxz(pos, tp);
            throttle = dxz > 1000.0f ? 0.8f : dxz < 450.0f ? -0.4f : 0.1f;
        }
        if (b->layer == NAV_GROUND && now < b->narrow_until) { /* a narrow way: slow, slower still while turning onto it */
            float cap = dot > 0.9f ? NARROW_FAST : NARROW_SLOW;
            if (throttle > cap) throttle = cap;
        }
        if (b->layer == NAV_GROUND && routed && b->route_i < b->route_n && b->route_t[b->route_i] && throttle > TELE_SLOW &&
            distxz(pos, b->route[b->route_i]) < NARROW_NEAR * BattleNav_Size(NAV_GROUND)) {
            throttle = TELE_SLOW; /* the zone keeps the car's speed: in arena 4, 61 cars fell off the loft within 5 s of landing */
        }
        set_throttle(b, throttle);
        steer_at(b, pos, aim);
        if (b->layer == NAV_AIR) air_holds(b);
    }

    if (t != NULL) {
        float to[3] = {tp[0] - pos[0], tp[1] - pos[1], tp[2] - pos[2]};
        float d = sq(to[0] * to[0] + to[1] * to[1] + to[2] * to[2]);
        float cone = d > 1e-3f ? (fwd[0] * to[0] + fwd[1] * to[1] + fwd[2] * to[2]) / d : 0.0f;
        int guns;
        if (b->kind != 11) { /* ground and helicopter guns fire level: judge the cone flat, the height apart */
            float fl = sq(to[0] * to[0] + to[2] * to[2]), ff = sq(fwd[0] * fwd[0] + fwd[2] * fwd[2]);
            float dy = to[1] < 0.0f ? -to[1] : to[1];
            cone = fl > 1e-3f && ff > 1e-3f ? (fwd[0] * to[0] + fwd[2] * to[2]) / (fl * ff) : 0.0f;
            if (b->kind == 12 && dy > 0.35f * d) cone = 0.0f;
        }
        guns = b->layer == NAV_AIR ? gun_on(b, tp, t->desc->kind == ENTITY_KIND_TARGET) : cone > 0.96f && d < GUN_RANGE;
        if (guns && b->layer == NAV_AIR) b->aimed++;
        fire(b, t, cone, d, guns, now);
    }
}

/* Reads only: the pools' use (a full pool makes a shot or effect fail silently), and every 500 ms which bots have
 * another within CROWD. */
static void measure(u32 now)
{
    WorldMemory *m = WORLD_MEMORY(g_world);
    const WorldPool *pools[4] = {&m->pool_a, &m->pool_c, &m->objects, &m->events};
    for (int k = 0; k < 4; k++) {
        if (pools[k]->used > g_peak[k]) g_peak[k] = pools[k]->used;
        if (pools[k]->used >= pools[k]->capacity) g_fullTicks[k]++;
    }
    if ((s32)(now - g_nextCrowd) < 0) return;
    g_nextCrowd = now + 500;
    for (int i = 0; i < g_botCount; i++) {
        float p[3], q[3];
        if (!g_bots[i].alive) continue;
        pos_of(g_bots[i].e, p);
        for (int k = 0; k < g_botCount; k++) {
            if (k == i || !g_bots[k].alive) continue;
            pos_of(g_bots[k].e, q);
            if (dist3(p, q) < CROWD) {
                g_crowdMs[i] += 500;
                break;
            }
        }
    }
}

static void summary(u32 now)
{
    WorldMemory *m = WORLD_MEMORY(g_world);
    for (int i = 0; i < g_botCount; i++) {
        Bot *b = &g_bots[i];
        game_log_line("battle-ai: t %u bot %d kind %d team %d kills %d teamkills %d deaths %d stuck %u.%u s unstuck %d "
                      "stuck-respawns %d plans %d fails %d shots %d launches %d state %s events %u aimed %d dealt %d reached %d falls %d",
                      (unsigned)now, i, b->kind, b->team, b->kills, b->teamkills, b->deaths, (unsigned)(b->stuck_ms / 1000),
                      (unsigned)(b->stuck_ms % 1000 / 100), b->trips, b->stuck_respawns, b->plans, b->plan_fails,
                      b->shots, b->launches, k_states[b->state], (unsigned)ENTITY_EVENT_COUNT(b->e), b->aimed, (int)b->dealt, b->reached, b->falls);
        game_log_line("battle-ai: t %u bot %d nav teleports %d edge-backs %d narrow %u.%u s drops %d spawn-drops %d", (unsigned)now,
                      i, b->teleports, b->edge_backs, (unsigned)(b->narrow_ms / 1000), (unsigned)(b->narrow_ms % 1000 / 100),
                      b->drops, b->spawn_drops);
        game_log_line("battle-ai: t %u bot %d brain role %s goals %d turrets-taken %d pickups %d hunts %d zones %d", (unsigned)now,
                      i, k_roles[b->role], b->goals, b->taken, b->pickups, b->hunts, b->zone_goals);
    }
    game_log_line("battle-ai: t %u pools events %d/%d projectiles %d/%d teleports-fixed %d", (unsigned)now,
                  (int)m->events.used, (int)m->events.capacity, (int)m->pool_a.used, (int)m->pool_a.capacity,
                  GameFix_ProjectileTeleports());
    {
        int crowd = 0;
        for (int i = 0; i < g_botCount; i++) crowd += g_crowdMs[i];
        game_log_line("battle-ai: t %u peaks projectiles %d/%d tracers %d/%d objects %d/%d events %d/%d full-ticks %d %d %d %d "
                      "crowded %d.%d bot-s", (unsigned)now, (int)g_peak[0], (int)m->pool_a.capacity, (int)g_peak[1],
                      (int)m->pool_c.capacity, (int)g_peak[2], (int)m->objects.capacity, (int)g_peak[3],
                      (int)m->events.capacity, (int)g_fullTicks[0], (int)g_fullTicks[1], (int)g_fullTicks[2],
                      (int)g_fullTicks[3], crowd / 1000, crowd % 1000 / 100);
        if (g_copyN > 0) game_log_line("battle-ai: t %u copies %d, slot commands kept from the humans' cards %d", (unsigned)now,
                                       (int)g_copyN, g_copyFiltered);
    }
}

/* --battle-bots-trace: each bot's state and controls every second (tests). */
static void trace(u32 now)
{
    for (int i = 0; i < g_botCount; i++) {
        Bot *b = &g_bots[i];
        Entity *e = b->e;
        UnitExt *u = e->ext.unit;
        RigidBody *body = e->body;
        const Vec3 *v = &body->dyn.velocity;
        game_log_line("battle-ai: trace t %u bot %d %s pos %.0f %.0f %.0f speed %.1f hp %d thr %.2f/%.2f thrust %.2f "
                      "steer %.2f pitch %.2f flags %08x route %d/%d at %.0f %.0f %.0f target %d",
                      (unsigned)now, i, k_states[b->state], body->xform.pos.x, body->xform.pos.y, body->xform.pos.z,
                      sq(v->x * v->x + v->y * v->y + v->z * v->z), (int)u->health, u->throttle.value, u->track_throttle,
                      b->kind == 11 ? *(const f32 *)((const u8 *)body + 0x140) : 0.0f, u->steer_input, u->pitch_input,
                      (unsigned)e->state_flags, b->route_i, b->route_n,
                      b->route_i < b->route_n ? b->route[b->route_i][0] : b->goal[0],
                      b->route_i < b->route_n ? b->route[b->route_i][1] : b->goal[1],
                      b->route_i < b->route_n ? b->route[b->route_i][2] : b->goal[2], (int)b->target);
    }
}

static void update(void)
{
    u32 now = g_gameTime;
    if (BattleNav_Bakes() != g_seenBakes) {
        g_seenBakes = BattleNav_Bakes();
        setup(now);
    }
    g_botsArena = g_arenaStarts; /* g_bots is this arena's (the streaks read it) */
    if (g_botCount == 0) return;
    if (g_deathScript <= 0) find_death_script();
    track_kills();
    for (int i = 0; i < g_botCount; i++) think(&g_bots[i], now);
    measure(now);
    if (g_planBot >= 0) { /* the route search under way: a tick's share of it */
        int n = BattleNav_PathWork(PLAN_CASTS, g_planRoute, ROUTE_MAX);
        if (n != -2) plan_end(&g_bots[g_planBot], n, now);
    }
    if (g_trace && (s32)(now - g_nextTrace) >= 0) {
        g_nextTrace = now + 1000;
        trace(now);
    }
    if ((s32)(now - g_nextSummary) >= 0) {
        g_nextSummary = now + SUMMARY_MS;
        summary(now);
    }
}

void BattleAi_StepPhysics(f32 step)
{
    GuestScene_DumpTick(); /* --entity-dump (guest_scene.c) */
    BattleVehicles_Tick(); /* the humans' spawned kinds (log only) */
    MpBalance_Tick();      /* the arena's common health (mp_balance.c) */
    if (BattleAi_Count() > 0 && g_world == &g_levelWorld && g_sceneIsGroup9 != 0 && BattleNav_Ready()) {
        BattleNavRegs saved;
        double t0 = g_prof_on ? BattleNav_Ms() : 0.0;
        unsigned c0 = BattleNav_Casts();
        BattleNav_SaveRegs(&saved);
        update();
        BattleNav_RestoreRegs(&saved);
        if (g_prof_on) { /* profiling runs only: the bots' slow ticks */
            double ms = BattleNav_Ms() - t0;
            if (ms > 0.5) {
                game_log_line("battle-ai: prof t %u bots %.2f ms casts %u search %d", (unsigned)g_gameTime, ms,
                              BattleNav_Casts() - c0, g_planBot);
            }
        }
    }
    if (streaks_on() && g_world == &g_levelWorld && g_sceneIsGroup9 != 0) {
        BattleNavRegs saved;
        double t0 = BattleNav_Ms();
        BattleNav_SaveRegs(&saved);
        streak_tick();
        BattleNav_RestoreRegs(&saved);
        if (g_took) { /* a human took a boss: the whole tick's streak work (log only) */
            g_took = 0;
            game_log_line("battle-ai: boss take tick %.2f ms (the take %.2f ms)", BattleNav_Ms() - t0, g_takeMs);
        }
    }
    World_StepPhysics(step);
    hp_trace(); /* --battle-boss-hp-trace (log only) */
}


/* ---- The bots' own vehicles, with a human in every slot ----
 * A unit of a human's slot can't be borrowed: the arena scripts give that slot's units to the human's choice, and a
 * unit's death script reopens its slot's card. So when all four slots have humans, World_SpawnEntities' wrapper
 * (coop.c) adds copies of the arena's units past its own entities (the nth of each kind in turn, ground, plane,
 * helicopter), without their start scripts. Each copy is taken out of the viewports' lists (value_148 0, as
 * World_UpdateListBViews reads it), keeps its slot as player_index (in range for the game's own arrays) and gets
 * player_index_init -1, so the arena's death script on it scores the attacker's team and the kill as the free-slot
 * bots' kills do, adds nothing to a human's tally (Game_SetValue ignores -1), and asks only commands this wrapper
 * answers: 0x42 (67 - 1, its card) is kept from the game, and the slot -1 poll reads no choice. */
int BattleAi_CopySources(const GameWorld *w, s32 count, const EntityDesc **out)
{
    const EntityDesc **descs = WORLD_ENTITY_DESCS(w);
    int need = BattleAi_Count(), n = 0;
    g_copyFirst = g_copyN = 0;
    g_copyFiltered = 0;
    if (w != &g_levelWorld || g_sceneIsGroup9 == 0 || humans() < 4 || descs == NULL) return 0;
    if (need > bot_room()) need = bot_room();
    for (int i = 0; i < need; i++) {
        int t = BattleVehicles_Types(), want = BattleVehicles_BotWant(i), nth = t == 0 ? i / 3 : t == 1 ? i / 2 : i, seen = 0;
        const EntityDesc *pick = NULL;
        for (int pass = 0; pass < (t != 0 ? 3 : 2) && pick == NULL; pass++) { /* as setup's passes */
            seen = 0;
            for (s32 k = 0; k < count; k++) {
                const EntityDesc *d = descs[k];
                if (d == NULL || d->kind < 10 || d->kind > 12 || (pass == 0 && d->kind != want)) continue;
                if (pass == 1 && !BattleVehicles_KindAllowed(d->kind)) continue;
                if (seen++ == nth) {
                    pick = d;
                    break;
                }
            }
        }
        if (pick != NULL) out[n++] = pick;
    }
    return n;
}

void BattleAi_CopiesSpawned(GameWorld *w, s32 first, int n)
{
    int ok = 0;
    for (int c = 0; c < n; c++) {
        Entity *e = w->entities[first + c];
        if (!is_unit(e)) continue;
        e->ext.b->value_148 = 0;
        e->ext.unit->player_index_init = -1;
        Entity_HaltById(first + c + 1);
        ok++;
    }
    g_copyFirst = first;
    g_copyN = n;
    game_log_line("battle-ai: copies %d (entities %d..%d, %d units) for 4 humans", n, (int)first + 1, (int)(first + n), ok);
}

s32 BattleAi_FrontEndCommand(s32 cmd)
{
    int handled = 0;
    s32 music = MusicModes_FrontEndCommand(cmd, &handled); /* the music option's non-stop choices (music_modes.c) */
    if (handled) return music;
    if (g_copyN > 0 && g_world == &g_levelWorld && is_copy(g_currentEntityId)) {
        if (cmd >= 0x42 && cmd <= 0x46) { /* a slot's card: a copy has none */
            g_copyFiltered++;
            return 1;
        }
        if (cmd >= -1 && cmd <= 3) return -1; /* a slot's choice: none for a copy */
    }
    if (cmd >= 0 && cmd <= 3) return BattleVehicles_SlotCommand(cmd); /* Vehicle types; the pick logged */
    return FrontEnd_Command(cmd);
}

/* ---- The match setup screen's added rows ----
 * The screen's script adds four buttons (y 90..270, 60 apart) with a label and a slide-in each, then waits in
 * Menu_WaitChoice(MENU_FLAG_MATCH_SETUP | MENU_FLAG_OVERLAY, 4); Menu_DrawMatchSetup draws their four selectors at fixed
 * places (right edge 600, y 133..313, 60 apart). The first wait adds rows by copying the fourth button, its label (text
 * 420) and their slide-ins lower: "Computer opponents" (button 4), "Boss streaks" (5) and "Vehicle types" (6,
 * battle_vehicles.c). Menu_DrawOptionSelector with button n lets Menu_HandleInput change a value with left and right;
 * choosing any row starts the match, as in the game.
 * Seven rows at the game's 60 would end below the 480-line screen, so with Vehicle types every row is ROW_PITCH (50)
 * apart, from the first row's place to the old sixth's (buttons 90..390, selectors 133..433, all right-aligned to 600):
 * the game's four buttons and labels (and their slide-ins) move up, and its four selectors are drawn here at the same
 * pitch (match_setup_selectors: Menu_DrawMatchSetup with the pitch as a parameter), each value 6 higher than the game's
 * so it sits between its own label's foot and the next label's top. The Ok and Back prompt (the menu's two figures and
 * their words, Menu_DrawActorPrompt: x about 474..591, y 393..437) would lie under the sixth and seventh values, so on
 * this screen it moves to the top-left corner, the band above the title's rule (y 52) that nothing else uses, where no
 * row's label or value can reach it in any language (BattleAi_DrawActorPrompt).
 * --battle-vehicle-ui 0 (tests only) keeps live's screen: six rows 60 apart, the game's selectors, the icons in place. */
#define ROW_PITCH_GAME 60.0f
#define ROW_PITCH 50.0f
#define SEL_X 600.0f
#define SEL_Y0 133.0f       /* the game's first selector */
#define SEL_Y0_SEVEN 127.0f /* with seven rows: each value between its label's foot and the next label's top */
#define SEL_SCALE 0.7f
static OverlayText g_rowText, g_rowText2, g_rowText3;
static int g_menuShown, g_menuShownSet; /* the row's value: the saved choice, at most the room beside the humans */
static int g_rowTextOn, g_rowText2On, g_rowText3On;
static int g_streakShown, g_streakShownSet; /* the sixth row's value: 0 off, 1 on */
static int g_setupRows;                     /* 7 with Vehicle types, 6 as live; 0 before the first wait */
static f32 g_pitch = ROW_PITCH_GAME;
static unsigned char g_animMoved[OVERLAY_ANIM_MAX];
static const char *g_streakValues[2];
static int g_iconsLogged; /* the Ok/Back move logged for this screen entry */
static int g_labelLogged; /* the sixth row's label place logged for this screen entry (where its text can be) */
static f32 g_selY0 = 133.0f; /* the selectors' first y: the game's 133, or 127 with seven rows (between the labels) */

static s32 copy_anim(s32 a, f32 dy)
{
    s32 n = g_overlayAnimCount;
    if (a < 0 || a >= OVERLAY_ANIM_MAX || n >= OVERLAY_ANIM_MAX) return OVERLAY_NO_ANIM;
    g_overlayAnims[n] = g_overlayAnims[a];
    g_overlayAnims[n].y += dy;
    g_overlayAnims[n].start_y += dy;
    g_overlayAnimCount = n + 1;
    return n;
}

/* An element's slide-in moved with it (once: an animation may be shared). */
static void move_anim(s32 a, f32 dx, f32 dy)
{
    if (a < 0 || a >= OVERLAY_ANIM_MAX || g_animMoved[a]) return;
    g_animMoved[a] = 1;
    g_overlayAnims[a].x += dx, g_overlayAnims[a].start_x += dx;
    g_overlayAnims[a].y += dy, g_overlayAnims[a].start_y += dy;
}

/* Button 3 copied as button `row`, dy lower; the fourth row's label likewise into *text (0: none). */
static int copy_row(int row, f32 dy, OverlayText *text)
{
    OverlayButton *b = &g_overlayButtons[row];
    *b = g_overlayButtons[3];
    b->y += dy;
    b->anim = copy_anim(g_overlayButtons[3].anim, dy);
    for (s32 i = 0; i < g_overlayTextCount; i++) {
        if (g_overlayTexts[i].text_id == 420) { /* the fourth row's label */
            *text = g_overlayTexts[i];
            text->y += dy;
            text->anim = copy_anim(g_overlayTexts[i].anim, dy);
            return 1;
        }
    }
    return 0;
}

static f32 text_width(const char *text, f32 scale)
{
    if (text == NULL) return 0.0f;
    Font_Select(g_overlayFont, scale, 0.0f, 0.0f);
    return Font_GetTextWidth(text);
}

static void streak_values_set(void)
{
    g_streakValues[0] = g_textStrings[419] != NULL ? g_textStrings[419] : "Off"; /* the game's own (Active Environment's) */
    g_streakValues[1] = g_textStrings[418] != NULL ? g_textStrings[418] : "On";
}

static int near2(f32 a, f32 b) { return a - b < 2.0f && b - a < 2.0f; }

static void add_row(void)
{
    OverlayText *label[4] = {NULL, NULL, NULL, NULL};
    memset(g_animMoved, 0, sizeof g_animMoved);
    if (!BattleVehicles_Ui()) { /* live's screen */
        g_pitch = ROW_PITCH_GAME, g_selY0 = SEL_Y0;
        g_rowTextOn = copy_row(4, ROW_PITCH_GAME, &g_rowText);
        g_rowText2On = copy_row(5, 2.0f * ROW_PITCH_GAME, &g_rowText2);
        g_rowText3On = 0;
        g_overlayButtonCount = g_setupRows = 6;
        return;
    }
    g_pitch = ROW_PITCH, g_selY0 = SEL_Y0_SEVEN;
    for (s32 i = 0; i < g_overlayTextCount; i++) /* the four labels: text 420's column, 60 apart */
        if (g_overlayTexts[i].text_id == 420) label[3] = &g_overlayTexts[i];
    for (s32 i = 0; label[3] != NULL && i < g_overlayTextCount; i++) {
        OverlayText *t = &g_overlayTexts[i];
        for (int k = 0; k < 3; k++) {
            if (t != label[3] && t->text_id >= 0 && near2(t->x, label[3]->x) &&
                near2(t->y, label[3]->y - ROW_PITCH_GAME * (f32)(3 - k)))
                label[k] = t;
        }
    }
    for (int k = 1; k < 4; k++) {
        f32 dy = (ROW_PITCH - ROW_PITCH_GAME) * (f32)k;
        g_overlayButtons[k].y += dy;
        move_anim(g_overlayButtons[k].anim, 0.0f, dy);
        if (label[k] != NULL) label[k]->y += dy, move_anim(label[k]->anim, 0.0f, dy);
    }
    g_rowTextOn = copy_row(4, ROW_PITCH, &g_rowText);
    g_rowText2On = copy_row(5, 2.0f * ROW_PITCH, &g_rowText2);
    g_rowText3On = copy_row(6, 3.0f * ROW_PITCH, &g_rowText3);
    g_overlayButtonCount = g_setupRows = 7;
    g_iconsLogged = 0;
    g_labelLogged = 0;
    game_log_line("battle-ai: setup rows 7, %.0f apart (labels found %d%d%d%d)", ROW_PITCH, label[0] != NULL,
                  label[1] != NULL, label[2] != NULL, label[3] != NULL);
}

s32 BattleAi_WaitChoice(u32 flags, s32 count, s32 *cursor)
{
    if ((flags & MENU_FLAG_MATCH_SETUP) != 0 && count == 4) {
        if (g_overlayButtonCount == 4) add_row();
        if (g_setupRows != 0 && g_overlayButtonCount == g_setupRows) count = g_setupRows;
    }
    return Menu_WaitChoice(flags, count, cursor);
}

/* Menu_DrawMatchSetup's backdrop and four selectors (its own values), pitch apart from y 133. */
static void match_setup_selectors(f32 pitch)
{
    const char *labels[22];
    char text[22][16];
    s32 index, count, value;
    Menu_DrawGradient(0xffb9bcdcu, 0xff1031c9u, 0xff04192eu, 150.0f);
    index = 1;
    while (index < 9 && (g_progressMask & (1u << (index - 1))) != 0u) {
        labels[index - 1] = g_textStrings[g_menuItems[index].text_id];
        index++;
    }
    count = index - 1;
    MenuPointer_DrawOptionSelector(&g_matchLevelChoice, count, labels, 0, SEL_X, g_selY0, SEL_SCALE);
    labels[0] = g_textStrings[414], labels[1] = g_textStrings[415], labels[2] = g_textStrings[416];
    MenuPointer_DrawOptionSelector(&g_teamGame, 3, labels, 1, SEL_X, g_selY0 + pitch, SEL_SCALE);
    labels[0] = g_textStrings[419], labels[1] = g_textStrings[418];
    MenuPointer_DrawOptionSelector(&g_matchOptionChoice, 2, labels, 2, SEL_X, g_selY0 + 2.0f * pitch, SEL_SCALE);
    snprintf(text[0], sizeof text[0], "   ---   ");
    if (g_teamGame == 1) {
        for (index = 1; index < 5; index++) snprintf(text[index], sizeof text[index], g_strIntFmt, 30 * index);
        for (value = 180; index < 22; index++, value += 60) snprintf(text[index], sizeof text[index], g_strIntFmt, value);
    } else {
        for (index = 1; index <= 10; index++) snprintf(text[index], sizeof text[index], g_strIntFmt, index);
        for (value = 15; index <= 14; index++, value += 5) snprintf(text[index], sizeof text[index], g_strIntFmt, value);
        for (value = 40; index <= 21; index++, value += 10) snprintf(text[index], sizeof text[index], g_strIntFmt, value);
    }
    for (index = 0; index < 22; index++) labels[index] = text[index];
    MenuPointer_DrawOptionSelector(&g_matchLimitChoice, 22, labels, 3, SEL_X, g_selY0 + 3.0f * pitch, SEL_SCALE);
}

/* An added row's label, sliding in as the fourth row's does. */
static void draw_label(const OverlayText *t, int on, const char *label)
{
    if (on) {
        f32 x = t->x, y = t->y, depth = t->param_a, scale = t->param_b;
        u32 angle = t->value_20, done = 1;
        if (OverlayAnim_Step(t->anim, &x, &y, &depth, &scale, &angle, &done, Font_GetTextWidth(label))) {
            Menu_DrawShadowText(label, (s32)angle, t->flags, t->color, t->color_b, (s32)done, scale, x, t->y, depth);
            if (t == &g_rowText2 && done && !g_labelLogged) { /* log only: where the row's label is, once settled */
                g_labelLogged = 1;
                game_log_line("battle-ai: setup row 6 label \"%s\" x %.1f y %.1f scale %.3f width %.1f align %x pitch %.0f", label, x,
                              t->y, scale, Font_GetTextWidth(label), (unsigned)t->flags, g_pitch);
            }
        }
    }
}

/* The sixth row, "Boss streak": its label (as the fifth's), its Off/On selector (button 5), the setting saved. */
static void draw_streak_row(void)
{
    static const char *const k_labels[4] = {"Boss streak", "Boss : victoires de suite", "Boss-Serie", "Racha de jefe"};
    draw_label(&g_rowText2, g_rowText2On, k_labels[lang()]);
    if (g_streakShown != g_streakShownSet) g_streakMenu = g_streakShown != 0; /* left or right since the last draw */
    g_streakShown = g_streakShownSet = g_streakMenu;
    streak_values_set();
    MenuPointer_DrawOptionSelector(&g_streakShown, 2, g_streakValues, 5, SEL_X, g_selY0 + 5.0f * g_pitch, SEL_SCALE);
    if (g_streakShown != g_streakShownSet) g_streakMenu = g_streakShown != 0, g_streakShownSet = g_streakShown;
    if (g_streakMenu != g_streakSaved) {
        g_streakSaved = g_streakMenu;
        port_setting_set_int("game.battle_boss_streaks", g_streakMenu);
        game_log_line("battle-ai: menu boss streak %s", g_streakMenu ? "on" : "off");
    }
}

/* The seventh row, "Vehicle types" (battle_vehicles.c): its label and its All / Aircraft only / Ground only selector. */
static void draw_types_row(void)
{
    draw_label(&g_rowText3, g_rowText3On, BattleVehicles_MenuLabel());
    BattleVehicles_MenuRow(6, SEL_X, g_selY0 + 6.0f * g_pitch);
}

void BattleAi_DrawMatchSetup(void)
{
    /* the label in each of the disc's languages (LANGUAGE_ENGLISH, _FRENCH, _GERMAN, _SPANISH) */
    static const char *const k_labels[4] = {"Computer opponents", "Adversaires ordinateur", "Computergegner",
                                            "Rivales de la consola"};
    static const char *const k_values[BOT_MAX + 1] = {"Off", "1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11", "12",
                                                       "13", "14", "15"};
    /* shown under the row while a count above CLASSIC_MAX is chosen: those run below the 150 fps target */
    static const char *const k_slow[4] = {"Above 4: below the 144 fps target", "Plus de 4 : sous l'objectif de 144 i/s",
                                          "Mehr als 4: unter dem Ziel von 144 fps", "M\xE1s de 4: por debajo del objetivo de 144 fps"};
    const char *k_label = k_labels[g_language >= 0 && g_language < 4 ? g_language : 0];
    const char *k_note = k_slow[g_language >= 0 && g_language < 4 ? g_language : 0];
    const char *labels[BOT_MAX + 1];
    int room, seven = g_setupRows == 7 && g_overlayButtonCount == 7;
    if (seven) match_setup_selectors(g_pitch);
    else Menu_DrawMatchSetup();
    if (g_setupRows == 0 || g_overlayButtonCount != g_setupRows) return;
    (void)BattleAi_Count();
    room = bot_room();
    if (g_menuShown != g_menuShownSet) g_menuBots = clamp_bots(g_menuShown); /* left or right since the last draw */
    g_menuShown = g_menuShownSet = g_menuBots < room ? g_menuBots : room;
    if (g_rowTextOn) {
        f32 x = g_rowText.x, y = g_rowText.y, depth = g_rowText.param_a, scale = g_rowText.param_b;
        u32 angle = g_rowText.value_20, done = 1;
        if (OverlayAnim_Step(g_rowText.anim, &x, &y, &depth, &scale, &angle, &done, Font_GetTextWidth(k_label))) {
            Menu_DrawShadowText(k_label, (s32)angle, g_rowText.flags, g_rowText.color, g_rowText.color_b, (s32)done, scale,
                                x, g_rowText.y, depth); /* the pen's y is the text's own, as Menu_DrawOverlay's */
            if (g_menuShown > CLASSIC_MAX) { /* above the next row (live 60 lower: 0.6 at +34; here 50: 0.5 at +28) */
                Menu_DrawShadowText(k_note, (s32)angle, g_rowText.flags, g_rowText.color, g_rowText.color_b, (s32)done,
                                    scale * (seven ? 0.5f : 0.6f), x, g_rowText.y + (seven ? 28.0f : 34.0f), depth);
            }
        }
    }
    for (int i = 0; i <= BOT_MAX; i++) labels[i] = k_values[i];
    if (g_textStrings[419] != NULL) labels[0] = g_textStrings[419]; /* the game's own "Off" (Active Environment's) */
    MenuPointer_DrawOptionSelector(&g_menuShown, room + 1, labels, 4, SEL_X, g_selY0 + 4.0f * g_pitch, SEL_SCALE);
    if (g_menuShown != g_menuShownSet) g_menuBots = clamp_bots(g_menuShown), g_menuShownSet = g_menuShown;
    if (g_menuBots != g_menuSaved) {
        g_menuSaved = g_menuBots;
        port_setting_set_int("game.battle_bots", g_menuBots);
        game_log_line("battle-ai: menu computer opponents %d%s", g_menuBots,
                      g_menuBots > CLASSIC_MAX ? " (above 4: below the 150 fps target)" : "");
    }
    draw_streak_row();
    if (seven) draw_types_row();
}

/* The Ok and Back prompt's move on the seven-row screen: to the top-left corner, above the title's rule (y 52 to 54)
 * and left of the title, a band no row's label or value reaches whatever the language. The game's prompt ("Ok"
 * right-aligned at 495, "Back" from 552, both at 420; the figures' ink y 394..437) moves so that its left edge is at
 * PROMPT_LEFT and its ink at y 4..47. */
#define PROMPT_LEFT 20.0f
#define PROMPT_DY (-390.0f)
static void prompt_offset(f32 *dx, f32 *dy, f32 *x0, f32 *x1)
{
    const char *back = (g_menuFlags & 0x40000100u) != 0 ? g_textStrings[505] : g_textStrings[3];
    *x0 = 495.0f - text_width(g_textStrings[4], 0.5f);
    *x1 = 552.0f + text_width(back, 0.5f);
    *dx = PROMPT_LEFT - *x0;
    *dy = PROMPT_DY;
}

/* Wraps Menu_DrawActorPrompt (8c02aa20). On the seven-row match setup screen the figures are drawn with the menu's
 * figure position moved and their words drawn here, moved alike (the game draws them at fixed places); everywhere
 * else, and with --battle-vehicle-ui 0, the game's own. */
void BattleAi_DrawActorPrompt(s32 show_text, f32 rate)
{
    u8 *cursor = (u8 *)&g_overlayButtonCursor;
    u32 flags = g_menuFlags;
    int show_b, show_a;
    f32 dx, dy, x0, x1;
    s32 ox = g_menuActors.x, oy = g_menuActors.y;
    if (show_text == 0 || g_setupRows != 7 || g_overlayButtonCount != 7 || (flags & MENU_FLAG_MATCH_SETUP) == 0) {
        Menu_DrawActorPrompt(show_text, rate);
        return;
    }
    prompt_offset(&dx, &dy, &x0, &x1);
    /* as Menu_DrawActorPrompt decides them, before it clears the cursor words */
    show_b = g_menuActors.body_b != NULL && *(s32 *)(cursor + 0x10) == 0;
    show_a = g_menuActors.body_b != NULL && g_menuActors.body_a != NULL && *(s32 *)(cursor + 0x0c) == 0 &&
             (*(s32 *)(cursor + 0x10) != 0 || (flags & 0x10000u) != 0 || (flags & 0x102400u) == 0);
    g_menuActors.x = ox + (s32)dx, g_menuActors.y = oy + (s32)dy;
    Menu_DrawActorPrompt(0, rate);
    g_menuActors.x = ox, g_menuActors.y = oy;
    if (show_b) {
        if ((flags & 0x40000100u) != 0)
            Menu_DrawShadowText(g_textStrings[505], 0, 0u, TEXTBOX_COLOR_DEFAULT, TEXTBOX_COLOR_SHADOW, 1, 0.5f, 552.0f + dx,
                                420.0f + dy, 0.99009997f);
        else
            Menu_DrawShadowText(g_textStrings[3], 0, 0u, TEXTBOX_COLOR_DEFAULT, TEXTBOX_COLOR_SHADOW, 1, 0.5f, 552.0f + dx,
                                420.0f + dy, 0.099999994f);
    }
    if (show_a)
        Menu_DrawShadowText(g_textStrings[4], 0, 4u, TEXTBOX_COLOR_DEFAULT, TEXTBOX_COLOR_SHADOW, 1, 0.5f, 495.0f + dx, 420.0f + dy,
                            0.99009997f);
    if (!g_iconsLogged) {
        g_iconsLogged = 1;
        game_log_line("battle-ai: setup Ok/Back x %.0f..%.0f moved by %.0f, %.0f (top left, above the title's rule)", x0, x1,
                      dx, dy);
    }
}


/* ---- Boss streak on screen: the card's rows and first boss, the HUD's pips and the bosses' names ---- */

/* The streaks run in this battle arena (set up by the tick). */
static int streaks_here(void)
{
    return streaks_on() && g_skLive && g_skArena == g_arenaStarts && g_world == &g_levelWorld && g_sceneIsGroup9 != 0;
}

/* The card's rows with boss streak on, in order (planes, helicopters, ground): battle_vehicles.c's table. */
#define row_of BattleVehicles_RowOf

/* One press on player's card, once a game tick. Left and right walk the rows one after another in the order drawn
 * (planes, helicopters, ground, then planes again), the choices Vehicle types allows. (Before 2026-11-12 they wrapped
 * inside the row, so a player in a plane never reached the other rows by left and right: the user's "stuck with planes
 * only".) Up and down go to the next row with an allowed choice, its first one. */
static void card_move(int player, u32 pressed)
{
    PlayerSetup *setup = &g_playerSetups[player];
    int row = row_of(setup->choice);
    if ((pressed & (CARD_UP | CARD_DOWN)) != 0) {
        s32 start = -1;
        for (int t = 0; t < CARD_ROWS && start < 0; t++) {
            row = (row + ((pressed & CARD_UP) != 0 ? CARD_ROWS - 1 : 1)) % CARD_ROWS;
            start = BattleVehicles_RowStart(row);
        }
        if (start < 0) return;
        setup->choice = start;
    } else {
        setup->choice = BattleVehicles_CardStep(setup->choice, (pressed & CARD_LEFT) != 0 ? -1 : 1);
    }
    Menu_PlayCachedSound(0);
}

/* The next boss the player's streak reaches. */
static int next_rung(int kills)
{
    for (int r = 0; r < RUNGS; r++) {
        if (k_rungAt(r) > kills) return r;
    }
    return RUNGS - 1;
}

/* Wraps Hud_DrawPlayerCard (8c02f48c), a battle player's card while it has no vehicle (Game_DrawViewports draws it):
 * with boss streak on, the rows (the header says how they move) and the first boss by name; the game's card draws and
 * takes the confirm. Else only the game's card. */
void BattleAi_DrawPlayerCard(s32 player)
{
    static const char *const k_card[4] = {"Kill streak %d: %s", "%d de suite : %s", "Serie %d: %s", "Racha %d: %s"};
    Viewport *vp;
    PlayerSetup *setup;
    InputMap *in;
    u32 was;
    int real, row, r;
    f32 cx, top;
    char line[48];
    if (player < 0 || player >= 4 || !streaks_here()) {
        BattleVehicles_DrawCard(player); /* the game's card, Vehicle types and its hint */
        return;
    }
    vp = &g_viewports[player];
    setup = &g_playerSetups[player];
    in = vp->input_map;
    was = in->pressed;
    real = g_cardTick[player] != g_tickNo; /* the tick's own draw, not an in-between frame's */
    if (real) {
        g_cardTick[player] = g_tickNo;
        BattleVehicles_Snap(player, "card"); /* Vehicle types (nothing at All) */
        if ((was & CARD_OK) == 0 && (was & (CARD_LEFT | CARD_RIGHT | CARD_UP | CARD_DOWN)) != 0) card_move(player, was);
    }
    in->pressed = was & ~(CARD_LEFT | CARD_RIGHT); /* the game's card moves nothing: the rows do */
    Hud_DrawPlayerCard(player);
    in->pressed = was;
    row = row_of(setup->choice);
    if (real && (was & CARD_OK) != 0 && setup->value_14 != 0) { /* the card closed */
        game_log_line("battle-ai: card slot %d category %d choice %d", (int)player, row, (int)setup->choice);
        return;
    }
    cx = (f32)vp->screen_x + (f32)vp->screen_w * 0.5f, top = (f32)vp->screen_y;
    Menu_DrawShadowText(BattleVehicles_RowName(row), 0, TEXT_ALIGN_CENTER_X, TEXTBOX_COLOR_HIGHLIGHT, TEXTBOX_COLOR_SHADOW, 0,
                        0.6f, cx, top + 10.0f, 0.99899995f);
    snprintf(line, sizeof line, "%d / %d", (int)(setup->choice - BattleVehicles_RowFirst(row)) + 1, BattleVehicles_RowCount(row));
    Menu_DrawShadowText(line, 0, TEXT_ALIGN_CENTER_X, TEXTBOX_COLOR_DEFAULT, TEXTBOX_COLOR_SHADOW, 0, 0.45f, cx,
                        top + 34.0f, 0.99899995f);
    if (BattleVehicles_Ui())
        Menu_DrawShadowText(BattleVehicles_UpDownHint(), 0, TEXT_ALIGN_CENTER_X, TEXTBOX_COLOR_DEFAULT,
                            TEXTBOX_COLOR_SHADOW, 0, 0.4f, cx, top + 54.0f, 0.99899995f);
    r = next_rung(g_sk[player].kills);
    snprintf(line, sizeof line, k_card[lang()], k_rungAt(r), k_rungName[r]);
    Menu_DrawShadowText(line, 0, TEXT_ALIGN_CENTER_X, TEXTBOX_COLOR_HIGHLIGHT, TEXTBOX_COLOR_SHADOW, 0, 0.4f, cx,
                        top + 74.0f, 0.99899995f);
}

/* Each boss but the view's own: its name over it, where the view sees it (projected as Hud_DrawPlayerMarkers does). */
static void draw_boss_names(Viewport *view)
{
    HudRect *hud = VIEWPORT_HUD(view);
    for (int s = 0; s < STREAK_PLAYERS; s++) {
        Entity *e = g_sk[s].boss_id != 0 ? entity_at(g_sk[s].boss_id) : NULL;
        Vec3 p, v;
        ScreenPoint sp;
        if (e == NULL || e == view->followed || !live(e)) continue;
        p = e->body->xform.pos;
        p.y += 60.0f;
        Vec3_Transform(&v, &g_viewTransform, &p);
        if (Camera_ProjectPoint(&sp, &v) == 0) continue;
        if (sp.x < hud->left || sp.x > hud->right || sp.y < hud->top || sp.y > hud->bottom) continue;
        Menu_DrawShadowText(rung_name(g_sk[s].rung), 0, TEXT_ALIGN_CENTER_X | TEXT_ALIGN_BOTTOM,
                            TEXTBOX_COLOR_HIGHLIGHT, TEXTBOX_COLOR_SHADOW, 0, 0.5f, sp.x, sp.y, 0.99899995f);
    }
}

/* Wraps Hud_DrawTimeOrScore (8c028bf8), the last of a view's HUD (Hud_DrawViewport): with boss streak on in a battle,
 * the bosses' names, then under the view's score its player's streak as pips (taller at each boss) and a line:
 * "<boss>: L3+R3" when one can be taken, the boss's name while the player is one, else "<next boss> at N". */
void BattleAi_DrawTimeOrScore(s32 player)
{
    static const char *const k_at[4] = {"%s at %d", "%s : %d de suite", "%s bei %d", "%s: %d seguidas"};
    Viewport *view;
    HudRect *hud;
    const Streak *k;
    char line[48];
    f32 x, y;
    int lit, r, hi;
    Hud_DrawTimeOrScore(player);
    if (player < 0 || player >= 4 || !streaks_here()) return;
    view = &g_viewports[player];
    if ((view->flags & VIEWPORT_IN_USE) == 0u) return;
    draw_boss_names(view);
    hud = VIEWPORT_HUD(view);
    k = &g_sk[player];
    x = hud->right - 18.0f - 6.0f * (f32)STREAK_PIPS, y = hud->top + 26.0f;
    lit = k->kills < STREAK_PIPS ? k->kills : STREAK_PIPS;
    for (int i = 0; i < STREAK_PIPS; i++) {
        u32 c = i < lit ? TEXTBOX_COLOR_HIGHLIGHT : 0xff404040u;
        int at = i + 1 - MPB_STREAK_FIRST; /* taller at each rung's kills */
        f32 x0 = x + 6.0f * (f32)i, y0 = (at >= 0 && at % MPB_STREAK_STEP == 0) ? y : y + 2.0f;
        Draw_GouraudRect(c, c, c, c, x0, y0, x0 + 4.0f, y + 8.0f, 0.9985f);
    }
    r = rung_for(k), hi = 1;
    if (r >= 0) snprintf(line, sizeof line, "%s: %s", k_rungName[r], PadButtons_BossComboName());
    else if (k->rung >= 0) snprintf(line, sizeof line, "%s", k_rungName[k->rung]);
    else r = next_rung(k->kills), hi = 0, snprintf(line, sizeof line, k_at[lang()], k_rungName[r], k_rungAt(r));
    Menu_DrawShadowText(line, 0, TEXT_ALIGN_RIGHT, hi ? TEXTBOX_COLOR_HIGHLIGHT : TEXTBOX_COLOR_DEFAULT,
                        TEXTBOX_COLOR_SHADOW, 0, 0.45f, hud->right - 18.0f, y + 12.0f, 0.99899995f);
}
