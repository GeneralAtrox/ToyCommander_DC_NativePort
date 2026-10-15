#include "game.h"

/* Debug drawing of a light: a line from the light for a directional light, a cross through its position for
 * the other point-like kinds, and a cone outline for a spot light (its shape comes from the block at list). */

/* Projects a world-space point to the screen; scratch holds the view-space point. */
static void Light_ProjectWorld(ScreenPoint *out, const Vec3 *point, Vec3 *scratch)
{
    Vec3_Transform(scratch, &g_viewTransform, point);
    Camera_ProjectPoint(out, scratch);
}

static void Light_DrawScreenLine(u32 color, const ScreenPoint *from, const ScreenPoint *to)
{
    Draw_Line2D(color, from->x, from->y, to->x, to->y);
}

/* White line between two world-space points. */
static void Light_DrawLine(const Vec3 *from, const Vec3 *to, Vec3 *scratch, ScreenPoint *from_screen,
                           ScreenPoint *to_screen)
{
    Light_ProjectWorld(from_screen, from, scratch);
    Light_ProjectWorld(to_screen, to, scratch);
    Light_DrawScreenLine(0xffffffffu, from_screen, to_screen);
}

/* out = base + dir * dist. */
static void Light_Along(Vec3 *out, const Vec3 *base, const Vec3 *dir, f32 dist)
{
    out->x = base->x + dir->x * dist;
    out->y = base->y + dir->y * dist;
    out->z = base->z + dir->z * dist;
}

/* out = v * scale. */
static void Light_Scale(Vec3 *out, const Vec3 *v, f32 scale)
{
    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
}

/* A point on a ring: centre + rot * offset. */
static void Light_RingPoint(Vec3 *out, const Transform *rot, const Vec3 *centre, const Vec3 *offset,
                            Vec3 *scratch)
{
    Vec3_Transform(scratch, rot, offset);
    out->x = centre->x + scratch->x;
    out->y = centre->y + scratch->y;
    out->z = centre->z + scratch->z;
}

/* As Light_RingPoint, but the x and y sums are crossed (x gets the y sum and y the x sum), as the original's
 * spoke loop computes them. */
static void Light_RingPointCrossed(Vec3 *out, const Transform *rot, const Vec3 *centre, const Vec3 *offset,
                                   Vec3 *scratch)
{
    Vec3_Transform(scratch, rot, offset);
    out->x = centre->y + scratch->y;
    out->y = centre->x + scratch->x;
    out->z = centre->z + scratch->z;
}

/* The cone of a spot light: its apex at pos, two rings at near_len and far_len along dir, with radii from the
 * two half angles in the parameter block. The rings are turned about dir in 20 steps. */
