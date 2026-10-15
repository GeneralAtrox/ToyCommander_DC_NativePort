#include "game.h"

/* Copies the first two tread values of the unit's slots to g_unitDefValues, when the unit's definition asks for it
 * (UNIT_DEF_COPY_VALUES). */
void Unit_CopyDefValues(Entity *unit)
{
    UnitExt *unitExt = unit->ext.unit;
    UnitDef *def = unitExt->def;
    UnitSlots *slots;
    f32 *treadUv;

    if (def == NULL) {
        return;
    }
    if ((def->flags & UNIT_DEF_COPY_VALUES) == 0) {
        return;
    }

    slots = unitExt->slots_info;
    treadUv = slots->tread_uv;
    g_unitDefValues[0] = treadUv[0];
    g_unitDefValues[1] = treadUv[1];
}
