#include "game.h"

/* Clears every beam slot of a unit: each beam's running effect is set to NULL (not running). */
void Unit_ClearBeams(Entity *unit)
{
    UnitExt *ext;
    UnitDef *def;
    UnitSlots *slots;
    struct FxEmitter **beams;
    s32 beam_count;
    s32 i;

    ext = unit->ext.unit;
    def = ext->def;
    if (def == NULL) {
        return;
    }
    beam_count = def->beam_count;
    if (beam_count == 0) {
        return;
    }
    slots = ext->slots_info;
    beams = slots->beams;
    for (i = 0; i < beam_count; i++) {
        beams[i] = NULL;
    }
}
