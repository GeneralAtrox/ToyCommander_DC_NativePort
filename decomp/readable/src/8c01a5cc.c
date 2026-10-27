#include "game.h"

/* Each component of v times s. */
static Vec3 Upright_Scale(const Vec3 *v, f32 s)
{
    Vec3 out;

    out.x = v->x * s;
    out.y = v->y * s;
    out.z = v->z * s;
    return out;
}

/* a x b. */
static Vec3 Upright_Cross(const Vec3 *a, const Vec3 *b)
{
    Vec3 out;

    out.x = a->y * b->z - a->z * b->y;
    out.y = a->z * b->x - a->x * b->z;
    out.z = a->x * b->y - a->y * b->x;
    return out;
}

/* Keeps a wheeled unit body upright. The drive along the forward axis, the lift along the up axis and the
 * damped velocity give its acceleration; a spin term and a sideways term give its torque. A body that leans
 * is turned back towards level with a slerp. */
void Entity_UprightBody(Entity *ent)
{
    RigidBody *body;
    UnitBodyK10 *unit_body;
    Vec3 *velocity;
    u32 wheel_contacts;
    s32 grounded_wheels;
    s32 bit;
    Mat3 axes;
    Vec3 *y_axis;
    Vec3 *z_axis;
    Vec3 up;
    Vec3 push;
    Vec3 lift;
    Vec3 drag;
    Vec3 net;
    Vec3 accel;
    Vec3 spin;
    Vec3 side;
    Vec3 turn_axis;
    Vec3 forward;
    Mat3 turn;
    Mat3 lean;
    Mat3 upright;
    f32 lift_scale = 0.0f;
    f32 side_factor = 0.0f;
    f32 side_scale = 0.0f;
    f32 damping = 0.0f;
    f32 mass_scale = 0.0f;
    f32 inv_scale = 0.0f;
    f32 fwd_accel = 0.0f;
    f32 dot = 0.0f;
    f32 len_sq = 0.0f;
    f32 tilt = 0.0f;
    f32 angle = 0.0f;
    s32 turns = 0;

    body = ent->body;
    unit_body = (UnitBodyK10 *)body;
    wheel_contacts = ent->ext.unit->beam_mask;
    grounded_wheels = 0;
    for (bit = 0; bit < 4; bit++) {
        if ((wheel_contacts & (1u << bit)) != 0u) {
            grounded_wheels++;
        }
    }

    Mat3_Transpose(&axes, &body->xform.rot);
    y_axis = &axes.row[1];
    z_axis = &axes.row[2];
    velocity = &body->dyn.velocity;

    fwd_accel = unit_body->fwd_accel;
    push = Upright_Scale(z_axis, fwd_accel);

    /* Lift along the up axis; halved on three or more wheels when the value is not negative. */
    lift_scale = unit_body->value_13c;
    if (grounded_wheels >= 3 && !(0.0f > lift_scale)) {
        lift_scale = lift_scale * 0.5f;
    }
    lift = Upright_Scale(y_axis, lift_scale);

    /* On three or more wheels, a velocity pointing down the up axis is cancelled. */
    if (grounded_wheels >= 3) {
        dot = Vec3_Dot(velocity, y_axis);
        if (0.0f > dot) {
            velocity->x = sh4_fmac(-dot, y_axis->x, velocity->x);
            velocity->y = sh4_fmac(-dot, y_axis->y, velocity->y);
            velocity->z = sh4_fmac(-dot, y_axis->z, velocity->z);
        }
    }

    damping = *(f32 *)((u8 *)body + 0x11c);
    drag = Upright_Scale(velocity, damping);
    mass_scale = body->dyn.mass * 1e-6f;
    inv_scale = 1.0f / mass_scale;
    net.x = push.x - lift.x - drag.x;
    net.y = push.y - lift.y - drag.y;
    net.z = push.z - lift.z - drag.z;
    accel = Upright_Scale(&net, inv_scale);
    body->dyn.accel = accel;

    /* Torque: a sideways term less the spin term. */
    spin = Upright_Scale(&body->dyn.ang_momentum, 0.01f);
    if (fwd_accel == 0.0f) {
        side_factor = 7.3325996f;
    } else {
        side_factor = 11.0f;
    }
    side_scale = unit_body->value_134 * side_factor;
    side = Upright_Scale(y_axis, -side_scale);
    body->dyn.torque.x = side.x - spin.x;
    body->dyn.torque.y = side.y - spin.y;
    body->dyn.torque.z = side.z - spin.z;

    /* The axis that turns the up axis towards world up. */
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    turn_axis = Upright_Cross(y_axis, &up);
    len_sq = Vec3_LengthSq(&turn_axis);
    if (len_sq > 0.0001f) {
        tilt = y_axis->y;
        if (tilt < -1.0f) {
            tilt = -1.0f;
        } else if (tilt > 1.0f) {
            tilt = 1.0f;
        }
        angle = Math_Acos(tilt);
        Vec3_Normalize(&turn_axis, &turn_axis);
        if (angle > 0.0f) {
            if (angle > 0.39279905f) {
                turns = (s32)sh4_ftrc(angle * 10430.378f) - 4096;
                Mat3_FromAxisAngle(&turn, &turn_axis, turns,
                                   0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
                Mat3_Mul(&upright, &turn, &body->xform.rot);
                body->xform.rot = upright;
            } else {
                forward = *z_axis;
                forward.y = 0.0f;
                Mat3_FromForward(&lean, &forward,
                                 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
                Mat3_Transpose(&lean, &lean);
                Mat3_Slerp(&body->xform.rot, &lean, &body->xform.rot, 0.9f);
            }
        }
    }

    body->unknown_110 = 0;
}
