/* Toy Commander's in-between frames, blended (phase D7 increment 3, PHASE_D_FRAMERATE.md). Each tick that draws the
 * world, FrameBlend_Snapshot keeps what the draw reads of every mesh node that moves: the bodies of entities from kind
 * 5 up (kind 5 and 6 animate or follow a track; a kind-5 body with neither never moves and is left out), the
 * projectiles and the world objects. That is the node transform and its posed joints (word 0x48),
 * which carry the rotation the mesh is drawn with (MeshNode_ProjectFull). FrameBlend_UpdateCamera keeps each
 * viewport's camera. The last two ticks are kept. An in-between frame at alpha writes S(n-1) blended to S(n) into
 * guest RAM before it draws (the kit puts guest RAM back afterwards): positions lerped, rotations as a quaternion
 * nlerp (frame_blend_math.c).
 * - A node snaps to S(n) when it is new, or when a body or object moved further than a jump (a projectile is matched
 *   by its spawn sequence number, so it blends at any speed).
 * - A joint snaps when it turned more than 90 degrees in the tick (a spinning part would blend the wrong way round).
 * - A camera snaps when what places it changed (the entity it follows, its mode or mount) or it jumped.
 * - Effects are drawn from the game clock (Effects_Draw takes it): the frame draws at the clock blended between the
 *   two ticks, so a particle moves on between ticks and one spawned in the tick appears as the blend reaches it.
 * - A tracer (one tick long, drawn from the muzzle) moves with its owner's blended body. */
#include "game.h"
#include "platform.h"
#include "frame_blend.h"
#include "coop.h"
#include "right_stick.h"

#define MAX_NODES 1024
#define MAX_JOINTS 8192
#define MAX_NODE_JOINTS 64
#define RAM_START 0x8c000000u
#define RAM_BYTES 0x01000000u
#define JUMP_SQ (128.0f * 128.0f) /* further in one tick is a cut, not motion (bodies move up to about 35) */
#define ANY_DISTANCE (-1.0f)
#define MAX_TIME_STEP 250u /* ms: a longer step between ticks is a pause, a load or a demo cut */

typedef struct NodeShot {
    const void *owner;   /* the entity, projectile or world object */
    u32 tag;             /* a projectile's spawn sequence number */
    MeshNode *node;
    f32 jump_sq;
    Transform xf;
    JointXform *joints;  /* where the draw reads them */
    s32 joint_count;
    s32 first;           /* in Shot.joints */
    s32 prev;            /* the same node in the tick before, or -1 */
} NodeShot;

/* What places a viewport's camera (Viewport_UpdateCamera): a change is a cut. */
typedef struct CamKey {
    Entity *followed;
    u32 body_entity;
    s32 mount_override;
    s32 cam_mode;
    s32 cam_index;
} CamKey;

typedef struct Shot {
    Entity **entities;   /* the level's entity table: another one is another scene */
    s32 count;
    s32 joints_used;
    NodeShot nodes[MAX_NODES];
    JointXform joints[MAX_JOINTS];
    Transform cams[VIEWPORT_COUNT];
    CamKey cam_keys[VIEWPORT_COUNT];
    u8 cam_set[VIEWPORT_COUNT];
    u32 game_time;       /* g_gameTime at the tick's draw */
} Shot;

static Shot g_shots[2];
static s32 g_cur;
static s32 g_shot_count;
static f32 g_alpha = -1.0f; /* < 0: the tick's own draw */
static int g_full_logged;   /* the snapshot ran out of room once (logged once) */

static int in_ram(const void *p)
{
    return (u32)(uintptr_t)p - RAM_START < RAM_BYTES;
}

static void add_node(Shot *shot, const void *owner, u32 tag, MeshNode *node, f32 jump_sq)
{
    NodeShot *s;
    s32 n = 0;
    if (shot->count >= MAX_NODES || !in_ram(node)) {
        if (shot->count >= MAX_NODES && !g_full_logged) {
            g_full_logged = 1;
            port_log("frame_blend: more than %d moving nodes; the rest stay at the tick rate\n", MAX_NODES);
        }
        return;
    }
    s = &shot->nodes[shot->count++];
    s->owner = owner;
    s->tag = tag;
    s->node = node;
    s->jump_sq = jump_sq;
    s->xf = node->xform;
    s->joints = MESH_NODE_JOINTS(node);
    if (in_ram(s->joints) && in_ram(node->mesh)) {
        n = node->mesh->count_18 < 1 ? 1 : node->mesh->count_18; /* as MeshNode_PoseJoints counts them */
    }
    if (n > MAX_NODE_JOINTS || shot->joints_used + n > MAX_JOINTS) {
        if (!g_full_logged) {
            g_full_logged = 1;
            port_log("frame_blend: a node with %d joints (%d kept) moves without its joints blended\n", n,
                     shot->joints_used);
        }
        n = 0;
    }
    s->joint_count = n;
    s->first = shot->joints_used;
    for (s32 j = 0; j < n; j++) {
        shot->joints[s->first + j] = s->joints[j];
    }
    shot->joints_used += n;
}

