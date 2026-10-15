#include "game.h"

/* Starts a unit's motor sound when it has a motor-sound slot and none is playing; the voice handle goes in the slot. */
void Unit_StartMotorSound(Entity *e, f32 intensity)
{
    UnitExt *unit;
    UnitDef *def;
    UnitSlots *slots;
    s32 *handle;
    const SoundDef *sound;
    RigidBody *body;

    unit = e->ext.unit;
    def = unit->def;
    if (def == NULL) {
        return;
    }
    if ((def->flags & UNIT_DEF_SLOT_2C) == 0) {
        return;
    }
    slots = unit->slots_info;
    handle = slots->motor_sound;
    if (*handle != 0) {
        return;
    }
    body = e->body;
    sound = World_GetSoundDef(*def->motor_sound);
    *handle = Sound_Play(sound, &body->xform.pos, Sound_PosVehicle, e, intensity, 0);
}
