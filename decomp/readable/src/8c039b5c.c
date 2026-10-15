#include "game.h"

/* Fires the unit's tracer guns. A gun fires when the unit's shot count, modulo the gun's divisor, equals the
 * gun's match value. Each call counts one shot in the unit's slot data. */
void Unit_FireGuns(Entity *unit, const WeaponSlot *slot)
{
    UnitExt *ext = ENTITY_UNIT(unit);
    UnitDef *def = ext->def;
    UnitSlots *slots = ext->slots_info;
    const u8 *guns;
    s32 gun_count;
    s32 i;

    if (slots == NULL || def->gun_count == 0) {
        return;
    }

    gun_count = def->gun_count;
    guns = (const u8 *)def->guns;
    for (i = 0; i < gun_count; i++) {
        /* UnitGun is 12 bytes: point (0x00), divisor (0x04), match (0x08). */
        const u8 *gun = guns + i * 12;
        s32 divisor = *(const s32 *)(gun + 0x04);
        u32 phase;

        phase = (u32)Shc_ModS32(divisor, slots->gun_calls);
        if (phase == *(const u32 *)(gun + 0x08)) {
            Tracer_Spawn(unit, *(const s32 *)gun, slot);
        }
    }

    slots->gun_calls += 1;
}