static void add_bodies(Shot *shot, const GameWorld *world)
{
    s32 count = in_ram(world->entities) ? world->entity_count : 0;
    for (s32 i = 0; i < count; i++) {
        Entity *e = world->entities[i];
        if (in_ram(e) && in_ram(e->desc) && e->desc->kind >= ENTITY_KIND_STATIC && in_ram(e->body) &&
            e->kind_fn != Entity_FrameKind5Static) {
            add_node(shot, e, 0u, (MeshNode *)e->body, JUMP_SQ);
        }
    }
}

/* The in-use lists, as Projectile_UpdateAll and the object update walk them (bounded by the pools' capacity). */
static void add_pools(Shot *shot, const GameWorld *world)
{
    const Projectile *p = (const Projectile *)world->mem.pool_a.active;
    const WorldObject *o = (const WorldObject *)world->mem.objects.active;
    for (s32 left = world->mem.pool_a.capacity; in_ram(p) && left > 0; left--, p = p->next) {
        if ((p->flags & PROJECTILE_PENDING) == 0u) {
            add_node(shot, p, p->seq, (MeshNode *)p, ANY_DISTANCE);
        }
    }
    for (s32 left = world->mem.objects.capacity; in_ram(o) && left > 0; left--, o = o->next) {
        if (o->in_use != 0u) {
            add_node(shot, o, 0u, WORLD_OBJECT_NODE(o), JUMP_SQ);
        }
    }
}

/* Finds each node in the tick before; the lists keep their order, so the search starts after the last match. */
static void match(Shot *shot, const Shot *prev)
{
    s32 hint = 0;
    for (s32 i = 0; i < shot->count; i++) {
        NodeShot *s = &shot->nodes[i];
        s->prev = -1;
        for (s32 k = 0; k < prev->count; k++) {
            s32 j = (hint + k) % prev->count;
            const NodeShot *p = &prev->nodes[j];
            if (p->owner == s->owner && p->node == s->node && p->tag == s->tag) {
                s->prev = j;
                hint = j + 1;
                break;
            }
        }
    }
}

/* The tick's world draw is about to run: keep S(n), the nodes as the simulation left them. */
void FrameBlend_Snapshot(int level)
{
    GameWorld *world = &g_levelWorld;
    Shot *shot;
    const Shot *prev;
    g_cur ^= 1;
    shot = &g_shots[g_cur];
    prev = &g_shots[g_cur ^ 1];
    shot->entities = level ? world->entities : NULL;
    shot->count = 0;
    shot->joints_used = 0;
    shot->game_time = g_gameTime;
    if (level) {
        add_bodies(shot, world);
        add_pools(shot, world);
    }
    if (g_shot_count < 2) {
        g_shot_count++;
    }
    if (g_shot_count < 2 || prev->entities != shot->entities) {
        for (s32 i = 0; i < shot->count; i++) {
            shot->nodes[i].prev = -1;
        }
    } else {
        match(shot, prev);
    }
    for (s32 v = 0; v < VIEWPORT_COUNT; v++) {
        shot->cam_set[v] = 0;
    }
}

static void blend_node(const Shot *prev, const Shot *cur, const NodeShot *b, f32 t)
{
    const NodeShot *a = &prev->nodes[b->prev];
    MeshNode *node = b->node;
    if (!Blend_Xf(&node->xform, &a->xf, &b->xf, t, b->jump_sq)) {
        return;
    }
    if (a->joint_count != b->joint_count || b->joints != MESH_NODE_JOINTS(node)) {
        return;
    }
    for (s32 j = 0; j < b->joint_count; j++) {
        const JointXform *ja = &prev->joints[a->first + j];
        const JointXform *jb = &cur->joints[b->first + j];
        JointXform *out = &b->joints[j];
        if (Blend_Rot(&out->xform.rot, &ja->xform.rot, &jb->xform.rot, t)) {
            Blend_Pos(&out->xform.pos, &ja->xform.pos, &jb->xform.pos, t);
            out->scale = Blend_Lerp(ja->scale, jb->scale, t);
        }
    }
}

static void blend_time(const Shot *prev, const Shot *cur, f32 t)
{
    u32 step = cur->game_time - prev->game_time;
    if (step != 0u && step <= MAX_TIME_STEP) {
        g_gameTime = prev->game_time + (u32)((f32)(s32)step * t);
    }
}

