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
 * Camera + turret turns a tank's turret joint with stick X (RightStick_ApplyAimJoints, on the tick, so the shots go
 * where it points) and the camera along it; stick Y still pitches the camera. Other vehicles get Camera.
 *
 * The mouse look: the kit turns player 1's right stick while the middle button is held and the mouse moves, keeps it
 * there, and centres it on a middle click; the pad then carries HOST_PAD_MOUSE_LOOK (recorded, so a replay gives it
 * back). With the option Off, that view gets Camera while the pad has it, and until the camera has eased back behind
 * the vehicle after the click. A pad without it (every controller, every recording made before) leaves Off as it was. */
#include "game.h"
#include "platform.h"
#include "game_log.h"
#include "right_stick.h"
#include "pad_buttons.h"

#define LOOK_YAW 27306    /* full stick: 150 degrees either way (0x10000 a turn) */
#define LOOK_DOWN 8192    /* full stick down: the camera rises 45 degrees about the vehicle, looking down */
#define LOOK_UP 2185      /* full stick up: 12 degrees; the camera orbits down, and further puts it under the floor */
#define LOOK_EASE 0.25f   /* each tick the look moves this part of the way to where the stick points */
#define DEAD_ZONE 24      /* of 127: a resting stick's drift is no look */

enum { MODE_OFF, MODE_CAMERA, MODE_TURRET, MODE_COUNT };

static const char *const k_labels[MODE_COUNT] = {"&Off", "&Camera", "Camera + &turret"};
static const char *const k_values[MODE_COUNT] = {"0", "1", "2"};
static int g_chosen = -1; /* the menu's (and the setting's) mode: a level takes it as it begins */
static int g_mode;        /* this level's */
static int g_mouse_ok;    /* this level is played (the mouse look turns no attract demo) */

typedef struct Look {
    f32 yaw, pitch;   /* angle units */
    Transform game;   /* the camera the game placed this tick */
    int turned;       /* cam_xf holds the turned camera */
} Look;
static Look g_look[VIEWPORT_COUNT];

/* Camera + turret: the followed vehicle's turret joint, found from its rig (the gun pitch joint's parent, when that is
 * not the hull, the joint with the most vertices), turned by stick X at a rate; the camera then looks where it points.
 * A vehicle without one (planes, boats, cars, the hull-mounted guns) gets Camera. */
#define TURRET_RATE 600.0f /* full stick: angle units a tick, a full turn in about 1.8 s */
#define TURRET_CAM_SIGN 1.0f /* the camera's look yaw for a turret yaw (both turn the same way on screen) */
typedef struct Turret {
    Entity *unit;   /* the vehicle the view followed when the joint was found */
    s32 joint;      /* its turret joint, -1 for none */
    s16 base;       /* the joint's own yaw then */
    f32 yaw;        /* angle units, -0x8000..0x8000 */
} Turret;
static Turret g_turret[VIEWPORT_COUNT];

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
    static PortMenuItem all[1u + PAD_BUTTONS_MENU_ITEMS];
    all[0] = k_menu[0];
    *count = 1u + PadButtons_Menu(&all[1], PAD_BUTTONS_MENU_ITEMS);
    return all;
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
    g_mouse_ok = 0;
    /* a level played (not an attract demo, whose recorded play the stick must not turn) */
    if (g_world != &g_levelWorld || g_useFirstViewport != 0) {
        g_mode = MODE_OFF;
        return;
    }
    g_mouse_ok = 1;
    mode = port_play_option("right-stick", chosen());
    g_mode = mode >= MODE_OFF && mode < MODE_COUNT ? mode : MODE_OFF;
    for (int v = 0; v < VIEWPORT_COUNT; v++) {
        g_look[v].yaw = g_look[v].pitch = 0.0f;
        g_look[v].turned = 0;
        g_turret[v].unit = NULL;
        g_turret[v].joint = -1;
        g_turret[v].yaw = 0.0f;
    }
    if (g_mode != MODE_OFF) game_log_line("right stick: %s this level", g_mode == MODE_CAMERA ? "camera" : "camera + turret");
}

void RightStick_LevelEnd(void) { g_mouse_ok = 0; }
int RightStick_MouseOk(void) { return g_mouse_ok; }

/* A stick axis, -1..1, with the dead zone taken out. */
static f32 axis(s8 raw)
{
    s32 v = raw < -127 ? -127 : raw;
    if (v > -DEAD_ZONE && v < DEAD_ZONE) return 0.0f;
    return (f32)(v > 0 ? v - DEAD_ZONE : v + DEAD_ZONE) / (f32)(127 - DEAD_ZONE);
}

static void read_stick(const Viewport *vp, s32 view, s8 *x, s8 *y)
{
    s32 pad = vp->port >= 0 && vp->port < VIEWPORT_COUNT ? vp->port : view;
    host_pad_right_stick((u32)pad, x, y);
}