static void Light_DrawCone(const Vec3 *pos, const Vec3 *dir, s32 list)
{
    const u8 *params = (const u8 *)(uintptr_t)(u32)list;
    const f32 angle_scale = 4.7939822e-05f;
    f32 near_len = *(const f32 *)(params + 0x6cu);
    f32 far_len = *(const f32 *)(params + 0x68u);
    s32 outer_angle = *(const s32 *)(params + 0x70u);
    s32 inner_angle = *(const s32 *)(params + 0x74u);
    Vec3 scratch = {0};
    Vec3 near_centre;
    Vec3 far_centre;
    Vec3 normal;
    Vec3 near_outer;
    Vec3 far_inner;
    Vec3 world;
    Transform rot = {0};
    ScreenPoint apex = {0};
    ScreenPoint near_point = {0};
    ScreenPoint ring_outer = {0};
    ScreenPoint ring_inner_near = {0};
    ScreenPoint ring_inner_far = {0};
    ScreenPoint outer_now = {0};
    ScreenPoint inner_near_now = {0};
    ScreenPoint inner_far_now = {0};
    f32 tan_angle;
    s32 step;

    Light_Along(&near_centre, pos, dir, near_len);
    Light_Along(&far_centre, pos, dir, far_len);

    Light_ProjectWorld(&apex, pos, &scratch);
    Light_ProjectWorld(&near_point, &near_centre, &scratch);
    Light_DrawScreenLine(0xffffffffu, &apex, &near_point);

    /* A vector perpendicular to dir. */
    if (dir->z != 0.0f || dir->x + dir->y != 0.0f) {
        normal.x = -dir->z;
        normal.y = -dir->z;
        normal.z = dir->x + dir->y;
    } else {
        normal.x = -dir->y;
        normal.y = dir->x;
        normal.z = 0.0f;
    }
    Vec3_Normalize(&normal, &normal);

    tan_angle = tanf((f32)outer_angle * angle_scale);
    Light_Scale(&near_outer, &normal, near_len * tan_angle);
    tan_angle = tanf((f32)inner_angle * angle_scale);
    Light_Scale(&far_inner, &normal, far_len * tan_angle);
    tan_angle = tanf((f32)inner_angle * angle_scale);
    Light_Scale(&normal, &normal, near_len * tan_angle);

    Mat3_FromAxisAngle(&rot.rot, dir, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    Light_RingPoint(&world, &rot, &near_centre, &near_outer, &scratch);
    Light_ProjectWorld(&ring_outer, &world, &scratch);
    Light_RingPoint(&world, &rot, &near_centre, &normal, &scratch);
    Light_ProjectWorld(&ring_inner_near, &world, &scratch);
    Light_RingPoint(&world, &rot, &far_centre, &far_inner, &scratch);
    Light_ProjectWorld(&ring_inner_far, &world, &scratch);

    for (step = 1; step < 21; step++) {
        Mat3_FromAxisAngle(&rot.rot, dir, step * 3641, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);

        Light_RingPoint(&world, &rot, &near_centre, &near_outer, &scratch);
        Light_ProjectWorld(&outer_now, &world, &scratch);
        Light_RingPointCrossed(&world, &rot, &near_centre, &normal, &scratch);
        Light_ProjectWorld(&inner_near_now, &world, &scratch);
        Light_RingPoint(&world, &rot, &far_centre, &far_inner, &scratch);
        Light_ProjectWorld(&inner_far_now, &world, &scratch);

        Light_DrawScreenLine(0xffffffffu, &ring_outer, &outer_now);
        Light_DrawScreenLine(0xff7f7f7fu, &ring_inner_near, &inner_near_now);
        Light_DrawScreenLine(0xffc8c8c8u, &ring_inner_far, &inner_far_now);
        if ((step & 1) != 0) {
            Light_DrawScreenLine(0xffffffffu, &apex, &outer_now);
            Light_DrawScreenLine(0xffffffffu, &apex, &inner_near_now);
        }

        ring_outer = outer_now;
        ring_inner_near = inner_near_now;
        ring_inner_far = inner_far_now;
    }
}

/* Draws the light's debug shape: its direction, cross or cone, by flag bits. */
void Light_DrawDebug(const Light *light, s32 list)
{
    Vec3 pos;
    Vec3 dir;
    Vec3 origin;
    Vec3 low;
    Vec3 high;
    Vec3 scratch = {0};
    ScreenPoint from_screen = {0};
    ScreenPoint to_screen = {0};
    const f32 cross_half = 50.0f;
    u32 flags;

    PvrHeader_Submit(&g_pvrHeaders[0]);

    flags = light->flags;
    pos = light->xform.pos;
    dir = light->xform.rot.row[2];

    if ((flags & LIGHT_DIRECTIONAL) != 0u) {
        origin.x = 0.0f;
        origin.y = 0.0f;
        origin.z = 0.0f;
        Light_DrawLine(&pos, &origin, &scratch, &from_screen, &to_screen);
        return;
    }

    if ((flags & 0x6u) != 0u) {
        low = pos;
        high = pos;
        low.x = pos.x - cross_half;
        high.x = pos.x + cross_half;
        Light_DrawLine(&low, &high, &scratch, &from_screen, &to_screen);

        low = pos;
        high = pos;
        low.z = pos.z - cross_half;
        high.z = pos.z + cross_half;
        Light_DrawLine(&low, &high, &scratch, &from_screen, &to_screen);

        low = pos;
        high = pos;
        low.y = pos.y - cross_half;
        high.y = pos.y + cross_half;
        Light_DrawLine(&low, &high, &scratch, &from_screen, &to_screen);
        return;
    }

    if ((flags & LIGHT_SPOT) != 0u) {
        Light_DrawCone(&pos, &dir, list);
    }
}
