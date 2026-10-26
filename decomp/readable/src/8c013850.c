#include "game.h"

/* fabs: clears the sign bit, so -0.0 becomes +0.0 */
static f32 f32_abs(f32 x)
{
    return (x < 0.0f) ? -x : ((x == 0.0f) ? 0.0f : x);
}

/* out = a x b, each component multiplied in the order the original uses */
static void cross_product(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

/* out += b * s, term by term (fused multiply-add, as the SH-4 FMAC does it) */
static void vec3_add_scaled(Vec3 *out, const Vec3 *b, f32 s)
{
    out->x = sh4_fmac(s, b->x, out->x);
    out->y = sh4_fmac(s, b->y, out->y);
    out->z = sh4_fmac(s, b->z, out->z);
}

/* With row 1 set: row 0 = normalize(row 1 x row 2), then row 2 = normalize(row 0 x row 1).
 * scratch receives the cross products. */
static void k10_rebuild_frame(Mat3 *frame, Vec3 *scratch)
{
    cross_product(scratch, &frame->row[1], &frame->row[2]);
    Vec3_Normalize(&frame->row[0], scratch);
    cross_product(scratch, &frame->row[0], &frame->row[1]);
    Vec3_Normalize(&frame->row[2], scratch);
}

/* 1 when pos is more than 100 units from from (compared as squared distances) */
static s32 k10_is_far(const Vec3 *pos, const Vec3 *from)
{
    f32 dist_sq;

    dist_sq = Vec3_DistanceSq(pos, from);
    return dist_sq > K10Math_Square(100.0f);
}

/* Unit on at least two wheels: the velocity is damped, the track thrust pushes the body along the frame's y
 * axis, and the turn rate adds a yaw torque. thrust and drag are scratch vectors. */
static void k10_drive(RigidBody *body, UnitExt *unit, const Mat3 *frame, f32 mass_scale, Vec3 *thrust,
                      Vec3 *drag)
{
    RigidDynamics *dyn;
    Mat3 spin;
    Vec3 spun;
    f32 turn_rate;
    f32 fwd_accel;
    f32 k;
    f32 torque_scale;
    s32 angle;
    u32 contacts;

    dyn = &body->dyn;
    turn_rate = BODY_TURN_RATE(body);

    /* the velocity is scaled by the body word at 0x13c (not declared in RigidBody) */
    k = *(f32 *)((u8 *)body + 0x13c);
    dyn->velocity.x = dyn->velocity.x * k;
    dyn->velocity.y = dyn->velocity.y * k;
    dyn->velocity.z = dyn->velocity.z * k;

    angle = sh4_ftrc(-(turn_rate * 10430.378f));
    Mat3_FromAxisAngle(&spin, &frame->row[1], angle, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    Mat3_MulVec3(&spun, &spin, &frame->row[2]);

    fwd_accel = BODY_FWD_ACCEL(body);
    thrust->x = spun.x * fwd_accel;
    thrust->y = spun.y * fwd_accel;
    thrust->z = spun.z * fwd_accel;

    /* drag: the velocity scaled by the body word at 0x11c (not declared in RigidBody) */
    k = *(f32 *)((u8 *)body + 0x11c);
    drag->x = dyn->velocity.x * k;
    drag->y = dyn->velocity.y * k;
    drag->z = dyn->velocity.z * k;
    K10Math_SubFrom(thrust, drag);
    K10Math_AddScaled(&dyn->accel, thrust, 1.0f / mass_scale);
    K10Math_Scale(&dyn->torque, &dyn->ang_momentum, -0.01f);

    /* turning, unless the body has contact bit 2 (or bit 3 when turning right) */
    contacts = unit->body_contacts;
    if (((contacts & 0x4u) == 0 && turn_rate < 0.0f) || ((contacts & 0x8u) == 0 && turn_rate > 0.0f)) {
        K10Math_Scale(thrust, &frame->row[1], turn_rate);
        torque_scale = (BODY_FWD_ACCEL(body) == 0.0f) ? -5.5f : -8.25f;
        K10Math_AddScaled(&dyn->torque, thrust, torque_scale);
    }
}

/* Unit on fewer than two wheels: when tipped over it lifts and starts the righting timer; when level it
 * turns its pose slightly toward the frame's upright axis. axis is a scratch vector. */
static void k10_settle(Entity *e, RigidBody *body, UnitExt *unit, const Mat3 *frame, const Vec3 *dir,
                       f32 mass_scale, Vec3 *axis)
{
    RigidDynamics *dyn;
    u32 contacts;
    s32 tipped;
    Mat3 turn;
    f32 align;
    f32 scale;
    s32 angle;

    dyn = &body->dyn;
    contacts = unit->body_contacts;
    tipped = (contacts & UNIT_BODY_CONTACTS_TIPPED) != 0;
    if (!tipped && (contacts & UNIT_BODY_CONTACTS_SIDE) != 0) {
        tipped = 0.5f > f32_abs(Vec3_Dot(&frame->row[1], dir));
    }

    if (tipped) {
        scale = -(*(f32 *)((u8 *)body + 0x11c)) / mass_scale;
        K10Math_AddScaled(&dyn->accel, &dyn->velocity, scale);
        K10Math_AddScaled(&dyn->torque, &dyn->ang_momentum, -0.01f);
        if (e->state_flags & ENTITY_STATE_RIGHTING) {
            return;
        }
        unit->righting_deadline = g_gameTime + UNIT_RIGHTING_DELAY_TICKS;
        e->state_flags |= ENTITY_STATE_RIGHTING;
        return;
    }

    K10Math_Cross(axis, &frame->row[2], dir);
    align = Vec3_Dot(&frame->row[2], dir);
    if (0.98999995f > align && align > -0.33999997f) {
        angle = sh4_ftrc(-(g_timeStep * 13.0379715f));
        Mat3_FromAxisAngle(&turn, axis, angle, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        Mat3_Mul(&body->xform.rot, &turn, &body->xform.rot);
    }
}

/* Per-step physics of a kind-10 (tracked) unit: keeps a rolled-over body righting towards its
 * upright pose, returns a still body to its safe pose, and applies gravity, drive and turn forces. */
void Unit_StepK10Physics(Entity *e)
{
    UnitExt *unit;
    RigidBody *body;
    RigidDynamics *dyn;
    ZoneAccel *accel;
    Vec3 *dir;
    Mat3 frame;
    Vec3 slot54;
    Vec3 slot60;
    Vec3 normal;
    f32 accel_scale;
    f32 mass_scale;
    f32 align;
    f32 pose_dot;
    f32 rest_dist_sq;
    f32 scale;
    f32 weight;
    u32 wheel_bit;
    s32 wheel_count;
    s32 righting;
    s32 moving;
    s32 still;

    Unit_UpdateK10PoseWeights(e);

    unit = e->ext.unit;
    body = e->body;
    dyn = &body->dyn;
    accel = &ENTITY_EXT_ACCEL(unit);
    dir = &accel->dir;
    accel_scale = accel->scale;

    wheel_count = 0;
    for (wheel_bit = 0; wheel_bit < 4; wheel_bit++) {
        if (UNIT_WHEEL_CONTACTS(unit) & (1u << wheel_bit)) {
            wheel_count++;
        }
    }

    /* frame row k is the body's axis k */
    Mat3_Transpose(&frame, &body->xform.rot);

    /* No body contact, four wheels down and the frame's y axis along the accel direction: the pose is safe. */
    if ((unit->body_contacts & UNIT_BODY_CONTACTS_ALL) == 0) {
        if (wheel_count == 4 && f32_abs(Vec3_Dot(&frame.row[1], dir)) > 0.5f) {
            unit->start_xf = body->xform;
            unit->start_xf_b = body->xform;
            unit->default_accel_dir = *dir;
            unit->default_accel_scale = accel_scale;
        }
        e->state_flags &= ~ENTITY_STATE_RIGHTING;
    }

    /* Righting starts when the body is still for too long, or once the righting deadline has passed. */
    righting = 0;
    if (e->state_flags & ENTITY_STATE_FLAG_10000000) {
        if ((e->state_flags & ENTITY_STATE_RIGHTING) && g_gameTime > unit->righting_deadline) {
            righting = 1;
        } else if ((s32)body->still_frames > UNIT_RIGHTING_STILL_FRAMES) {
            righting = 1;
        }
    }

    if (righting) {
        e->state_flags &= ~ENTITY_STATE_RIGHTING;
        if (body->still_frames < UNIT_RIGHTING_STILL_FRAMES
            && k10_is_far(&body->xform.pos, &unit->start_xf.pos)
            && k10_is_far(&body->xform.pos, &unit->start_xf_b.pos)) {
            /* far from both safe poses: rebuild the pose upright, from the accel direction */
            frame.row[1] = *dir;
            if (f32_abs(Vec3_Dot(&frame.row[1], &frame.row[2])) > 0.9999f) {
                frame.row[2] = frame.row[0];
            }
            k10_rebuild_frame(&frame, &slot60);
            Mat3_Transpose(&body->xform.rot, &frame);
            unit->start_xf_b = body->xform;
        } else {
            /* back to the safe pose */
            body->xform = unit->start_xf;
            *dir = unit->default_accel_dir;
            unit->start_xf_b = unit->start_xf;
            body->still_frames = 0;
        }
        Ramp_Reset(&unit->throttle);
        RigidDynamics_ClearMotion(dyn);
        body->unknown_110 = 0;
        return;
    }

    mass_scale = dyn->mass * 1e-6f;
    Entity_LimitBodyMotion(e);

    /* With three or more wheels down and the y axis not pointing against the accel direction, the frame follows
     * the accel direction; otherwise gravity is applied at the accel scale. */
    if (wheel_count >= 3 && !(Vec3_Dot(dir, &frame.row[1]) < 0.0f)) {
        align = Vec3_Dot(&frame.row[1], dir);
        if (align > 0.9995f
            && 1e-6f > Vec3_LengthSq(&dyn->ang_velocity)
            && 100.0f > Vec3_LengthSq(&dyn->torque)) {
            frame.row[1] = *dir;
            k10_rebuild_frame(&frame, &slot60);
            Mat3_Transpose(&body->xform.rot, &frame);
            align = Vec3_Dot(&frame.row[1], dir);
        }

        moving = BODY_TURN_RATE(body) != 0.0f
            || BODY_FWD_ACCEL(body) != 0.0f
            || Vec3_LengthSq(&dyn->velocity) > 0.0009999999f
            || Vec3_LengthSq(&dyn->ang_velocity) > 0.0009999999f
            || Vec3_DistanceSq(&body->rest_pos, &body->xform.pos) > 1.0f;
        if (moving) {
            vec3_add_scaled(&dyn->accel, dir, accel_scale * 0.099999994f);
        }

        /* nearly upright: damp the velocity along the tilt normal */
        if (align < 0.9999f && align >= 0.0f) {
            cross_product(&slot60, dir, &frame.row[1]);
            cross_product(&slot54, &frame.row[1], &slot60);
            Vec3_Normalize(&normal, &slot54);
            weight = (1.0f - align) * f32_abs(Vec3_Dot(&normal, &frame.row[2])) * 0.049999997f;
            dyn->velocity.x = dyn->velocity.x - normal.x * weight;
            dyn->velocity.y = dyn->velocity.y - normal.y * weight;
            dyn->velocity.z = dyn->velocity.z - normal.z * weight;
        }
    } else {
        scale = accel_scale;
        if (wheel_count == 0 && Vec3_Dot(dir, &frame.row[1]) > 0.5f) {
            pose_dot = Vec3_Dot(&dyn->velocity, &frame.row[2]);
            if (pose_dot > 0.9f) {
                pose_dot = 0.9f;
            } else if (0.19999999f > pose_dot) {
                pose_dot = 0.19999999f;
            }
            scale = -(sh4_fmac(pose_dot, 0.19999997f, -0.23999998f) * accel_scale * 5.0f);
        }
        vec3_add_scaled(&dyn->accel, dir, scale);
    }

    /* The body counts as still while it stays near its rest point (only for units on fewer than three wheels). */
    still = 0;
    if (wheel_count < 3) {
        rest_dist_sq = Vec3_DistanceSq(&body->rest_pos, &body->xform.pos);
        still = K10Math_Square(1.0f) > rest_dist_sq;
    }
    if (still) {
        body->still_frames += 1;
    } else {
        body->still_frames -= 1;
        if (body->still_frames < 0) {
            body->still_frames = 0;
        }
    }
    body->rest_pos = body->xform.pos;

    if (wheel_count >= 2) {
        k10_drive(body, unit, &frame, mass_scale, &slot60, &slot54);
    } else {
        k10_settle(e, body, unit, &frame, dir, mass_scale, &slot60);
    }
    body->unknown_110 = 0;
}
