/* The arithmetic of blended in-between frames (frame_blend.c): lerps, and rotations as a quaternion nlerp at the
 * matrix's own scale. Host code: these run on copies, so the SH-4's operation order does not matter here. */
#include "game.h"
#include "frame_blend.h"

#define TURN_COS 0.70710677f /* the half angle of 90 degrees */

f32 Blend_Lerp(f32 a, f32 b, f32 t)
{
    return a + (b - a) * t;
}

static f32 dot3(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

f32 Blend_DistSq(const Vec3 *a, const Vec3 *b)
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
int Blend_Rot(Mat3 *out, const Mat3 *a, const Mat3 *b, f32 t)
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
    q.x = Blend_Lerp(qa.x, qb.x, t);
    q.y = Blend_Lerp(qa.y, qb.y, t);
    q.z = Blend_Lerp(qa.z, qb.z, t);
    q.w = Blend_Lerp(qa.w, qb.w, t);
    len = sh4_fsqrt_rm(q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w);
    q.x /= len, q.y /= len, q.z /= len, q.w /= len;
    from_quat(out, &q, Blend_Lerp(sa, sb, t));
    return 1;
}

void Blend_Pos(Vec3 *out, const Vec3 *a, const Vec3 *b, f32 t)
{
    out->x = Blend_Lerp(a->x, b->x, t);
    out->y = Blend_Lerp(a->y, b->y, t);
    out->z = Blend_Lerp(a->z, b->z, t);
}

/* *out = a blended to b by t (the position alone if it turned too far); returns 0 (and leaves *out) when it moved
 * further than sqrt(jump_sq), a cut rather than motion (jump_sq < 0: any distance). */
int Blend_Xf(Transform *out, const Transform *a, const Transform *b, f32 t, f32 jump_sq)
{
    if (jump_sq >= 0.0f && Blend_DistSq(&a->pos, &b->pos) > jump_sq) {
        return 0;
    }
    Blend_Rot(&out->rot, &a->rot, &b->rot, t);
    Blend_Pos(&out->pos, &a->pos, &b->pos, t);
    return 1;
}
