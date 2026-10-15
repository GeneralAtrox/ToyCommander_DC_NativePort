#include "game.h"

/* Stops a unit's motor sound if the unit's definition has a motor sound (UnitDef flag 0x4, UNIT_DEF_SLOT_2C)
 * and it is playing; the sound handle is then cleared. */
void Unit_StopMotorSound(Entity *e)
{
    UnitExt *unit;
    UnitDef *def;
    s32 *motor_sound;

    unit = e->ext.unit;
    def = unit->def;
    if (def == NULL) {
        return;
    }
    if ((def->flags & 0x4u) == 0) {
        return;
    }
    motor_sound = unit->slots_info->motor_sound;
    if (*motor_sound <= 0) {
        return;
    }
    Sound_Stop(*motor_sound);
    *motor_sound = 0;
}
