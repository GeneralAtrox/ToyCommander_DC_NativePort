#include "game.h"

/* fabs: clears the sign bit, like the SH-4 fabs instruction. */
static f32 Rotor_Abs(f32 x)
{
    union {
        f32 f;
        u32 u;
    } v;

    v.f = x;
    v.u &= 0x7fffffffu;
    return v.f;
}

/* Turn speed of the rotors: a controlled unit's rotors speed up with its throttle, others turn at a fixed speed. */
static s32 Rotor_Speed(Entity *e, UnitExt *unit)
{
    f32 from;
    f32 elapsed;

    if (unit->meter_shown <= 0) {
        return SPIN_SPEED_UNCONTROLLED;
    }

    if (e->desc->kind == UNIT_KIND_K11) {
        from = 40000.0f;
    } else {
        from = 100000.0f;
    }
    elapsed = Rotor_Abs(unit->throttle.value);
    return sh4_ftrc(Math_LerpProgress(from, 200000.0f, 1.0f, elapsed));
}

/* One rotor axis: the node steps, the joint takes the angle it reached, and the node is aimed a quarter turn on. */
static void Rotor_SpinAxis(s16 *angle, AimNode *node, s32 speed)
{
    *angle = (s16)(u16)AimNode_Step(node);
    AimNode_SetTarget(node, speed, (u32)node->current + ANGLE_QUARTER_TURN);
}

/* Spins the rotors of a unit. Each axis's joint pose is at 1 + joint index in the pose array. */
void Unit_SpinRotors(Entity *e)
{
    UnitExt *unit = e->ext.unit;
    UnitRigDef *def = (UnitRigDef *)unit->def;
    UnitRig *rig = (UnitRig *)unit->slots_info;
    JointPose *poses;
    s32 speed;
    s32 k;

    if (rig == NULL) {
        return;
    }

    poses = Entity_GetJointPoses(e);
    speed = Rotor_Speed(e, unit);

    for (k = 0; k < def->spin_x_count; k++) {
        Rotor_SpinAxis(&poses[1 + def->spin_x[k]].rot_x, &rig->spin_x[k], speed);
    }
    for (k = 0; k < def->spin_y_count; k++) {
        Rotor_SpinAxis(&poses[1 + def->spin_y[k]].rot_y, &rig->spin_y[k], speed);
    }
    for (k = 0; k < def->spin_z_count; k++) {
        Rotor_SpinAxis(&poses[1 + def->spin_z[k]].rot_z, &rig->spin_z[k], speed);
    }
}
