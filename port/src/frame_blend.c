/* Toy Commander's in-between frames, blended (phase D7 increment 3, PHASE_D_FRAMERATE.md). Each tick that draws the
 * world, FrameBlend_Snapshot keeps what the draw reads of each body (every entity with a RigidBody: its transform
 * and its posed joints, which carry the rotation the mesh is drawn with), and FrameBlend_UpdateCamera keeps each
 * viewport's camera; the last two ticks are kept. An in-between frame at alpha writes S(n-1) blended to S(n) into
 * guest RAM before it draws (the kit puts guest RAM back afterwards): positions lerped, rotations as a quaternion
 * nlerp. A body snaps to S(n) when it is new or changed or moved further than a jump, a camera when what places it
 * changed (the entity it follows, its mode or mount) or it jumped; a joint snaps when it turned more than 90 degrees
 * in the tick (a spinning part would blend the wrong way round).
 * Projectiles, world objects, tracers and effects still step at the tick rate. */
#include "game.h"

void FrameBlend_UpdateCamera(s32 view);

#define MAX_BODIES 512
#define MAX_JOINTS 8192
#define MAX_BODY_JOINTS 64
#define RAM_START 0x8c000000u
#define RAM_BYTES 0x01000000u
#define JUMP_SQ (128.0f * 128.0f) /* further in one tick is a cut, not motion (bodies move up to about 35) */
#define TURN_COS 0.70710677f    /* the half angle of 90 degrees */

typedef struct BodyShot {
    Entity *entity;      /* NULL: no body in this slot */
    RigidBody *body;
    Transform xf;
    JointXform *joints;  /* where the draw reads them */
    s32 joint_count;
    s32 first;           /* in Shot.joints */
} BodyShot;

/* What places a viewport's camera (Viewport_UpdateCamera): a change is a cut. */
typedef struct CamKey {
    Entity *followed;
    u32 body_entity;
    s32 mount_override;
    s32 cam_mode;
    s32 cam_index;
} CamKey;

typedef struct Shot {
    Entity **entities;
    s32 count;
    BodyShot bodies[MAX_BODIES];
    JointXform joints[MAX_JOINTS];
    Transform cams[VIEWPORT_COUNT];
    CamKey cam_keys[VIEWPORT_COUNT];
    u8 cam_set[VIEWPORT_COUNT];
} Shot;

static Shot g_shots[2];
static s32 g_cur;
static s32 g_shot_count;
static f32 g_alpha = -1.0f; /* < 0: the tick's own draw */

static int in_ram(const void *p)
{
    return (u32)(uintptr_t)p - RAM_START < RAM_BYTES;
}

static f32 lerp(f32 a, f32 b, f32 t)
{
    return a + (b - a) * t;
}