static s32 turret_joint(Entity *e)
{
    const UnitDef *def;
    const BodyModel *model;
    const MeshJoint *j;
    s32 gun, t, hull = 0;
    if (e->desc == NULL || e->desc->kind < 10 || e->desc->kind > 12 || e->body == NULL) return -1;
    def = ENTITY_UNIT(e)->def;
    model = e->body->model;
    if (def == NULL || model == NULL || def->gun_pitch_count <= 0) return -1;
    j = MESH_JOINTS(model);
    gun = def->gun_pitch[0].joint;
    if (gun <= 0 || gun >= model->count_18) return -1;
    for (s32 k = 1; k < model->count_18; k++) {
        if (j[k].vertex_count > j[hull].vertex_count) hull = k;
    }
    t = j[gun].parent;
    if (t <= 0 || t >= model->count_18 || t == hull || j[t].vertex_count == 0) return -1;
    return t;
}

void RightStick_ApplyAimJoints(Entity *e)
{
    Entity_ApplyAimJoints(e);
    if (g_mode != MODE_TURRET) return;
    for (s32 v = 0; v < VIEWPORT_COUNT; v++) {
        Viewport *vp = &g_viewports[v];
        Turret *t = &g_turret[v];
        JointPose *poses;
        s8 x, y;
        s16 angle;
        if (vp->followed != e || vp->hud_off != 0) continue;
        poses = Entity_GetJointPoses(e);
        if (t->unit != e) {
            t->unit = e;
            t->joint = poses != NULL ? turret_joint(e) : -1;
            t->yaw = 0.0f;
            if (t->joint >= 0) t->base = poses[t->joint + 1].rot_y;
            game_log_line("right stick: view %d turret joint %d (vehicle %u)", (int)v, (int)t->joint, (unsigned)e->value_84);
        }
        if (t->joint < 0) return;
        read_stick(vp, v, &x, &y);
        t->yaw += axis(x) * TURRET_RATE;
        if (t->yaw > 32768.0f) t->yaw -= 65536.0f;
        if (t->yaw < -32768.0f) t->yaw += 65536.0f;
        angle = (s16)(t->base + (s32)t->yaw);
        if (poses[t->joint + 1].rot_y != angle) {
            poses[t->joint + 1].rot_y = angle;
            e->event_flags |= ENTITY_EVENT_POSE;
        }
        return;
    }
}

/* The mode a view runs this tick: the level's, or with it Off, Camera for the mouse look (see the top). */
static int view_mode(s32 view, const Viewport *vp)
{
    Look *l = &g_look[view];
    s32 pad;
    if (g_mode != MODE_OFF || !g_mouse_ok) return g_mode;
    pad = vp->port >= 0 && vp->port < VIEWPORT_COUNT ? vp->port : view;
    if (port_pad_ex_held(pad) & HOST_PAD_MOUSE_LOOK) return MODE_CAMERA;
    if (l->yaw > 1.0f || l->yaw < -1.0f || l->pitch > 1.0f || l->pitch < -1.0f) return MODE_CAMERA; /* easing back */
    l->yaw = l->pitch = 0.0f;
    return MODE_OFF;
}

