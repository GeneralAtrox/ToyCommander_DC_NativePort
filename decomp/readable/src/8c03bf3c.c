#include "game.h"

/* Number of wheels (bits 0..3 of beam_mask) that touch the ground. */
static u32 count_wheels_down(u32 beam_mask)
{
    u32 count = 0u;
    u32 bit;
    for (bit = 0u; bit < 4u; bit++) {
        if ((beam_mask & (1u << bit)) != 0u) {
            count++;
        }
    }
    return count;
}

static f32 fabs_f32(f32 x)
{
    return (x < 0.0f) ? -x : x;
}

/* Cross product y x x. */
static Vec3 k11_cross(Vec3 y, Vec3 x)
{
    Vec3 c;
    c.x = y.y * x.z - y.z * x.y;
    c.y = y.z * x.x - y.x * x.z;
    c.z = y.x * x.y - y.y * x.x;
    return c;
}

/* Physics step of a K11 unit (kind 11). The unit keeps its start pose and default acceleration
 * up to date while it is grounded. Once its righting time has passed and it is far from its
 * start pose, the body is turned to the acceleration direction. Otherwise gravity and thrust
 * are applied. */
void Unit_StepK11Physics(Entity *e)
{
    UnitExt *unit = e->ext.unit;
    RigidBody *body = e->body;
    Vec3 *accel_dir = &e->ext.base->accel_dir;
    f32 accel_scale = e->ext.base->accel_scale;
    u32 wheels_down = count_wheels_down(unit->beam_mask);
    Mat3 frame;
    Vec3 axis;
    f32 dist_sq;
    u32 turn;

    /* frame rows are the body's axes (the columns of its rotation). */
    Mat3_Transpose(&frame, &body->xform.rot);

    /* No body point touches the ground. */
    if ((unit->body_contacts & 0x1fu) == 0u) {
        if (wheels_down == 4u) {
            if (fabs_f32(Vec3_Dot(&frame.row[1], accel_dir)) > 0.5f) {
                unit->start_xf = body->xform;
                unit->start_xf_b = body->xform;
                unit->default_accel_dir = *accel_dir;
                unit->default_accel_scale = accel_scale;
            }
        }
        e->state_flags &= 0xfffffeffu;
    }

    if ((e->state_flags & 0x100u) == 0u || g_gameTime <= unit->righting_deadline) {
        Entity_LimitBodyMotion2(e);
        Unit_ApplyK11Gravity(e, wheels_down);
        Unit_ApplyK11Thrust(e, wheels_down);
        return;
    }

    e->state_flags &= 0xfffffeffu;

    turn = 0u;
    dist_sq = Vec3_DistanceSq(&body->xform.pos, &unit->start_xf.pos);
    if (dist_sq > 10000.0f) {
        dist_sq = Vec3_DistanceSq(&body->xform.pos, &unit->start_xf_b.pos);
        if (dist_sq > K11Math_Square(100.0f)) {
            turn = 1u;
        }
    }

    if (turn != 0u) {
        /* The acceleration direction becomes the body's row 1. */
        frame.row[1] = *accel_dir;
        if (fabs_f32(Vec3_Dot(&frame.row[1], &frame.row[2])) > 0.9999f) {
            frame.row[2] = frame.row[0];
        }
        axis = k11_cross(frame.row[1], frame.row[2]);
        Vec3_Normalize(&frame.row[0], &axis);
        axis = k11_cross(frame.row[0], frame.row[1]);
        Vec3_Normalize(&frame.row[2], &axis);
        Mat3_Transpose(&body->xform.rot, &frame);
        unit->start_xf_b = body->xform;
    } else {
        unit->start_xf_b = unit->start_xf;
    }

    Ramp_Reset(&unit->throttle);
    RigidDynamics_ClearMotion(&body->dyn);
    body->unknown_110 = 0;
}
