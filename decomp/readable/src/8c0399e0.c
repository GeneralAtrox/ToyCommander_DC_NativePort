#include "game.h"

/* Points the unit at its kind (UnitDef) and its slot block at mem. The block is 0x40 bytes; the arrays
 * the kind needs follow it, each carved from the cursor in this order. Returns the first free byte. */
u8 *Unit_InitSlots(UnitExt *unit, u8 *mem)
{
    UnitDef **defs;
    UnitDef *def;
    UnitSlots *slots;
    u8 *cursor;

    if (unit->def_id == 0) {
        return mem;
    }

    defs = g_world->unit_defs;
    def = defs[unit->def_id - 1];
    unit->def = def;
    slots = (UnitSlots *)mem;
    unit->slots_info = slots;
    cursor = mem + 0x40;

    if (def->steer_count == 0) {
        slots->steer = NULL;
    } else {
        slots->steer = (AimNode *)cursor;
        cursor = (u8 *)UnitSlots_InitSteer(slots->steer, def->steer_count);
    }

    if (def->wheel_count == 0) {
        slots->wheels = NULL;
    } else {
        slots->wheels = (WheelSpin *)cursor;
        cursor = (u8 *)UnitSlots_InitWheels(slots->wheels, def->wheel_count);
    }

    if (def->spin_x_count == 0) {
        slots->spin_x = NULL;
    } else {
        slots->spin_x = (AimNode *)cursor;
        cursor = (u8 *)UnitSlots_InitSpin(slots->spin_x, def->spin_x_count);
    }

    if (def->spin_y_count == 0) {
        slots->spin_y = NULL;
    } else {
        slots->spin_y = (AimNode *)cursor;
        cursor = (u8 *)UnitSlots_InitSpin(slots->spin_y, def->spin_y_count);
    }

    if (def->spin_z_count == 0) {
        slots->spin_z = NULL;
    } else {
        slots->spin_z = (AimNode *)cursor;
        cursor = (u8 *)UnitSlots_InitSpin(slots->spin_z, def->spin_z_count);
    }

    if (def->beam_count == 0) {
        slots->beams = NULL;
    } else {
        slots->beams = (FxEmitter **)cursor;
        cursor = (u8 *)UnitSlots_InitBeams(slots->beams, def->beam_count);
    }

    slots->gun_calls = 0;
    slots->launcher_calls = 0;

    if (def->gun_pitch_count == 0) {
        slots->gun_pitch = NULL;
    } else {
        slots->gun_pitch = (AimNode *)cursor;
        cursor = (u8 *)UnitSlots_InitGunPitch(slots->gun_pitch, def->gun_pitch_count);
    }

    slots->unknown_1c = 0;
    slots->selected = -1;

    if ((def->flags & UNIT_DEF_UNARMED) == 0) {
        slots->items = NULL;
    } else {
        slots->items = (Entity **)cursor;
        cursor = (u8 *)UnitSlots_InitItems(slots->items, def->slot_icons);
    }

    if ((def->flags & UNIT_DEF_HAS_MOTOR_SOUND) == 0) {
        slots->motor_sound = NULL;
    } else {
        slots->motor_sound = (s32 *)cursor;
        *slots->motor_sound = 0;
        cursor += sizeof(s32);
    }

    if ((def->flags & UNIT_DEF_ENGINE_FX) == 0) {
        slots->engine = NULL;
    } else {
        slots->engine = (UnitEngineState *)cursor;
        cursor = (u8 *)UnitSlots_InitEngine(slots->engine);
    }

    if ((def->flags & UNIT_DEF_TREADS) == 0) {
        slots->tread_uv = NULL;
    } else {
        slots->tread_uv = (f32 *)cursor;
        cursor = (u8 *)UnitSlots_InitTreadUv(slots->tread_uv);
    }

    if ((def->flags & UNIT_DEF_HAS_TURN_SOUND) == 0) {
        slots->turn_sound = NULL;
    } else {
        slots->turn_sound = (s32 *)cursor;
        *slots->turn_sound = 0;
        cursor += sizeof(s32);
    }

    return cursor;
}