void RightStick_BeforeCamera(s32 view)
{
    Look *l;
    if (view < 0 || view >= VIEWPORT_COUNT) return; /* only a turned camera (after_camera ran) has anything to undo */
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

static void after_camera(s32 view)
{
    Viewport *vp;
    Look *l;
    s8 x, y;
    s32 yaw, pitch;
    if (view < 0 || view >= VIEWPORT_COUNT) return;
    vp = &g_viewports[view];
    l = &g_look[view];
    if (view_mode(view, vp) == MODE_OFF) return;
    if (vp->followed == NULL || vp->followed->body == NULL || vp->hud_off != 0) return;
    read_stick(vp, view, &x, &y);
    if (g_mode == MODE_TURRET && g_turret[view].unit == vp->followed && g_turret[view].joint >= 0) {
        l->yaw = TURRET_CAM_SIGN * g_turret[view].yaw; /* the camera looks along the turret */
    } else {
        l->yaw += (axis(x) * (f32)LOOK_YAW - l->yaw) * LOOK_EASE;
    }
    {
        f32 a = axis(y); /* stick up is negative, and a negative pitch looks up */
        l->pitch += (a * (f32)(a < 0.0f ? LOOK_UP : LOOK_DOWN) - l->pitch) * LOOK_EASE;
    }
    yaw = (s32)l->yaw;
    pitch = (s32)l->pitch;
    if (yaw == 0 && pitch == 0) return;
    l->game = vp->cam_xf;
    /* yaw about the camera's own up axis (a positive turn heads right, as the turret's rot_y does: the probe
     * measured both), then pitch about its (turned) right axis */
    if (yaw != 0) turn_camera(&vp->cam_xf, &vp->followed->body->xform.pos, column(&vp->cam_xf.rot, 1), yaw);
    if (pitch != 0) turn_camera(&vp->cam_xf, &vp->followed->body->xform.pos, column(&vp->cam_xf.rot, 0), pitch);
    l->turned = 1;
    Camera_SetTransform(&vp->cam_xf);
}

static f32 elevation(const Mat3 *m) /* degrees: how far a matrix's z column points up (y) */
{
    return Math_Atan2(m->row[1].z, sh4_fsqrt_rm(m->row[0].z * m->row[0].z + m->row[2].z * m->row[2].z)) * 57.29578f;
}

static f32 heading(const Mat3 *m) /* degrees: the yaw of a matrix's z column */
{
    return Math_Atan2(m->row[0].z, m->row[2].z) * 57.29578f;
}

/* --right-stick-probe 1: every 30 ticks, where the hull, the camera, the turret and the shots point. */
static void probe_aim(s32 view)
{
    static int s_tick[VIEWPORT_COUNT];
    const char *v = host_arg("--right-stick-probe");
    Viewport *vp = &g_viewports[view];
    Turret *t = &g_turret[view];
    Entity *e = vp->followed;
    const UnitDef *def;
    Transform gun, shell;
    JointPose *poses;
    if (v == NULL || v[0] != '1' || g_mode == MODE_OFF || e == NULL || e->body == NULL) return;
    if (s_tick[view]++ % 30 != 0) return;
    def = ENTITY_UNIT(e)->def;
    poses = Entity_GetJointPoses(e);
    if (def == NULL || poses == NULL) return;
    RigidBody_GetPointTransform(&gun, e->body, def->gun_count > 0 ? def->guns[0].point : -1);
    RigidBody_GetPointTransform(&shell, e->body, def->launcher_count > 0 ? def->launchers[0].point : -1);
    port_log("right-stick-probe: view %d turret yaw %.0f pose %d hull %.1f camera %.1f (up %.1f, %.1f above) gun %.1f "
             "shell %.1f\n", (int)view, t->unit == e && t->joint >= 0 ? t->yaw : 0.0f, t->unit == e && t->joint >= 0 ? (int)poses[t->joint + 1].rot_y : 0,
             heading(&e->body->xform.rot), heading(&vp->cam_xf.rot), elevation(&vp->cam_xf.rot),
             vp->cam_xf.pos.y - e->body->xform.pos.y, heading(&gun.rot), heading(&shell.rot));
}

/* --kbm-probe 1: each change of a view's actions (InputMap held bits), stick and look, for the keyboard and mouse
 * proof (a test's --kbm-inject shows each action reaching the game); with the mouse steering (mouse_steer.c, view 0
 * only) on or off and the followed vehicle's kind. The stick is the one the game read (its pad's). */
static void probe_input(s32 view)
{
    static u32 s_last[VIEWPORT_COUNT][6];
    const char *v = host_arg("--kbm-probe");
    Viewport *vp = &g_viewports[view];
    InputMap *map;
    u32 now[6], pad;
    int i, steer, kind;
    if (v == NULL || v[0] != '1' || vp->pad == NULL || (map = VIEWPORT_INPUT_MAP(vp)) == NULL) return;
    steer = view == 0 && MouseSteer_On();
    kind = vp->followed != NULL && vp->followed->desc != NULL ? (int)vp->followed->desc->kind : 0;
    now[0] = map->held;
    now[1] = (u32)(s32)(vp->pad->stick_x * 100.0f) & 0xffffu;
    now[2] = (u32)(s32)(vp->pad->stick_y * 100.0f) & 0xffffu;
    now[3] = (u32)(s32)(g_look[view].yaw / 1000.0f) & 0xffffu;
    pad = port_pad_ex_held(vp->port >= 0 && vp->port < VIEWPORT_COUNT ? vp->port : view);
    now[4] = pad;
    now[5] = (u32)steer | (u32)kind << 1;
    for (i = 0; i < 6 && now[i] == s_last[view][i]; i++) {}
    if (i == 6) return;
    for (i = 0; i < 6; i++) s_last[view][i] = now[i];
    port_log("kbm-probe: view %d vblank %u actions %#x stick %.2f %.2f look yaw %.0f pitch %.0f mouse %d pad %#x steer %d "
             "kind %d\n", (int)view, (unsigned)port_vblank_count(), (unsigned)map->held, vp->pad->stick_x,
             vp->pad->stick_y, g_look[view].yaw, g_look[view].pitch, (pad & HOST_PAD_MOUSE_LOOK) != 0, (unsigned)pad,
             steer, kind);
}

void RightStick_AfterCamera(s32 view)
{
    after_camera(view);
    if (view >= 0 && view < VIEWPORT_COUNT) probe_aim(view), probe_input(view);
}
