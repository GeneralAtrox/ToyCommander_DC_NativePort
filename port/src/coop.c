/* Toy Commander's co-op campaign (docs/IDEA_VAULT.md, "Co-op campaign"; the mission table port/COOP_MISSIONS.md,
 * port/src/coop_missions.h). 2..4 players play a campaign mission together, split screen, started with Y on its
 * briefing. The kit keeps the join screen and who plays (port/base/coop_join.c); this file wires them into the game
 * through game.json "wrap", never through the decompiled C:
 *
 *   Menu_HandleInput (8c031de0)    remembers the mission picked on the level select; on the briefing, Y opens the
 *                                  join screen, which then takes every pad's presses until it closes or starts.
 *   Menu_DrawFrontEnd (8c030cf4)   draws "Co-op" beside the Y coin on the briefing, and the join screen over it, in a
 *                                  render of its own on the menus' gradient (join_draw).
 *   World_SpawnEntities (8c0269d2) in a copies or race mission, spawns a copy of the start vehicle per extra player:
 *                                  extra entity ids past the scene's own, sharing the start vehicle's description,
 *                                  set beside it, without its entity script (the mission's script follows player 1's).
 *   Level_Begin (8c026d90)         (and the right stick's mode for the level, right_stick.c) turns on a viewport per extra player (the pad's own, laid out as battle mode does
 *                                  with the saved split direction), gives each its pick or its copy, raises the boss's
 *                                  health by half for each extra player.
 *   Viewport_Update (8c03d4e4)     X (and the switch after a vehicle is lost) moves only to vehicles no other player
 *                                  holds.
 *   Players_UpdateControls (8c01ba36) keeps the copies on one pool of health, fuel and ammo: each tick the copies'
 *                                  changes since the last are summed and every copy gets the result.
 *   Level_RecordResult (8c022e04)  a co-op win leaves the level records, Hall of Fame and progress as they were; the
 *                                  co-op time goes in the port's settings (game.coop_best_G_N_Pp).
 *   TextBox_Draw (8c048658)        at 3 or 4 views waits for the last render, over the views (Coop_ViewClip).
 *   Scene_Finish (8c025bd8)        ends the level's co-op wiring.
 *
 * With no session (co-op off, or Y never pressed) every wrapper calls the game's function and changes nothing, so
 * play, checks and recordings are the game's own. --coop-probe 1 logs each level's player units and other units
 * (what tools/coop_table.py --probe reads) and the menu's screens as they change. --coop-mission G,N (tests, with
 * --start-scene G,N) makes the join screen offer mission G,N's vehicles whatever the level select picked. */
#include "game.h"
#include "platform.h"
#include "game_log.h"
#include "coop_missions.h"
#include "coop.h"
#include "right_stick.h"
#include "battle_ai.h"
#include "battle_vehicles.h"
#include "bonus_levels.h"
#include "menu_pointer.h"

u8 *Coop_LevelBegin(void);
void Coop_MenuHandleInput(void);
void Coop_MenuDrawFrontEnd(void);
void Widescreen_DrawGradient(u32 argb_top, u32 argb_mid, u32 argb_bottom, f32 split_y); /* widescreen.c */
u8 *Coop_SpawnEntities(f32 pass_fr6, f32 pass_fr7, f32 pass_fr8);
void GuestScene_ArenaSpawning(void);
const EntityDesc *GuestScene_BossDesc(int k);
void GuestScene_BossSpawned(int k, s32 id);
Entity *Coop_ViewportUpdate(s32 index);
void Coop_PlayersUpdateControls(void);
u32 Coop_LevelRecordResult(u32 unused_r4, s32 player);
void Coop_SceneFinish(void);

/* The menu's pressed bits (Menu_HandleInput's own tests): OK, BACK, the four directions; Y is action 0x8, which the
 * menu never tests (the preset table at 8c0a5444). */
#define MENU_OK (PAD_UP | PAD_B)
#define MENU_BACK PAD_DOWN
#define MENU_LEFT 0x0440u
#define MENU_RIGHT 0x0880u
#define MENU_Y 0x8u

#define COOP_MAX 4
#define COPY_SPACING 2.5f /* copies stand this many of the vehicle's bounding radii apart, beside it */
#define DESCS_MAX 1024
#define BOSS_COPIES 8 /* guest_scene.c's BOSSES */

static const CoopMission *g_pickedMission; /* the level select's choice, for the join screen */
static s32 g_pickedName;                   /* its name's text line (the level select's own), 0 for none */
static int g_levelRan;                     /* a level began with this session: back on the menu, it ends */

/* The level's co-op wiring, from Level_Begin to Scene_Finish. */
static int g_live;
static const CoopMission *g_mission;
static Entity *g_copies[COOP_MAX]; /* [player]: player 0's is the start vehicle itself */
static int g_copyCount;            /* copies spawned (players - 1, or 0) */
static GameWorld *g_descsWorld;    /* the world whose description table is g_descs */
static s32 g_savedCount;
static const EntityDesc **g_savedDescs;
static const EntityDesc *g_descs[DESCS_MAX];

typedef struct Pool {
    s32 health, fuel;
    WeaponSlot slots[WEAPON_SLOT_COUNT];
} Pool;
static Pool g_pool;

static int coop_probe_on(void)
{
    const char *v = host_arg("--coop-probe");
    return v != NULL && v[0] == '1';
}

static const CoopMission *mission_for(s32 group, s32 number)
{
    for (u32 i = 0; i < sizeof g_coopMissions / sizeof g_coopMissions[0]; i++) {
        if (g_coopMissions[i].group == group && g_coopMissions[i].number == number) {
            return &g_coopMissions[i];
        }
    }
    return NULL;
}

/* The demo discs' bonus levels (bonus_levels.c), by file: each plays in its demo slot, so its group and number are the
 * slot's, but its units are its own. From the co-op probe (--coop-probe 1, live f29a6991, 2026-11-14) on each level,
 * read as the table's missions are (port/COOP_MISSIONS.md, "Bonus levels"). */
