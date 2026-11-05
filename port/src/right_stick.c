/* Toy Commander's right stick (docs/IDEA_VAULT.md, "Right thumbstick: camera and aiming"): Input > Right stick,
 * Off / Camera / Camera + turret, off by default. Camera turns each view's follow camera about its vehicle with that
 * player's right stick (co-op: each player's own stick and view).
 *
 * The game's lock-on reads the view's camera (Viewport_FindLockTarget 8c040278 from cam_xf), so the turn is made on
 * the tick's camera, not only in the picture: FrameBlend_UpdateCamera calls RightStick_BeforeCamera and
 * RightStick_AfterCamera around the tick's Viewport_UpdateCamera. Before, the view gets back the camera the game placed
 * (its smoothing goes on from its own, not the turned one); after, that camera is kept and the turned one replaces
 * it. In-between frames blend the turned cameras. The mode is read as each level begins, through port_play_option,
 * so a recording replays with the mode it was played with; the stick itself is recorded per player by the kit.
 * Off, nothing here runs.
 *
 * Camera + turret turns the camera as Camera does until the tank's turret joint is wired in (the vault's step 3). */
#include "game.h"
#include "platform.h"
#include "game_log.h"
#include "right_stick.h"

#define LOOK_YAW 27306    /* full stick: 150 degrees either way (0x10000 a turn) */
#define LOOK_PITCH 8192   /* full stick: 45 degrees up or down */
#define LOOK_EASE 0.25f   /* each tick the look moves this part of the way to where the stick points */
#define DEAD_ZONE 24      /* of 127: a resting stick's drift is no look */

enum { MODE_OFF, MODE_CAMERA, MODE_TURRET, MODE_COUNT };

static const char *const k_labels[MODE_COUNT] = {"&Off", "&Camera", "Camera + &turret"};
static const char *const k_values[MODE_COUNT] = {"0", "1", "2"};
static int g_chosen = -1; /* the menu's (and the setting's) mode: a level takes it as it begins */
static int g_mode;        /* this level's */

typedef struct Look {
    f32 yaw, pitch;   /* angle units */
    Transform game;   /* the camera the game placed this tick */
    int turned;       /* cam_xf holds the turned camera */
} Look;
static Look g_look[VIEWPORT_COUNT];

static int same(const char *a, const char *b)
{
    while (*a != 0 && *a == *b) a++, b++;
    return *a == *b;
}

static int chosen(void)
{
    if (g_chosen < 0) {
        const char *v = host_arg("--right-stick");
        if (v != NULL) {
            g_chosen = same(v, "camera") || same(v, "1") ? MODE_CAMERA
                       : same(v, "turret") || same(v, "2") ? MODE_TURRET : MODE_OFF;
        } else {
            g_chosen = port_setting_get_int("game.right_stick", MODE_OFF);
            if (g_chosen < MODE_OFF || g_chosen >= MODE_COUNT) g_chosen = MODE_OFF;
        }
    }
    return g_chosen;
}

static int menu_get(void) { return chosen(); }
static void menu_set(int value) { g_chosen = value >= MODE_OFF && value < MODE_COUNT ? value : MODE_OFF; }

static PortMenuItem k_menu[] = {
    {"Input", "&Right stick (from the next mission)", PORT_MENU_CHOICE, "game.right_stick", menu_get, menu_set,
     k_labels, k_values, MODE_COUNT, NULL},
};

const PortMenuItem *game_menu_extra(unsigned *count)
{
    *count = (unsigned)(sizeof k_menu / sizeof k_menu[0]);
    return k_menu;
}

/* --right-stick-probe 1: each vehicle's joints (parent, offset, vertices) and which of them its gun pitch turns, to
 * find a turret joint between the body and the gun. */
static void probe_joints(void)
{
    const char *v = host_arg("--right-stick-probe");
    if (v == NULL || v[0] != '1' || g_world == NULL) return;
    for (s32 i = 0; i < WORLD_ENTITY_COUNT(g_world); i++) {
        Entity *e = g_world->entities[i];
        const UnitDef *def;
        const BodyModel *model;
        const MeshJoint *j;
        if (e == NULL || e->desc == NULL || e->desc->kind < 10 || e->desc->kind > 12 || e->body == NULL) continue;
        def = ENTITY_UNIT(e)->def;
        model = e->body->model;
        if (def == NULL || model == NULL) continue;
        port_log("right-stick-probe: id=%u kind=%d joints=%d gun_pitch=%d", (unsigned)e->value_84, (int)e->desc->kind,
                 (int)model->count_18, (int)def->gun_pitch_count);
        for (s32 g = 0; g < def->gun_pitch_count; g++) port_log(" gun%d=joint%d", (int)g, (int)def->gun_pitch[g].joint);
        port_log("\n");
        j = MESH_JOINTS(model);
        for (s32 k = 0; k < model->count_18 && k < 64; k++) {
            port_log("right-stick-probe:   joint %d parent=%d offset=(%.1f,%.1f,%.1f) vertices=%d\n", (int)k,
                     k ? (int)j[k].parent : -1, j[k].offset.x, j[k].offset.y, j[k].offset.z, (int)j[k].vertex_count);
        }
    }
}

