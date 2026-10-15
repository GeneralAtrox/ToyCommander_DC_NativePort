#include "game.h"

/* Refills a unit's fuel to its maximum. A controlled unit gets the fuel meter animation, and the throttle limits
 * that an empty tank set are lifted. Returns 0 when there is nothing to refill. */
s32 Unit_RefillFuel(Entity *unit)
{
    UnitExt *ext;

    if ((unit->state_flags & ENTITY_STATE_HALTED) != 0) {
        return 0;
    }
    ext = ENTITY_UNIT(unit);
    if (ext->fuel >= ext->fuel_max) {
        return 0;
    }
    ext->fuel = ext->fuel_max;
    if (ext->meter_shown <= 0) {
        return 1;
    }
    if (ext->fuel <= 0) {
        return 1;
    }
    MeterAnim_Start(&ext->fuel_meter, 0, ext->fuel_max, ext->fuel_max);
    if ((unit->state_flags & ENTITY_STATE_FUEL_EMPTY) != 0) {
        Ramp_SetLimits(&ext->throttle, -RAMP_LIMIT, RAMP_LIMIT);
        unit->state_flags &= ~ENTITY_STATE_FUEL_EMPTY;
    }
    return 1;
}