typedef struct BonusCoop {
    const char *file;
    CoopMission m;
    u8 own_renders; /* each view its own render from two views on (NOEL2: two views in one render overflow the
                       punch-through list, and the game stops on its error screen) */
} BonusCoop;

static const BonusCoop k_bonusCoop[] = {
    {"NOEL2", {1, 1, COOP_PICK, 3, {10, 12, 11}, 418, {0, 0}}, 1}, /* Christmas: car*, helicopter, plane */
    {"GPSUMMER", {2, 2, COOP_RACE, 1, {10}, 219, {0, 0}}, 0},       /* Summer Grand Prix: car*, 3 rivals */
    {"BEACHBOY", {7, 2, COOP_PICK, 2, {10, 11}, 222, {0, 0}}, 0},   /* Sea trash and sun: car*, plane */
};

static const CoopMission *bonus_mission(const char *file)
{
    for (u32 i = 0; file != NULL && i < sizeof k_bonusCoop / sizeof k_bonusCoop[0]; i++) {
        if (k_bonusCoop[i].file != NULL && strcmp(k_bonusCoop[i].file, file) == 0) return &k_bonusCoop[i].m;
    }
    return NULL;
}

/* --coop-mission G,N: the mission a test's --start-scene plays, for the join screen; NULL without it. */
static const CoopMission *test_mission(void)
{
    const char *v = host_arg("--coop-mission");
    if (v == NULL || v[0] < '1' || v[0] > '9' || v[1] != ',' || v[2] < '1' || v[2] > '9') return NULL;
    return mission_for(v[0] - '0', v[2] - '0');
}

/* The mission briefing: the slot viewer with the Hall of Fame marker and no overlay buttons (the probe's
 * flags 0x18000023, marker 1, buttons 0). */
static int on_briefing(void)
{
    return (g_menuFlags & MENU_FLAG_SLOT_VIEWER) != 0 && g_menuDrawMarkerNode != 0 && g_overlayButtonCount == 0;
}

static int pad_ready(const Viewport *vp)
{
    return vp->pad_status == PAD_STATUS_READY && vp->input_map != NULL;
}

/* ---- The menu: Y on the briefing, the join screen ---- */

static const char *g_names[COOP_VEHICLES_MAX];
static char g_nameText[COOP_VEHICLES_MAX][16];

static void name_vehicles(const CoopMission *m)
{
    static const char *const kinds[3] = {"CAR", "PLANE", "HELICOPTER"};
    for (int i = 0; i < m->vehicle_count; i++) {
        int kind = m->vehicles[i], same = 0, nth = 0;
        const char *k = kind >= 10 && kind <= 12 ? kinds[kind - 10] : "VEHICLE";
        for (int j = 0; j < m->vehicle_count; j++) {
            same += m->vehicles[j] == kind;
            nth += j <= i && m->vehicles[j] == kind;
        }
        if (same > 1) {
            snprintf(g_nameText[i], sizeof g_nameText[i], "%s %d", k, nth);
        } else {
            snprintf(g_nameText[i], sizeof g_nameText[i], "%s", k);
        }
        g_names[i] = g_nameText[i];
    }
}

static u32 page_press(u32 pressed)
{
    u32 b = 0;
    if (pressed & MENU_OK) b |= PORT_PAD_PAGE_OK;
    if (pressed & MENU_BACK) b |= PORT_PAD_PAGE_BACK;
    if (pressed & MENU_LEFT) b |= PORT_PAD_PAGE_LEFT;
    if (pressed & MENU_RIGHT) b |= PORT_PAD_PAGE_RIGHT;
    return b;
}

/* Feeds every pad's presses to the join screen and hides them from the menu; when the session starts, the opener's
 * OK goes to the menu as the briefing's own Ok. */
static void join_input(void)
{
    u32 kept[VIEWPORT_COUNT];
    int started = 0;

    for (int p = 0; p < VIEWPORT_COUNT; p++) {
        Viewport *vp = &g_viewports[p];
        kept[p] = 0;
        if (!pad_ready(vp)) continue;
        kept[p] = vp->input_map->pressed;
        started |= port_coop_join_press(p, page_press(kept[p])) == 1;
        vp->input_map->pressed = 0;
    }
    if (started && g_activeViewport != NULL) {
        g_activeViewport->input_map->pressed = PAD_UP;
    }
    Menu_HandleInput();
    for (int p = 0; p < VIEWPORT_COUNT; p++) {
        if (pad_ready(&g_viewports[p])) g_viewports[p].input_map->pressed = kept[p];
    }
}

