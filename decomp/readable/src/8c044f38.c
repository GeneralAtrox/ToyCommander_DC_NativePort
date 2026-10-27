#include "game.h"

/* Limits a unit's throttle after it runs into a contact. The unit's velocity is slid along the contact surface;
 * the speed left after that sets the throttle target, as a fraction of the track speed for the unit's kind. */
void Unit_ApplyImpactThrottle(Entity *unit, const Vec3 *vel, const Contact *contact)
{
    RigidBody *body = unit->body;
    UnitExt *ext = unit->ext.unit;
    Vec3 scratch;
    f32 throttle;
    f32 dot_axis;
    f32 dot_normal;
    f32 dot_velocity;
    f32 along;
    f32 speed;
    f32 target;
    f32 limit;
    s32 kind;

    throttle = ext->throttle.value;
    if (throttle < 0.0f) {
        throttle = -throttle;
    }
    if (0.099999994f > throttle) {
        return;
    }

    /* scratch holds the body's third axis (the z column of its rotation), then the slid velocity. */
    scratch.x = body->xform.rot.row[0].z;
    scratch.y = body->xform.rot.row[1].z;
    scratch.z = body->xform.rot.row[2].z;

    dot_axis = Vec3_Dot(vel, &scratch);
    dot_normal = Vec3_Dot(vel, &contact->normal);
    dot_velocity = Vec3_Dot(vel, &body->dyn.velocity);
    if (dot_velocity > 0.0f) {
        return;
    }

    /* Remove the part of the velocity that goes into the contact normal. */
    along = -dot_normal;
    scratch.x = sh4_fmac(along, contact->normal.x, vel->x);
    scratch.y = sh4_fmac(along, contact->normal.y, vel->y);
    scratch.z = sh4_fmac(along, contact->normal.z, vel->z);
    speed = sh4_fsqrt_rm(Vec3_LengthSq(&scratch));

    kind = unit->desc->kind;
    if (kind == UNIT_KIND_K10) {
        if (dot_axis > 0.0f) {
            limit = ext->k10_speed_fwd;
        } else {
            limit = ext->k10_speed_back;
        }
        if (limit == 0.0f) {
            target = 0.0f;
        } else {
            target = speed / limit;
        }
    } else if (kind == UNIT_KIND_K11) {
        if (speed > 0.0f) {
            target = speed / ext->k11_speed;
        } else {
            target = 0.0f;
        }
    } else if (kind == UNIT_KIND_K12) {
        if (speed > 0.0f) {
            limit = ext->k12_speed_fwd;
        } else {
            limit = ext->k12_speed_back;
        }
        target = speed / limit;
    } else {
        return;
    }

    if (target > RAMP_LIMIT) {
        target = RAMP_LIMIT;
    } else if (target < -RAMP_LIMIT) {
        target = -RAMP_LIMIT;
    }

    Ramp_SetValue(&ext->throttle, ext->ramp_ticks_down / 2, target);
}
