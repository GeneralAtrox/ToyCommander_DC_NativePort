#include "game.h"

/* Clears a new engine state (sound handle and fx timer) and returns the slot after it. */
UnitEngineState *UnitSlots_InitEngine(UnitEngineState *engine)
{
    engine->sound = 0;
    engine->next_fx_time = 0;
    return engine + 1;
}