static void probe_menu(void)
{
    static u32 last_flags, last_pressed;
    static s32 last_count = -1, last_button = -1, last_group = -1;
    u32 flags = g_menuFlags & ~(MENU_FLAG_SLIDER | MENU_FLAG_OPTION_SELECTED);
    u32 pressed = g_activeViewport != NULL ? g_activeViewport->input_map->pressed : 0u;

    if (flags != last_flags || g_overlayButtonCount != last_count || g_overlaySelectedButton != last_button ||
        g_menuRecordGroup != last_group || (pressed != 0u && pressed != last_pressed)) {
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
}

/* The game's menu input, with battle_vehicles.c's Vehicle types filter around the player select screen's. */
static void menu_input(void)
{
    BattleVehicles_SelectBefore();
    Menu_HandleInput();
    BattleVehicles_SelectAfter();
}

void Coop_MenuHandleInput(void)
{
    Viewport *active = g_activeViewport;

    MenuPointer_Frame();     /* the mouse in the menus: the entries to the kit (menu_pointer.c) */
    BonusLevels_MenuInput(); /* Y on the Kitchen's level select: the bonus set (bonus_levels.c) */
    if (coop_probe_on()) {
        probe_menu();
    }
    if (port_coop_max() < 2) {
        menu_input();
        return;
    }
    if ((g_menuFlags & MENU_FLAG_LEVEL_SELECT) != 0) {
        const CoopMission *test = test_mission();
        g_pickedMission = test != NULL ? test : mission_for(g_menuRecordGroup, g_overlaySelectedButton + 1);
        if (BonusLevels_On() && test == NULL) {
            g_pickedMission = bonus_mission(BonusLevels_EntryFile(g_overlaySelectedButton + 1));
        }
        g_pickedName = 29 + (g_menuRecordGroup - 1) * 8 + g_overlaySelectedButton + 1; /* as the level select names it */
    }
    if (port_coop_players() != 0 && ((g_menuFlags & MENU_FLAG_LEVEL_SELECT) != 0 || (g_levelRan && on_briefing()))) {
        port_coop_end();
        g_levelRan = 0;
    }
    if (port_coop_join_showing()) {
        join_input();
        return;
    }
    if (on_briefing() && active != NULL && pad_ready(active) && (active->input_map->pressed & MENU_Y) != 0 &&
        g_pickedMission != NULL && port_coop_players() == 0) {
        name_vehicles(g_pickedMission);
        port_coop_join_open((int)(active - g_viewports), g_names, g_pickedMission->vehicle_count,
                            g_pickedMission->mode != COOP_PICK);
    }
    menu_input();
}

/* ---- The Y coin ----
 * The briefing shows its X button as a coin (g_menuMarkerNode: a textured face, group 0, and sides coloured by their
 * material, group 1) beside "Hall of Fame". The game has no Y coin, so the Y prompt draws that coin again with a face
 * made here (a green face with an engraved Y, lit from the top left like the X's) and green sides. Nothing is taken
 * from the disc. The face's VRAM is held only while the briefing shows. */
#define YCOIN_SIZE 64
static SpriteTexture g_yFace;
static int g_yFaceLive;
static Material g_ySide;

static f32 seg_dist(f32 px, f32 py, const f32 *s)
{
    f32 dx = s[2] - s[0], dy = s[3] - s[1];
    f32 t = ((px - s[0]) * dx + (py - s[1]) * dy) / (dx * dx + dy * dy);
    f32 qx, qy;
    t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
    qx = s[0] + t * dx - px;
    qy = s[1] + t * dy - py;
    return sh4_fsqrt_rm(qx * qx + qy * qy);
}

/* Distance from the Y's strokes (capsules 2.5 texels round): below 0 inside the engraving. */
static f32 y_dist(f32 x, f32 y)
{
    static const f32 strokes[3][4] = {{20.5f, 6.5f, 32.0f, 31.0f}, {43.0f, 6.5f, 32.0f, 31.0f}, {32.0f, 31.0f, 32.0f, 56.5f}};
    f32 d = 1e9f;
    for (int i = 0; i < 3; i++) {
        f32 s = seg_dist(x, y, strokes[i]);
        if (s < d) d = s;
    }
    return d - 2.5f;
}

/* The face texels, RGB565 in rows: Texture_CreateSurface makes a 64x64 face Kamui's rectangle type (0x900, which s05.h
 * calls KM_TEXTYPE_TWIDDLED), kept as stored. */
static void y_face_texels(u16 *out)
{
    static const f32 face[3] = {24.0f, 204.0f, 53.0f};
    const f32 floor_ = 0.86f, wall = 1.5f, k = 0.55f, hi = 0.85f, grey = 0.15f, e = 0.35f, lx = -0.7071f, ly = -0.7071f;
    const f32 g = (face[0] + face[1] + face[2]) / 3.0f;
    for (u32 y = 0; y < YCOIN_SIZE; y++) {
        for (u32 x = 0; x < YCOIN_SIZE; x++) {
            f32 cx = (f32)x + 0.5f, cy = (f32)y + 0.5f, dd = y_dist(cx, cy), f, n, dot, mix, c[3];
            f32 gx = (y_dist(cx + e, cy) - y_dist(cx - e, cy)) / (2.0f * e);
            f32 gy = (y_dist(cx, cy + e) - y_dist(cx, cy - e)) / (2.0f * e);
            n = sh4_fsqrt_rm(gx * gx + gy * gy);
            dot = (gx * lx + gy * ly) / (n > 0.0f ? n : 1.0f); /* above 0: a wall facing away from the light */
            if (dd < 0.0f) {
                f32 w = 1.0f + dd / wall;
                w = w < 0.0f ? 0.0f : w > 1.0f ? 1.0f : w;
                f = floor_ * (1.0f - k * w * dot);
            } else if (dd < 1.2f) { /* the lip: lit on the lower right, a faint shadow on the upper left */
                f32 w = 1.0f - dd / 1.2f, m = 0.5f - dd;
                m = m < 0.0f ? 0.0f : m > 1.0f ? 1.0f : m;
                f = 1.0f + hi * w * (dot < 0.0f ? -dot : 0.0f) - 0.05f * w * (dot > 0.0f ? dot : 0.0f);
                f = f * (1.0f - m) + floor_ * m;
            } else {
                f = 1.0f;
            }
            mix = dd < 0.5f ? 1.0f : 1.0f - (dd - 0.5f) / 0.7f;
            mix = mix < 0.0f ? 0.0f : mix;
            for (int i = 0; i < 3; i++) {
                f32 base = face[i] + (g - face[i]) * grey * mix;
                f32 v = base * (f < 1.0f ? f : 1.0f) + (255.0f - base) * (f > 1.0f ? f - 1.0f : 0.0f);
                c[i] = v < 0.0f ? 0.0f : v > 255.0f ? 255.0f : v;
            }
            out[y * YCOIN_SIZE + x] =
                (u16)(((u32)c[0] >> 3) << 11 | ((u32)c[1] >> 2) << 5 | ((u32)c[2] >> 3));
        }
    }
}

/* A colour turned to the face's green hue, keeping its saturation and brightness. */
static void to_green(ColorRgbF *c)
{
    f32 mx = c->r > c->g ? (c->r > c->b ? c->r : c->b) : (c->g > c->b ? c->g : c->b);
    f32 mn = c->r < c->g ? (c->r < c->b ? c->r : c->b) : (c->g < c->b ? c->g : c->b);
    f32 ch = mx - mn;
    /* hue 0.36 is 2.16 sixths round: green full, blue 0.16 of the way up from the least */
    c->r = mn;
    c->g = mn + ch;
    c->b = mn + 0.16f * ch;
}

static int y_face_make(void)
{
    static u16 texels[YCOIN_SIZE * YCOIN_SIZE];
    LibImageInfo info;
    if (g_yFaceLive) return 1;
    memset(&info, 0, sizeof info);
    info.width = YCOIN_SIZE;
    info.height = YCOIN_SIZE;
    info.redBits = 5;
    info.greenBits = 6;
    info.blueBits = 5;
    memset(&g_yFace, 0, sizeof g_yFace);
    if (!Texture_CreateSurface(&g_yFace, &info, 0)) {
        port_log("coop: no texture memory for the Y coin\n");
        return 0;
    }
    y_face_texels(texels);
    while (Pvr_TextureQueueBusy() != 0) {
    }
    kmLoadTexture((KMSURFACEDESC *)TEX_SURFACE(&g_yFace), texels);
    g_yFaceLive = 1;
    return 1;
}

static void y_face_free(void)
{
    if (!g_yFaceLive) return;
    Texture_FreeSurface(&g_yFace);
    g_yFaceLive = 0;
}

/* The X coin drawn again at (x, y) with the Y face and green sides; its own face and sides put back after. */
int Coop_DrawYCoin(s32 x, s32 y)
{
    MeshNode *marker = &g_menuMarkerNode.node.node;
    LibAnimCtrl *ctrl = (LibAnimCtrl *)g_menuMarkerNode.ctrl;
    MeshGroup *groups[2] = {NULL, NULL};
    SpriteTexture *face = NULL;
    Material *side = NULL;
    MeshIter it;
    int n = 0;
    if (marker->mesh == NULL || ctrl == NULL || !y_face_make()) return 0;
    MeshIter_Init(&it, marker->mesh);
    if (it.polys_left != 0) {
        do groups[n++] = it.group;
        while (n < 2 && MeshIter_NextGroup(&it, (MeshPolyFn)Menu_NoPolyFn) != 0);
    }
    if (n < 2 || groups[0]->texture == NULL || groups[1]->texture != NULL || groups[1]->material == NULL) return 0;
    face = groups[0]->texture;
    side = groups[1]->material;
    g_ySide = *side;
    to_green(&g_ySide.color0);
    to_green(&g_ySide.color1);
    to_green(&g_ySide.color2);
    groups[0]->texture = &g_yFace;
    groups[1]->material = &g_ySide;
    Menu_SetPerspective(x, y, 100, 90, 4000);
    Vec3_SetAll(&marker->xform.pos, 0.0f);
    Camera_SetOrbit(&marker->xform.pos, 10000, 0x7fff, 0, 40.0f);
    Menu_SetupLight(0x5555);
    MeshNode_DrawShared(marker, LIB_ANIM_POSE_BUF_JOINTS(ctrl->out));
    groups[0]->texture = face;
    groups[1]->material = side;
    return 1;
}

/* The join screen. The briefing is drawn first as before (its scroll, coin and flags move on as they always do), then
 * that render ends in the frame and a new one, keeping the frame, covers all of it with the menus' own gradient and
 * draws the join screen on that, as a screen of its own: the briefing's text, the level select's X / A / B prompts
 * and the vehicle stay hidden whatever list or depth they were drawn at. (A dark rectangle in the same render was an
 * opaque polygon, and every translucent letter of the briefing drew over it.) Laid out as the game's own screens:
 * the title where the briefing has the mission's name, the mission under it, the players' rows as one column (left
 * aligned, centred as a block) and the screen's own prompts along the foot, where the level select has its own. */
static void join_draw(void)
{
    char line[COOP_MAX][48];
    int state[COOP_MAX];
    f32 widest = 0.0f, x;

    Frame_Finish(0);
    g_frameBeginFn();
    port_render_keep_frame();
    Widescreen_DrawGradient(0xffb9bcdcu, 0xff1031c9u, 0xff04192eu, 150.0f); /* Menu_DrawOverlay's colours */
    Menu_DrawShadowText("CO-OP", 0, 1u, TEXTBOX_COLOR_HIGHLIGHT, TEXTBOX_COLOR_SHADOW, 1, 1.2f, 320.0f, 40.0f, 0.999f);
    if (g_pickedName >= 30 && g_pickedName < 0x200 && g_textStrings[g_pickedName] != NULL) {
        Menu_DrawShadowText(g_textStrings[g_pickedName], 0, 1u, TEXTBOX_COLOR_WHITE, TEXTBOX_COLOR_SHADOW, 1, 0.6f,
                            320.0f, 100.0f, 0.999f);
    }
    Font_Select(g_overlayFont, 0.8f, 0.0f, 0.0f);
    for (int p = 0; p < COOP_MAX; p++) {
        f32 w;
        state[p] = port_coop_join_line(p, line[p], sizeof line[p]);
        w = Font_GetTextWidth(line[p]);
        if (w > widest) widest = w;
    }
    x = 320.0f - widest * 0.5f;
    if (x < 40.0f) x = 40.0f;
    for (int p = 0; p < COOP_MAX; p++) {
        Menu_DrawShadowText(line[p], 0, 0u, state[p] == 2 ? TEXTBOX_COLOR_HIGHLIGHT : TEXTBOX_COLOR_WHITE,
                            TEXTBOX_COLOR_SHADOW, 1, 0.8f, x, 165.0f + 45.0f * (f32)p, 0.999f);
    }
    Menu_DrawShadowText("A JOIN, READY     B LEAVE     P1 A: START", 0, 1u, TEXTBOX_COLOR_DEFAULT, TEXTBOX_COLOR_SHADOW,
                        1, 0.6f, 320.0f, 410.0f, 0.999f);
}

void Coop_MenuDrawFrontEnd(void)
{
    int briefing = on_briefing(); /* the draw clears the screen bits it reads */
    int level_select = (g_menuFlags & MENU_FLAG_LEVEL_SELECT) != 0;
    int bonus;
    int player_select = (g_menuFlags & MENU_FLAG_PLAYER_SELECT) != 0 && g_sceneIsGroup9 == 0;

    Menu_DrawFrontEnd();
    bonus = BonusLevels_DrawPrompt(level_select); /* the Y prompt on the Kitchen's level select */
    if (player_select) {
        BattleVehicles_DrawSelect(); /* the vehicle's category and how to change it */
    }
    if (port_coop_join_showing()) {
        join_draw();
    } else if (briefing && g_pickedMission != NULL && port_coop_enabled()) {
        (void)Coop_DrawYCoin(200, 410); /* 40 below the X coin: a coin is taller than a line */
        Menu_DrawShadowText("Co-op", 0, 0u, TEXTBOX_COLOR_DEFAULT, TEXTBOX_COLOR_SHADOW, 1, 0.5f, 260.0f, 460.0f,
                            0.98999995f);
    } else if (!bonus) {
        y_face_free();
    }
}

/* ---- The level ---- */

/* The game clips a view to its rectangle only in battle scenes (Viewport_UpdateCamera, group 9); a co-op level's
 * views get the same clip, and the whole screen back after them for what is drawn over the views.
 * Three or four views do not fit one render's vertex lists (the opaque list overflows and the game stops on its own
 * error screen), so there each view after the first gets its own render, as a battle scene's views do
 * (Game_DrawViewports, group 9): the render before ends (Frame_Finish(0): drawn into the frame, not shown) and the
 * next begins, clipped to its view. The first render keeps the whole screen, so the screen is cleared as the one render
 * of two views clears it. What goes over the views (the text box, which the game draws before them, the fade, the
 * shared world) goes in a last render that keeps the frame (port_render_keep_frame). */
static int g_in_views;        /* between Coop_ViewsBegin and Coop_ViewsDone */
static int g_views_rendered;  /* views drawn this frame, in their own renders */
static int g_textbox_waiting; /* the text box waits for the last render */

static int g_own_renders_at_two; /* the session's level takes a render per view at two views too (k_bonusCoop) */

static int own_renders(void) { return g_live && (g_viewCount >= 3 || (g_viewCount == 2 && g_own_renders_at_two)); }

void Coop_ViewsBegin(void)
{
    g_in_views = g_live;
    g_views_rendered = 0;
}

void Coop_ViewClip(s32 view)
{
    const Viewport *vp;
    if (!g_live || g_viewCount < 2 || view < 0 || view >= VIEWPORT_COUNT) return;
    vp = &g_viewports[view];
    if ((vp->flags & VIEWPORT_IN_USE) == 0) return;
    if (own_renders() && g_in_views) {
        if (g_views_rendered == 1) Pvr_SetClipRect(0, 0, 0x280, 0x1e0); /* the first render: the whole screen */
        if (g_views_rendered > 0) {
            Frame_Finish(0);
            g_frameBeginFn();
        }
        g_views_rendered++;
    }
    Pvr_SetClipRect(vp->screen_x, vp->screen_y, vp->screen_x + vp->screen_w, vp->screen_y + vp->screen_h);
}

/* game.json wrap 8c048658, Game_DrawViewports' first call: at 3+ views the text box is drawn after the views. */
void Coop_TextBoxDraw(void)
{
    if (own_renders() && g_in_views) {
        g_textbox_waiting = 1;
        return;
    }
    TextBox_Draw();
}

void Coop_ViewsDone(void)
{
    if (g_live && g_viewCount >= 2) {
        if (g_views_rendered > 1) {
            Frame_Finish(0);
            g_frameBeginFn();
            port_render_keep_frame();
        }
        Pvr_SetClipRect(0, 0, 0x280, 0x1e0);
    }
    if (g_textbox_waiting) TextBox_Draw();
    g_textbox_waiting = 0;
    g_in_views = 0;
    g_views_rendered = 0;
}

/* A session plays this level: 2+ players, the campaign (not battle mode, a demo or the attract views), and a
 * mission of the table. */
static const CoopMission *session_mission(void)
{
    if (port_coop_players() < 2 || g_gameMode != 0 || g_sceneIsGroup9 != 0 || g_useFirstViewport != 0 ||
        g_world != &g_levelWorld) {
        return NULL;
    }
    if (BonusLevels_Running()) return bonus_mission(BonusLevels_RunningFile());
    return mission_for(g_sceneGroup, g_sceneNumber);
}

static void restore_descs(void)
{
    if (g_descsWorld != NULL) {
        WORLD_ENTITY_COUNT(g_descsWorld) = g_savedCount;
        WORLD_ENTITY_DESCS(g_descsWorld) = g_savedDescs;
        g_descsWorld = NULL;
    }
}

static s32 start_vehicle_id(const CoopMission *m)
{
    return m != NULL ? m->start : 0;
}

/* Sets a copy beside the start vehicle: alternately right and left of it, further out for each pair. */
static void place_copy(Entity *copy, const Entity *original, int nth)
{
    RigidBody *body = copy->body;
    const RigidBody *ob = original->body;
    const BodyShape *shape;
    f32 radius = 150.0f, side;

    if (body == NULL || ob == NULL) return;
    if (ob->model != NULL) {
        shape = (const BodyShape *)((const u8 *)ob->model + ob->model->shape_offset);
        if (shape->radius > 1.0f) radius = shape->radius;
    }
    side = COPY_SPACING * radius * (f32)((nth + 1) / 2) * ((nth & 1) ? 1.0f : -1.0f);
    body->xform.pos.x = ob->xform.pos.x + side * ob->xform.rot.row[0].x;
    body->xform.pos.y = ob->xform.pos.y + side * ob->xform.rot.row[0].y;
    body->xform.pos.z = ob->xform.pos.z + side * ob->xform.rot.row[0].z;
    body->rest_pos = body->xform.pos;
}

/* The copy runs no entity script: the mission's scripts follow player 1's vehicle. */
static void drop_script(Entity *e)
{
    const EntityDesc *desc = e->desc;
    s32 offset = ENTITY_DESC_SCRIPT_VAR(desc);
    u32 source = ENTITY_DESC_SCRIPT_SOURCE(desc);

    if (offset < 0) return;
    if (source == SCRIPT_SOURCE_EXT) {
        *(s32 *)((u8 *)e->ext.base + offset) = 0;
    } else if (source == SCRIPT_SOURCE_VARS) {
        *(s32 *)(e->vars + offset) = 0;
    }
}

u8 *Coop_SpawnEntities(f32 pass_fr6, f32 pass_fr7, f32 pass_fr8)
{
    GameWorld *world = g_world;
    const CoopMission *m;
    s32 count, start;
    u8 *next;
    int copies = 0, battle = 0;
    const EntityDesc *extra[16];
    s32 boss_id[BOSS_COPIES] = {0};

    restore_descs(); /* a reload of the same scene spawns from its own table again */
    GuestScene_ArenaSpawning(); /* --guest-scene (guest_scene.c): a second mission's resources */
    g_copyCount = 0;
    m = session_mission();
    start = start_vehicle_id(m);
    count = WORLD_ENTITY_COUNT(world);
    if (m != NULL && m->mode != COOP_PICK && start > 0 && start <= count &&
        count + port_coop_players() - 1 <= DESCS_MAX) {
        copies = port_coop_players() - 1;
        for (s32 i = 0; i < count; i++) {
            g_descs[i] = WORLD_ENTITY_DESCS(world)[i];
        }
        for (int c = 0; c < copies; c++) {
            g_descs[count + c] = g_descs[start - 1];
        }
        g_descsWorld = world;
        g_savedCount = count;
        g_savedDescs = WORLD_ENTITY_DESCS(world);
        WORLD_ENTITY_DESCS(world) = g_descs;
        WORLD_ENTITY_COUNT(world) = count + copies;
    } else if ((battle = BattleAi_CopySources(world, count, extra)) > 0 && count + battle <= DESCS_MAX) {
        /* battle with a human in every slot: the bots' own vehicles (battle_ai.c) */
        for (s32 i = 0; i < count; i++) {
            g_descs[i] = WORLD_ENTITY_DESCS(world)[i];
        }
        for (int c = 0; c < battle; c++) {
            g_descs[count + c] = extra[c];
        }
        g_descsWorld = world;
        g_savedCount = count;
        g_savedDescs = WORLD_ENTITY_DESCS(world);
        WORLD_ENTITY_DESCS(world) = g_descs;
        WORLD_ENTITY_COUNT(world) = count + battle;
    } else {
        battle = 0;
    }
    for (int k = 0; k < BOSS_COPIES; k++) { /* Boss streak's copies, or --guest-scene NAME,ENT's (guest_scene.c), last */
        const EntityDesc *boss = GuestScene_BossDesc(k);
        s32 n = WORLD_ENTITY_COUNT(world);
        if (boss != NULL && n + 1 <= DESCS_MAX) {
            if (g_descsWorld == NULL) {
                for (s32 i = 0; i < n; i++) g_descs[i] = WORLD_ENTITY_DESCS(world)[i];
                g_descsWorld = world;
                g_savedCount = n;
                g_savedDescs = WORLD_ENTITY_DESCS(world);
                WORLD_ENTITY_DESCS(world) = g_descs;
            }
            g_descs[n] = boss;
            WORLD_ENTITY_COUNT(world) = n + 1;
            boss_id[k] = n + 1;
        }
    }
    next = World_SpawnEntities(pass_fr6, pass_fr7, pass_fr8);
    for (int k = 0; k < BOSS_COPIES; k++) {
        if (boss_id[k] > 0) GuestScene_BossSpawned(k, boss_id[k]);
    }
    if (battle > 0) {
        for (int c = 0; c < battle; c++) drop_script(world->entities[count + c]);
        BattleAi_CopiesSpawned(world, count, battle);
    }
    if (copies > 0) {
        Entity *original = world->entities[start - 1];
        g_copies[0] = original;
        for (int c = 0; c < copies; c++) {
            Entity *copy = world->entities[count + c];
            place_copy(copy, original, c + 1);
            drop_script(copy);
            g_copies[c + 1] = copy;
        }
        g_copyCount = copies;
    }
    {   /* --scene-memlog: what a scene leaves free (a probe for loading a second scene's boss into a battle) */
        static int s_memlog = -1;
        if (s_memlog < 0) s_memlog = host_arg("--scene-memlog") != NULL;
        if (s_memlog) {
            const WorldMemory *wm = &world->mem;
            game_log_line("scene-mem: resource buffer level %u free %u, entity buffer free %u of %u, video memory used %u",
                          (unsigned)(g_resBufCur - (u8 *)wm->scene_data), (unsigned)(g_resBufEnd - g_resBufCur),
                          (unsigned)(wm->buffer_d8 + wm->buffer_d8_size - wm->buffer_d8_cur), (unsigned)wm->buffer_d8_size,
                          (unsigned)g_textureMemUsed);
        }
    }
    return next;
}

static int unit_index(const Viewport *vp, const Entity *e)
{
    for (s32 i = 0; i < vp->unit_count; i++) {
        if (vp->units[i] == e) return i;
    }
    return -1;
}

/* Makes viewport vpi follow target, through the game's own switch (Viewport_Update) with every other unit of the
 * list hidden for the call, and the target shown (a start vehicle the script unlocks later, as in 8,1, is followed
 * from the start as the game follows player 1's). */
static void follow(int vpi, Entity *target)
{
    Viewport *vp = &g_viewports[vpi];
    u32 kept[sizeof vp->units / sizeof vp->units[0]];

    if (target == NULL || vp->followed == target) return;
    for (s32 i = 0; i < vp->unit_count; i++) {
        UnitExt *u = ENTITY_UNIT(vp->units[i]);
        kept[i] = u->value_150;
        u->value_150 = vp->units[i] == target ? (kept[i] != 0 ? kept[i] : 1u) : 0u;
    }
    (void)Viewport_Update(vpi);
    for (s32 i = 0; i < vp->unit_count; i++) {
        ENTITY_UNIT(vp->units[i])->value_150 = kept[i];
    }
}

static void pool_take(const Entity *e)
{
    const UnitExt *u = ENTITY_UNIT(e);
    g_pool.health = u->health;
    g_pool.fuel = u->fuel;
    for (int s = 0; s < WEAPON_SLOT_COUNT; s++) g_pool.slots[s] = u->slots[s];
}

static void scale_boss(const CoopMission *m, int players)
{
    for (int b = 0; b < 2; b++) {
        s32 id = m->boss[b];
        Entity *e;
        UnitExt *u;
        if (id <= 0 || id > WORLD_ENTITY_COUNT(g_world)) continue;
        e = g_world->entities[id - 1];
        if (e->desc->kind < 10 || e->desc->kind > 12) continue;
        u = ENTITY_UNIT(e);
        /* base * (1 + 0.5 * (players - 1)) */
        u->max_health = u->max_health * (players + 1) / 2;
        u->health = u->health * (players + 1) / 2;
        game_log_line("coop: boss %d health %d/%d for %d players", (int)id, (int)u->health, (int)u->max_health,
                      players);
    }
}

static void level_setup(const CoopMission *m, const u8 *end)
{
    Viewport *lead = g_activeViewport;
    int players = port_coop_players(), lead_i = (int)(lead - g_viewports);
    Entity *base[sizeof lead->units / sizeof lead->units[0]];
    s32 base_count = 0;
    Entity *driveable[COOP_VEHICLES_MAX];
    int driveable_count = 0;

    /* The lead's list without the copies is every player's list. */
    for (s32 i = 0; i < lead->unit_count; i++) {
        int copy = 0;
        for (int c = 1; c <= g_copyCount; c++) copy |= lead->units[i] == g_copies[c];
        if (!copy) base[base_count++] = lead->units[i];
    }
    for (s32 i = 0; i < base_count && driveable_count < COOP_VEHICLES_MAX; i++) {
        if ((base[i]->state_flags & ENTITY_STATE_HALTED) == 0 && ENTITY_UNIT(base[i])->value_150 != 0) {
            driveable[driveable_count++] = base[i];
        }
    }

    /* The views first, laid out as battle mode lays them out, so each camera starts on its own rectangle. */
    for (int p = 0; p < players; p++) {
        int vpi = port_coop_port(p);
        if (vpi >= 0 && vpi < VIEWPORT_COUNT && vpi != lead_i) g_viewports[vpi].flags |= VIEWPORT_ACTIVE;
    }
    g_viewCount = players;
    Viewports_Layout();

    for (int p = 0; p < players; p++) {
        int vpi = port_coop_port(p);
        Viewport *vp;
        Entity *mine = NULL;
        if (vpi < 0 || vpi >= VIEWPORT_COUNT) continue;
        vp = &g_viewports[vpi];
        for (s32 i = 0; i < base_count; i++) vp->units[i] = base[i];
        vp->unit_count = base_count;
        if (m->mode == COOP_PICK) {
            int pick = port_coop_pick(p);
            mine = pick >= 0 && pick < driveable_count ? driveable[pick] : NULL;
        } else if (p <= g_copyCount) {
            mine = g_copies[p];
            if (p > 0) {
                int at = unit_index(vp, g_copies[0]);
                if (at >= 0) vp->units[at] = mine; /* this player's copy stands where the start vehicle is */
            }
        }
        follow(vpi, mine);
        game_log_line("coop: player %d on pad %d follows unit %d", p + 1, vpi + 1,
                      vp->followed != NULL ? (int)vp->followed->value_84 : 0);
    }
    if (m->number == 7 || (m->group == 8 && m->number == 1)) {
        scale_boss(m, players);
    }
    if (g_copyCount > 0) {
        pool_take(g_copies[0]);
    }
    g_mission = m;
    g_own_renders_at_two = 0;
    for (u32 i = 0; i < sizeof k_bonusCoop / sizeof k_bonusCoop[0]; i++) {
        if (m == &k_bonusCoop[i].m) g_own_renders_at_two = k_bonusCoop[i].own_renders;
    }
    g_live = 1;
    g_levelRan = 1;
    game_log_line("coop: mission %d,%d with %d players (%s), entities end %u bytes before the buffer's end",
                  (int)m->group, (int)m->number, players,
                  m->mode == COOP_PICK ? "picks" : m->mode == COOP_RACE ? "race copies" : "copies",
                  (unsigned)(g_world->mem.buffer_d8 + g_world->mem.buffer_d8_size - end));
}

static void coop_probe_unit(const char *what, Entity *e)
{
    UnitExt *u = ENTITY_UNIT(e);
    port_log("coop-probe: %s id=%u kind=%d v148=%d v150=%u pidx=%d health=%d/%d fuel=%d/%d team=%d halted=%d\n",
             what, (unsigned)e->value_84, (int)e->desc->kind, (int)e->ext.b->value_148, (unsigned)u->value_150,
             (int)u->player_index, (int)u->health, (int)u->max_health, (int)u->fuel, (int)u->fuel_max, (int)u->team,
             (e->state_flags & ENTITY_STATE_HALTED) != 0);
}

static void coop_probe(u8 *end)
{
    Viewport *vp = g_activeViewport;
    Entity *e;
    s32 i;

    port_log("coop-probe: scene=(%d,%d) %s mode=%d views=%d mask=%u active=%d buffer_free=%d\n", (int)g_sceneGroup,
             (int)g_sceneNumber, (const char *)g_loadedScenePath, (int)g_gameMode, (int)g_viewCount,
             (unsigned)g_playerUnitMask, vp != NULL ? (int)(vp - g_viewports) : -1,
             (int)(g_world->mem.buffer_d8 + g_world->mem.buffer_d8_size - end));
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
    const CoopMission *m;

    if (coop_probe_on()) {
        coop_probe(result);
    }
    g_live = 0;
    m = session_mission();
    if (m != NULL && g_activeViewport != NULL) {
        level_setup(m, result);
    }
    RightStick_LevelBegin();
    return result;
}

/* X, and the switch after a vehicle is lost: the vehicles other players follow are hidden for the call. */
Entity *Coop_ViewportUpdate(s32 index)
{
    u32 kept[VIEWPORT_COUNT];
    Entity *held[VIEWPORT_COUNT];
    Entity *next;

    if (!g_live) {
        return Viewport_Update(index);
    }
    for (int v = 0; v < VIEWPORT_COUNT; v++) {
        Entity *e = g_viewports[v].followed;
        held[v] = NULL;
        if (v == index || (g_viewports[v].flags & VIEWPORT_IN_USE) == 0 || e == NULL) continue;
        held[v] = e;
        kept[v] = ENTITY_UNIT(e)->value_150;
        ENTITY_UNIT(e)->value_150 = 0;
    }
    next = Viewport_Update(index);
    for (int v = VIEWPORT_COUNT - 1; v >= 0; v--) {
        if (held[v] != NULL) ENTITY_UNIT(held[v])->value_150 = kept[v];
    }
    return next;
}

static s32 clamp(s32 v, s32 lo, s32 hi)
{
    return v < lo ? lo : v > hi ? hi : v;
}

/* One pool for the copies: each value becomes the pool's plus every live copy's change since the last tick. A
 * weapon picked up by one copy (a new weapon in a slot) goes to every copy. */
static void pool_sync(void)
{
    Pool next = g_pool;
    int live = 0;

    for (int c = 0; c <= g_copyCount; c++) {
        const Entity *e = g_copies[c];
        const UnitExt *u = ENTITY_UNIT(e);
        if ((e->state_flags & ENTITY_STATE_HALTED) != 0) continue;
        live++;
        next.health += u->health - g_pool.health;
        next.fuel += u->fuel - g_pool.fuel;
        for (int s = 0; s < WEAPON_SLOT_COUNT; s++) {
            const WeaponSlot *w = &u->slots[s];
            if (w->weapon != g_pool.slots[s].weapon || w->enabled != g_pool.slots[s].enabled) {
                next.slots[s] = *w;
            } else if (next.slots[s].weapon == w->weapon) {
                next.slots[s].ammo += w->ammo - g_pool.slots[s].ammo;
                next.slots[s].level += w->level - g_pool.slots[s].level;
            }
        }
    }
    if (live == 0) return;
    for (int c = 0; c <= g_copyCount; c++) {
        Entity *e = g_copies[c];
        UnitExt *u = ENTITY_UNIT(e);
        if ((e->state_flags & ENTITY_STATE_HALTED) != 0) continue;
        next.health = next.health > u->max_health ? u->max_health : next.health;
        next.fuel = clamp(next.fuel, 0, u->fuel_max);
    }
    for (int s = 0; s < WEAPON_SLOT_COUNT; s++) {
        next.slots[s].ammo = next.slots[s].ammo < 0 ? 0 : next.slots[s].ammo;
        next.slots[s].level = next.slots[s].level < 0 ? 0 : next.slots[s].level;
    }
    for (int c = 0; c <= g_copyCount; c++) {
        Entity *e = g_copies[c];
        UnitExt *u = ENTITY_UNIT(e);
        if ((e->state_flags & ENTITY_STATE_HALTED) != 0) continue;
        u->health = next.health;
        u->fuel = next.fuel;
        for (int s = 0; s < WEAPON_SLOT_COUNT; s++) u->slots[s] = next.slots[s];
    }
    g_pool = next;
}

void Coop_PlayersUpdateControls(void)
{
    if (g_live && g_copyCount > 0) {
        pool_sync();
    }
    Players_UpdateControls();
}

/* A co-op win: the game's own end (its time text, the end text, the exit code), with the level records and progress
 * put back as they were; the co-op best time is kept in the port's settings. */
u32 Coop_LevelRecordResult(u32 unused_r4, s32 player)
{
    LevelRecord record;
    u16 flags[8];
    u16 mask;
    s32 hint;
    u32 bonus, result;
    s32 index = g_sceneIndex;
    Viewport *lead = g_activeViewport;

    if ((!g_live && !BonusLevels_Running()) || index < 0 || index >= (s32)(sizeof g_levelRecords / sizeof g_levelRecords[0])) {
        return Level_RecordResult(unused_r4, player);
    }
    record = g_levelRecords[index];
    for (int i = 0; i < 8; i++) flags[i] = g_progressFlags[i];
    mask = g_progressMask;
    hint = g_levelSelectHint;
    bonus = g_bonusWeaponUnlocked;
    result = Level_RecordResult(unused_r4, player);
    if (!g_live) { /* a bonus level (bonus_levels.c): the retail slot's records stay as they were */
        game_log_line("bonus: level %d,%d ended (%s); records and progress left as they were", (int)g_sceneGroup,
                      (int)g_sceneNumber, (g_gameFlags & GAME_FLAG_EXIT_CODE_2) != 0 ? "won" : "not won");
    } else if ((g_gameFlags & GAME_FLAG_EXIT_CODE_2) != 0 && lead != NULL) {
        char key[48];
        int players = port_coop_players();
        int ms = (int)(lead->time_11c - lead->time_118);
        int best;
        snprintf(key, sizeof key, "game.coop_best_%d_%d_%dp", (int)g_sceneGroup, (int)g_sceneNumber, players);
        best = port_setting_get_int(key, 0);
        if (best <= 0 || ms < best) port_setting_set_int(key, ms);
        game_log_line("coop: mission %d,%d won by %d players in %d ms (best %d)", (int)g_sceneGroup,
                      (int)g_sceneNumber, players, ms, best <= 0 || ms < best ? ms : best);
    }
    g_levelRecords[index] = record;
    for (int i = 0; i < 8; i++) g_progressFlags[i] = flags[i];
    g_progressMask = mask;
    g_levelSelectHint = hint;
    g_bonusWeaponUnlocked = bonus;
    g_levelResultHighlight = -1;
    return result;
}

void Coop_SceneFinish(void)
{
    Scene_Finish();
    RightStick_LevelEnd(); /* the mouse look and mouse steering stop with the level */
    g_live = 0;
    g_copyCount = 0;
    restore_descs();
}