static f32 dot3(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static f32 dist_sq(const Vec3 *a, const Vec3 *b)
{
    Vec3 d;
    d.x = b->x - a->x;
    d.y = b->y - a->y;
    d.z = b->z - a->z;
    return dot3(&d, &d);
}

/* m (rows, unit scale) to a quaternion. */
static Quat to_quat(const Mat3 *m)
{
    const Vec3 *r = m->row;
    f32 trace = r[0].x + r[1].y + r[2].z;
    f32 s;
    Quat q;
    if (trace > 0.0f) {
        s = sh4_fsqrt_rm(trace + 1.0f) * 2.0f;
        q.w = 0.25f * s;
        q.x = (r[2].y - r[1].z) / s;
        q.y = (r[0].z - r[2].x) / s;
        q.z = (r[1].x - r[0].y) / s;
    } else if (r[0].x > r[1].y && r[0].x > r[2].z) {
        s = sh4_fsqrt_rm(1.0f + r[0].x - r[1].y - r[2].z) * 2.0f;
        q.w = (r[2].y - r[1].z) / s;
        q.x = 0.25f * s;
        q.y = (r[0].y + r[1].x) / s;
        q.z = (r[0].z + r[2].x) / s;
    } else if (r[1].y > r[2].z) {
        s = sh4_fsqrt_rm(1.0f + r[1].y - r[0].x - r[2].z) * 2.0f;
        q.w = (r[0].z - r[2].x) / s;
        q.x = (r[0].y + r[1].x) / s;
        q.y = 0.25f * s;
        q.z = (r[1].z + r[2].y) / s;
    } else {
        s = sh4_fsqrt_rm(1.0f + r[2].z - r[0].x - r[1].y) * 2.0f;
        q.w = (r[1].x - r[0].y) / s;
        q.x = (r[0].z + r[2].x) / s;
        q.y = (r[1].z + r[2].y) / s;
        q.z = 0.25f * s;
    }
    return q;
}

static void from_quat(Mat3 *m, const Quat *q, f32 scale)
{
    f32 x = q->x, y = q->y, z = q->z, w = q->w;
    m->row[0].x = (1.0f - 2.0f * (y * y + z * z)) * scale;
    m->row[0].y = 2.0f * (x * y - z * w) * scale;
    m->row[0].z = 2.0f * (x * z + y * w) * scale;
    m->row[1].x = 2.0f * (x * y + z * w) * scale;
    m->row[1].y = (1.0f - 2.0f * (x * x + z * z)) * scale;
    m->row[1].z = 2.0f * (y * z - x * w) * scale;
    m->row[2].x = 2.0f * (x * z - y * w) * scale;
    m->row[2].y = 2.0f * (y * z + x * w) * scale;
    m->row[2].z = (1.0f - 2.0f * (x * x + y * y)) * scale;
}

/* The uniform scale of m (the length of its z row, as the game measures it), or 0 when m is mirrored or flat. */
static f32 scale_of(const Mat3 *m)
{
    Vec3 c;
    const Vec3 *r = m->row;
    c.x = r[0].y * r[1].z - r[0].z * r[1].y;
    c.y = r[0].z * r[1].x - r[0].x * r[1].z;
    c.z = r[0].x * r[1].y - r[0].y * r[1].x;
    if (!(dot3(&c, &r[2]) > 1e-6f)) {
        return 0.0f;
    }
    return sh4_fsqrt_rm(dot3(&r[2], &r[2]));
}

static void scaled(Mat3 *out, const Mat3 *m, f32 k)
{
    for (int i = 0; i < 3; i++) {
        out->row[i].x = m->row[i].x * k;
        out->row[i].y = m->row[i].y * k;
        out->row[i].z = m->row[i].z * k;
    }
}

/* *out = a blended to b by t; returns 0 (and leaves *out) when b turned too far from a to blend. */
static int blend_rot(Mat3 *out, const Mat3 *a, const Mat3 *b, f32 t)
{
    f32 sa = scale_of(a), sb = scale_of(b);
    Mat3 na, nb;
    Quat qa, qb, q;
    f32 d, len;
    if (sa <= 0.0f || sb <= 0.0f) {
        return 0;
    }
    scaled(&na, a, 1.0f / sa);
    scaled(&nb, b, 1.0f / sb);
    qa = to_quat(&na);
    qb = to_quat(&nb);
    d = qa.x * qb.x + qa.y * qb.y + qa.z * qb.z + qa.w * qb.w;
    if (d < 0.0f) {
        qa.x = -qa.x, qa.y = -qa.y, qa.z = -qa.z, qa.w = -qa.w, d = -d;
    }
    if (d < TURN_COS) {
        return 0;
    }
    q.x = lerp(qa.x, qb.x, t);
    q.y = lerp(qa.y, qb.y, t);
    q.z = lerp(qa.z, qb.z, t);
    q.w = lerp(qa.w, qb.w, t);
    len = sh4_fsqrt_rm(q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w);
    q.x /= len, q.y /= len, q.z /= len, q.w /= len;
    from_quat(out, &q, lerp(sa, sb, t));
    return 1;
}

static void blend_pos(Vec3 *out, const Vec3 *a, const Vec3 *b, f32 t)
{
    out->x = lerp(a->x, b->x, t);
    out->y = lerp(a->y, b->y, t);
    out->z = lerp(a->z, b->z, t);
}

/* A transform that moved less than a jump: *out = a blended to b by t (the position alone if it turned too far). */
static int blend_xf(Transform *out, const Transform *a, const Transform *b, f32 t)
{
    if (dist_sq(&a->pos, &b->pos) > JUMP_SQ) {
        return 0;
    }
    blend_rot(&out->rot, &a->rot, &b->rot, t);
    blend_pos(&out->pos, &a->pos, &b->pos, t);
    return 1;
}

static void shoot_body(Shot *shot, s32 i, s32 *joints_used)
{
    BodyShot *s = &shot->bodies[i];
    Entity *e = shot->entities[i];
    RigidBody *body;
    s32 n = 0;
    s->entity = NULL;
    if (!in_ram(e) || !in_ram(e->desc) || e->desc->kind < ENTITY_KIND_FIRST_BODY || !in_ram(e->body)) {
        return;
    }
    body = e->body;
    s->entity = e;
    s->body = body;
    s->xf = body->xform;
    s->joints = (JointXform *)body->model_points;
    if (in_ram(s->joints) && in_ram(body->model)) {
        n = body->model->count_18 < 1 ? 1 : body->model->count_18; /* as MeshNode_PoseJoints counts them */
    }
    if (n > MAX_BODY_JOINTS || *joints_used + n > MAX_JOINTS) {
        n = 0;
    }
    s->joint_count = n;
    s->first = *joints_used;
    for (s32 j = 0; j < n; j++) {
        shot->joints[s->first + j] = s->joints[j];
    }
    *joints_used += n;
}

/* The tick's world draw is about to run: keep S(n), the bodies as the simulation left them. */
void FrameBlend_Snapshot(void)
{
    GameWorld *world = &g_levelWorld;
    Shot *shot;
    s32 joints_used = 0;
    g_cur ^= 1;
    shot = &g_shots[g_cur];
    shot->entities = world->entities;
    shot->count = 0;
    if (in_ram(world->entities) && world->entity_count > 0) {
        shot->count = world->entity_count < MAX_BODIES ? world->entity_count : MAX_BODIES;
    }
    for (s32 i = 0; i < shot->count; i++) {
        shoot_body(shot, i, &joints_used);
    }
    for (s32 v = 0; v < VIEWPORT_COUNT; v++) {
        shot->cam_set[v] = 0;
    }
    if (g_shot_count < 2) {
        g_shot_count++;
    }
}

static void blend_body(const Shot *prev, const Shot *cur, s32 i, f32 t)
{
    const BodyShot *a = &prev->bodies[i];
    const BodyShot *b = &cur->bodies[i];
    RigidBody *body = b->body;
    if (b->entity == NULL || a->entity != b->entity || a->body != b->body || body != b->entity->body) {
        return;
    }
    if (!blend_xf(&body->xform, &a->xf, &b->xf, t)) {
        return;
    }
    if (a->joint_count != b->joint_count || b->joints != (JointXform *)body->model_points) {
        return;
    }
    for (s32 j = 0; j < b->joint_count; j++) {
        const JointXform *ja = &prev->joints[a->first + j];
        const JointXform *jb = &cur->joints[b->first + j];
        JointXform *out = &b->joints[j];
        if (blend_rot(&out->xform.rot, &ja->xform.rot, &jb->xform.rot, t)) {
            blend_pos(&out->xform.pos, &ja->xform.pos, &jb->xform.pos, t);
            out->scale = lerp(ja->scale, jb->scale, t);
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
    for (s32 i = 0; i < cur->count && i < prev->count; i++) {
        blend_body(prev, cur, i, alpha);
    }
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
    Viewport_UpdateCamera(view);
    if (view < 0 || view >= VIEWPORT_COUNT) {
        return;
    }
    if (g_alpha < 0.0f) {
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
        blend_xf(&vp->cam_xf, &prev->cams[view], &cur->cams[view], g_alpha);
    }
    Camera_SetTransform(&vp->cam_xf);
}
