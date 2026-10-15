#include "game.h"

/* Removes the part of v along axis. dot is Vec3_Dot(v, axis). */
static void Vec3_RemoveAlong(Vec3 *v, const Vec3 *axis, f32 dot)
{
    f32 neg = -dot;

    v->x = neg * axis->x + v->x;
    v->y = neg * axis->y + v->y;
    v->z = neg * axis->z + v->z;
}

/* Applies a K11 unit's thrust and torques to its body for one step. With fewer than 2 wheels down the unit
 * starts its righting timer when its body is tipped or lying on its side. */
void Unit_ApplyK11Thrust(Entity *e, u32 wheels_down)
{
    UnitExt *unit = e->ext.unit;
    RigidBody *body = e->body;
    RigidDynamics *dyn = &body->dyn;
    Vec3 *accel_dir = &e->ext.base->accel_dir;
    Mat3 inv_rot = { { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } } };

    Mat3_Transpose(&inv_rot, &body->xform.rot);

    if (wheels_down >= 4) {
        f32 along;

        along = Vec3_Dot(&dyn->ang_momentum, &inv_rot.row[0]);
        Vec3_RemoveAlong(&dyn->ang_momentum, &inv_rot.row[0], along);

        along = Vec3_Dot(&dyn->ang_velocity, &inv_rot.row[0]);
        Vec3_RemoveAlong(&dyn->ang_velocity, &inv_rot.row[0], along);

        along = Vec3_Dot(&dyn->ang_velocity, &inv_rot.row[2]);
        Vec3_RemoveAlong(&dyn->ang_velocity, &inv_rot.row[2], along);

        along = Vec3_Dot(&dyn->velocity, accel_dir);
        Vec3_RemoveAlong(&dyn->velocity, accel_dir, along);

        along = Vec3_Dot(&dyn->velocity, &inv_rot.row[2]);
        if (along < 0.0f) {
            Vec3_RemoveAlong(&dyn->velocity, &inv_rot.row[2], along);
        }
    }

    body->rest_pos = body->xform.pos;

    if (wheels_down >= 2) {
        /* UnitBodyK11 words past RigidBody (not declared in types.h). */
        f32 thrust_gain = *(f32 *)((u8 *)body + 0x140);
        f32 yaw_gain = *(f32 *)((u8 *)body + 0x144);
        Vec3 dir = inv_rot.row[2];
        Vec3 thrust;
        Vec3 scaled_vel;
        f32 along;
        f32 inv_mass;
        f32 torque_gain;

        along = Vec3_Dot(&dir, accel_dir);
        Vec3_RemoveAlong(&dir, accel_dir, along);
        Vec3_Normalize(&dir, &dir);

        thrust.x = dir.x * thrust_gain;
        thrust.y = dir.y * thrust_gain;
        thrust.z = dir.z * thrust_gain;

        scaled_vel.x = dyn->velocity.x * BODY_K11_MASS_SCALE(body);
        scaled_vel.y = dyn->velocity.y * BODY_K11_MASS_SCALE(body);
        scaled_vel.z = dyn->velocity.z * BODY_K11_MASS_SCALE(body);

        thrust.x = thrust.x - scaled_vel.x;
        thrust.y = thrust.y - scaled_vel.y;
        thrust.z = thrust.z - scaled_vel.z;

        inv_mass = 1.0f / (dyn->mass * RIGID_IMPULSE_MASS_SCALE);
        K11Math_AddScaled(&dyn->accel, &thrust, inv_mass);

        dyn->torque.x = dyn->ang_momentum.x * -0.01f;
        dyn->torque.y = dyn->ang_momentum.y * -0.01f;
        dyn->torque.z = dyn->ang_momentum.z * -0.01f;

        /* The thrust buffer is free again: it holds the yaw torque from here on. */
        K11Math_Scale(&thrust, accel_dir, yaw_gain);
        if (thrust_gain == 0.0f) {
            torque_gain = -5.5f;
        } else {
            torque_gain = -8.25f;
        }
        K11Math_AddScaled(&dyn->torque, &thrust, torque_gain);
    } else {
        u32 contacts = unit->body_contacts;
        int needs_righting = 0;

        if ((contacts & UNIT_BODY_CONTACTS_TIPPED) != 0) {
            needs_righting = 1;
        } else if ((contacts & UNIT_BODY_CONTACTS_SIDE) != 0) {
            f32 side = Vec3_Dot(&inv_rot.row[1], accel_dir);

            if (side < 0.0f) {
                side = -side;
            }
            if (1.0f > side) {
                needs_righting = 1;
            }
        }

        if (needs_righting != 0 && (e->state_flags & ENTITY_STATE_RIGHTING) == 0) {
            unit->righting_deadline = g_gameTime + UNIT_RIGHTING_DELAY_TICKS;
            e->state_flags |= ENTITY_STATE_RIGHTING;
        }
    }

    body->unknown_110 = 0;
}