void RightStick_LevelBegin(void)
{
    int mode;
    probe_joints();
    /* a level played (not an attract demo, whose recorded play the stick must not turn) */
    if (g_world != &g_levelWorld || g_useFirstViewport != 0) {
        g_mode = MODE_OFF;
        return;
    }
    mode = port_play_option("right-stick", chosen());
    g_mode = mode >= MODE_OFF && mode < MODE_COUNT ? mode : MODE_OFF;
    for (int v = 0; v < VIEWPORT_COUNT; v++) {
        g_look[v].yaw = g_look[v].pitch = 0.0f;
        g_look[v].turned = 0;
    }
    if (g_mode != MODE_OFF) game_log_line("right stick: %s this level", g_mode == MODE_CAMERA ? "camera" : "camera + turret");
}

/* A stick axis, -1..1, with the dead zone taken out. */
static f32 axis(s8 raw)
{
    s32 v = raw < -127 ? -127 : raw;
    if (v > -DEAD_ZONE && v < DEAD_ZONE) return 0.0f;
    return (f32)(v > 0 ? v - DEAD_ZONE : v + DEAD_ZONE) / (f32)(127 - DEAD_ZONE);
}

void RightStick_BeforeCamera(s32 view)
{
    Look *l;
    if (g_mode == MODE_OFF || view < 0 || view >= VIEWPORT_COUNT) return;
    l = &g_look[view];
    if (l->turned) g_viewports[view].cam_xf = l->game;
    l->turned = 0;
}

/* v rotated by angle about the unit axis k (Rodrigues). */
static Vec3 turn(Vec3 v, Vec3 k, f32 s, f32 c)
{
    f32 d = (k.x * v.x + k.y * v.y + k.z * v.z) * (1.0f - c);
    Vec3 r;
    r.x = v.x * c + (k.y * v.z - k.z * v.y) * s + k.x * d;
    r.y = v.y * c + (k.z * v.x - k.x * v.z) * s + k.y * d;
    r.z = v.z * c + (k.x * v.y - k.y * v.x) * s + k.z * d;
    return r;
}

static Vec3 column(const Mat3 *m, int i)
{
    Vec3 v;
    v.x = i == 0 ? m->row[0].x : i == 1 ? m->row[0].y : m->row[0].z;
    v.y = i == 0 ? m->row[1].x : i == 1 ? m->row[1].y : m->row[1].z;
    v.z = i == 0 ? m->row[2].x : i == 1 ? m->row[2].y : m->row[2].z;
    return v;
}

static void set_column(Mat3 *m, int i, Vec3 v)
{
    f32 *r0 = i == 0 ? &m->row[0].x : i == 1 ? &m->row[0].y : &m->row[0].z;
    f32 *r1 = i == 0 ? &m->row[1].x : i == 1 ? &m->row[1].y : &m->row[1].z;
    f32 *r2 = i == 0 ? &m->row[2].x : i == 1 ? &m->row[2].y : &m->row[2].z;
    *r0 = v.x, *r1 = v.y, *r2 = v.z;
}

/* Turns the whole camera (its axes, the matrix's columns, and its place about the pivot) by angle about axis k. */
static void turn_camera(Transform *xf, const Vec3 *pivot, Vec3 k, s32 angle)
{
    f32 s = Math_Sin(angle), c = Math_Cos(angle);
    Vec3 off;
    for (int i = 0; i < 3; i++) set_column(&xf->rot, i, turn(column(&xf->rot, i), k, s, c));
    off.x = xf->pos.x - pivot->x;
    off.y = xf->pos.y - pivot->y;
    off.z = xf->pos.z - pivot->z;
    off = turn(off, k, s, c);
    xf->pos.x = pivot->x + off.x;
    xf->pos.y = pivot->y + off.y;
    xf->pos.z = pivot->z + off.z;
}

void RightStick_AfterCamera(s32 view)
{
    Viewport *vp;
    Look *l;
    s8 x, y;
    s32 pad, yaw, pitch;
    if (g_mode == MODE_OFF || view < 0 || view >= VIEWPORT_COUNT) return;
    vp = &g_viewports[view];
    l = &g_look[view];
    if (vp->followed == NULL || vp->followed->body == NULL || vp->hud_off != 0) return;
    pad = vp->port >= 0 && vp->port < VIEWPORT_COUNT ? vp->port : view;
    host_pad_right_stick((u32)pad, &x, &y);
    l->yaw += (axis(x) * (f32)LOOK_YAW - l->yaw) * LOOK_EASE;
    l->pitch += (axis(y) * (f32)LOOK_PITCH - l->pitch) * LOOK_EASE;
    yaw = (s32)l->yaw;
    pitch = (s32)l->pitch;
    if (yaw == 0 && pitch == 0) return;
    l->game = vp->cam_xf;
    /* yaw about the camera's own up axis, then pitch about its (turned) right axis */
    if (yaw != 0) turn_camera(&vp->cam_xf, &vp->followed->body->xform.pos, column(&vp->cam_xf.rot, 1), -yaw);
    if (pitch != 0) turn_camera(&vp->cam_xf, &vp->followed->body->xform.pos, column(&vp->cam_xf.rot, 0), pitch);
    l->turned = 1;
    Camera_SetTransform(&vp->cam_xf);
}