/* A menu frame's in-between frame (frame_interp.c): the clock ahead of the tick by alpha of the last step. */
void FrameBlend_AheadTime(f32 alpha)
{
    const Shot *cur = &g_shots[g_cur];
    const Shot *prev = &g_shots[g_cur ^ 1];
    u32 step = cur->game_time - prev->game_time;
    if (g_shot_count == 2 && step != 0u && step <= MAX_TIME_STEP) {
        g_gameTime = cur->game_time + (u32)((f32)(s32)step * alpha);
    }
}

/* Tracers are drawn from start along their rotation to end (World_UpdateFrame): moved by their owner's blend. */
static void move_tracers(const Shot *cur)
{
    GameWorld *world = g_world;
    Tracer *t;
    s32 left;
    if (!in_ram(world)) {
        return;
    }
    t = (Tracer *)world->mem.pool_c.active;
    for (left = world->mem.pool_c.capacity; in_ram(t) && left > 0; left--, t = t->next) {
        for (s32 i = 0; t->flags != 0u && i < cur->count; i++) {
            const NodeShot *s = &cur->nodes[i];
            if (s->owner == t->owner && s->prev >= 0) {
                Vec3 d;
                d.x = s->node->xform.pos.x - s->xf.pos.x;
                d.y = s->node->xform.pos.y - s->xf.pos.y;
                d.z = s->node->xform.pos.z - s->xf.pos.z;
                t->start.x += d.x, t->start.y += d.y, t->start.z += d.z;
                t->end.x += d.x, t->end.y += d.y, t->end.z += d.z;
                break;
            }
        }
    }
}

/* An in-between frame at alpha is about to draw: put S(n-1) blended to S(n) where the draw reads it. */
void FrameBlend_Apply(f32 alpha)
{
    const Shot *cur = &g_shots[g_cur];
    const Shot *prev = &g_shots[g_cur ^ 1];
    g_alpha = alpha;
    if (g_shot_count < 2 || prev->entities != cur->entities) {
        return;
    }
    for (s32 i = 0; i < cur->count; i++) {
        if (cur->nodes[i].prev >= 0) {
            blend_node(prev, cur, &cur->nodes[i], alpha);
        }
    }
    blend_time(prev, cur, alpha);
    move_tracers(cur);
}

/* The in-between frame is drawn. */
void FrameBlend_End(void)
{
    g_alpha = -1.0f;
}

static CamKey cam_key(const Viewport *vp)
{
    CamKey k;
    k.followed = vp->followed;
    k.body_entity = vp->hud_off;
    k.mount_override = vp->mount_override;
    k.cam_mode = 0;
    k.cam_index = 0;
    if (k.body_entity == 0u && in_ram(k.followed) && in_ram(k.followed->ext.b)) {
        k.cam_mode = k.followed->ext.b->cam_mode;
        k.cam_index = k.followed->ext.b->cam_index;
    }
    return k;
}

static int same_key(const CamKey *a, const CamKey *b)
{
    return a->followed == b->followed && a->body_entity == b->body_entity && a->mount_override == b->mount_override &&
           a->cam_mode == b->cam_mode && a->cam_index == b->cam_index;
}

/* game.json wrap 8c03ec88: the world draw's camera. The tick's draw keeps the camera it placed; an in-between frame
 * places the camera blended from the last two. */
void FrameBlend_UpdateCamera(s32 view)
{
    Viewport *vp = &g_viewports[view];
    Shot *cur = &g_shots[g_cur];
    const Shot *prev = &g_shots[g_cur ^ 1];
    Coop_ViewClip(view);
    if (g_alpha < 0.0f) {
        RightStick_BeforeCamera(view);
    }
    Viewport_UpdateCamera(view);
    if (view < 0 || view >= VIEWPORT_COUNT) {
        return;
    }
    if (g_alpha < 0.0f) {
        RightStick_AfterCamera(view);
        cur->cams[view] = vp->cam_xf;
        cur->cam_keys[view] = cam_key(vp);
        cur->cam_set[view] = 1;
        return;
    }
    if (g_shot_count < 2 || !cur->cam_set[view]) {
        return;
    }
    /* From the tick's camera, not the one just placed: placing it again moved its smoothing on a step. */
    vp->cam_xf = cur->cams[view];
    if (prev->cam_set[view] && same_key(&prev->cam_keys[view], &cur->cam_keys[view])) {
        Blend_Xf(&vp->cam_xf, &prev->cams[view], &cur->cams[view], g_alpha, JUMP_SQ);
    }
    Camera_SetTransform(&vp->cam_xf);
}
