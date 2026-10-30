#include "game.h"

/* Turn speed of a wheel of this radius when the body moves at this speed (motion is its magnitude). */
static s32 WheelSpeed(f32 radius, f32 motion)
{
    return (s32)sh4_ftrc(motion / (radius * 3.1415925f) * 10430.378f);
}

/* An unsigned 32-bit value as a float. */
static f32 U32ToF32(u32 value)
{
    f32 result = (f32)(s32)value;

    if ((s32)value < 0) {
        result = result + 4294967296.0f;
    }
    return result;
}

/* Turns a unit's rolling wheels. A driven wheel turns with the body's forward motion, a quarter turn ahead of its
 * angle in the direction of travel. A free wheel keeps the speed it began coasting with and slows to a stop over
 * WHEEL_COAST_TICKS. Each wheel's angle is written to its joint pose. */
void Unit_SpinWheels(Entity *e)
{
    UnitExt *unit = e->ext.unit;
    UnitDef *def = unit->def;
    /* r5..r7 are not used here, but the callers read them after this returns: they keep their entry values
     * unless a call below leaves them changed */
    u32 carried_r5 = sh4_r(5);
    u32 carried_r6 = sh4_r(6);
    u32 carried_r7 = sh4_r(7);

    if (def != NULL && def->wheel_count != 0) {
        RigidBody *body = e->body;
        UnitSlots *slots = unit->slots_info;
        WheelSpin *spins;
        const UnitWheelDef *wheel_defs;
        JointPose *poses;
        s32 wheel_count;
        s32 turn = ANGLE_QUARTER_TURN;
        u32 driven_mask;
        u32 mask = 1u;
        s32 i;
        f32 forward;
        f32 motion;
        f32 abs_motion;

        forward = Vec3_DotXyz(&body->dyn.velocity, body->xform.rot.row[0].z, body->xform.rot.row[1].z,
                              body->xform.rot.row[2].z);
        motion = forward * 100.0f;
        abs_motion = motion;
        if (0.0f > motion) {
            turn = -ANGLE_QUARTER_TURN;
            abs_motion = -motion;
        }

        spins = slots->wheels;
        wheel_defs = def->wheels;
        poses = Entity_GetJointPoses(e);
        driven_mask = UNIT_WHEEL_DRIVE_MASK(unit);
        wheel_count = def->wheel_count;

        for (i = 0; i < wheel_count; i++, mask <<= 1) {
            const UnitWheelDef *wheel_def = &wheel_defs[i];
            WheelSpin *spin = &spins[i];
            f32 remaining;
            u32 now;
            u32 step;
            s32 speed;
            u32 target;

            /* joint -1 is a wheel with no joint; a wheel must have a positive radius to spin */
            if (wheel_def->joint == -1 || !(wheel_def->radius > 0.0f)) {
                continue;
            }

            sh4_set_r(5, carried_r5);
            sh4_set_r(6, carried_r6);
            sh4_set_r(7, carried_r7);
            step = AimNode_Step((AimNode *)spin);
            carried_r7 = sh4_r(7);
            poses[wheel_def->joint + 1].rot_x = (s16)step;

            if ((driven_mask & mask) == 0u) {
                if (spin->coast_start == 0u) {
                    spin->coast_start = g_gameTime;
                    spin->coast_speed = WheelSpeed(wheel_def->radius, abs_motion);
                }

                now = g_gameTime;
                if (now > spin->coast_start + WHEEL_COAST_TICKS) {
                    speed = 0;
                    target = spin->angle;
                } else {
                    sh4_set_r(7, carried_r7);
                    remaining = 1.0f - U32ToF32(Shc_DivU32(WHEEL_COAST_TICKS, now - spin->coast_start));
                    carried_r7 = sh4_r(7);
                    speed = (s32)sh4_ftrc((f32)spin->coast_speed * remaining);
                    target = spin->angle + (u32)turn;
                }
            } else {
                spin->coast_start = 0u;
                speed = WheelSpeed(wheel_def->radius, abs_motion);
                target = spin->angle + (u32)turn;
            }

            sh4_set_r(5, (u32)speed);
            sh4_set_r(6, target);
            sh4_set_r(7, carried_r7);
            AimNode_SetTarget((AimNode *)spin, speed, target);
            carried_r5 = (u32)speed;
            carried_r6 = target;
            carried_r7 = sh4_r(7);
        }
    }

    sh4_set_r(5, carried_r5);
    sh4_set_r(6, carried_r6);
    sh4_set_r(7, carried_r7);
}
