#include "game.h"

/* Lays out a unit's slot block (UnitSlots) at mem, from the unit's UnitDef. Each list the def describes gets an
 * array carved from the memory after the block, and the slot block records where it is. Returns the first free
 * address after the arrays. */
u8 *Unit_InitSlots(UnitExt *unit, u8 *mem)
{
    UnitDef **unit_defs;
    UnitDef *def;
    UnitSlots *slots;
    u8 *free_mem;
    s32 def_id;

    def_id = UNIT_DEF_ID(unit);
    if (def_id == 0) {
        return mem;
    }

    unit_defs = WORLD_UNIT_DEFS(g_world);
    def = unit_defs[def_id - 1];
    unit->def = def;
    slots = (UnitSlots *)mem;
    unit->slots_info = slots;
    free_mem = mem + 0x40;

    if (def->steer_count == 0) {
        slots->steer = NULL;
    } else {
        slots->steer = (AimNode *)free_mem;
        free_mem = (u8 *)UnitSlots_InitSteer(slots->steer, def->steer_count);
    }

    if (def->wheel_count == 0) {
        slots->wheels = NULL;
    } else {
        slots->wheels = (WheelSpin *)free_mem;
        free_mem = (u8 *)UnitSlots_InitWheels(slots->wheels, def->wheel_count);
    }

    if (def->spin_x_count == 0) {
        slots->spin_x = NULL;
    } else {
        slots->spin_x = (AimNode *)free_mem;
        free_mem = (u8 *)UnitSlots_InitSpin(slots->spin_x, def->spin_x_count);
    }

    if (def->spin_y_count == 0) {
        slots->spin_y = NULL;
    } else {
        slots->spin_y = (AimNode *)free_mem;
        free_mem = (u8 *)UnitSlots_InitSpin(slots->spin_y, def->spin_y_count);
    }

    if (def->spin_z_count == 0) {
        slots->spin_z = NULL;
    } else {
        slots->spin_z = (AimNode *)free_mem;
        free_mem = (u8 *)UnitSlots_InitSpin(slots->spin_z, def->spin_z_count);
    }

    if (def->beam_count == 0) {
        slots->beams = NULL;
    } else {
        slots->beams = (FxEmitter **)free_mem;
        free_mem = (u8 *)UnitSlots_InitBeams(slots->beams, def->beam_count);
    }

    slots->gun_calls = 0;
    slots->launcher_calls = 0;

    if (def->gun_pitch_count == 0) {
        slots->gun_pitch = NULL;
    } else {
        slots->gun_pitch = (AimNode *)free_mem;
        free_mem = (u8 *)UnitSlots_InitGunPitch(slots->gun_pitch, def->gun_pitch_count);
    }

    slots->unknown_1c = 0;
    slots->selected = -1;

    if ((def->flags & UNIT_DEF_UNARMED) == 0) {
        slots->items = NULL;
    } else {
        slots->items = (Entity **)free_mem;
        free_mem = (u8 *)UnitSlots_InitItems(slots->items, def->slot_icons);
    }

    /* Word 0x2c: a cleared word, or a zeroed word carved from free memory. */
    if ((def->flags & UNIT_DEF_SLOT_2C) == 0) {
        *(u32 *)((u8 *)slots + 0x2c) = 0;
    } else {
        *(u32 *)((u8 *)slots + 0x2c) = (u32)(uintptr_t)free_mem;
        *(u32 *)free_mem = 0;
        free_mem += 4;
    }

    if ((def->flags & UNIT_DEF_ENGINE_FX) == 0) {
        slots->engine = NULL;
    } else {
        slots->engine = (UnitEngineState *)free_mem;
        free_mem = (u8 *)UnitSlots_InitEngine(slots->engine);
    }

    if ((def->flags & UNIT_DEF_TREADS) == 0) {
        slots->tread_uv = NULL;
    } else {
        slots->tread_uv = (f32 *)free_mem;
        free_mem = (u8 *)UnitSlots_InitTreadUv(slots->tread_uv);
    }

    /* Word 0x30: a cleared word, or a zeroed word carved from free memory. */
    if ((def->flags & UNIT_DEF_SLOT_30) == 0) {
        *(u32 *)((u8 *)slots + 0x30) = 0;
    } else {
        *(u32 *)((u8 *)slots + 0x30) = (u32)(uintptr_t)free_mem;
        *(u32 *)free_mem = 0;
        free_mem += 4;
    }

    return free_mem;
}
