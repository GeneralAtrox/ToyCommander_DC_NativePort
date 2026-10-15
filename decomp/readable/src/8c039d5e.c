#include "game.h"

/* Stops a unit's engine sound, if it is playing, and clears its engine timer. Units without an engine
 * description (UNIT_DEF_ENGINE_FX) have no engine state to stop. */
void Unit_StopEngineSound(Entity *e)
{
    UnitExt *unit = ENTITY_UNIT(e);
    UnitDef *def = UNIT_DEF(unit);
    UnitEngineState *engine;

    if (def == NULL) {
        return;
    }
    if ((def->flags & UNIT_DEF_ENGINE_FX) == 0u) {
        return;
    }

    engine = UNIT_SLOTS(unit)->engine;
    if (engine->sound > 0) {
        Sound_Stop(engine->sound);
        engine->sound = 0;
    }
    engine->next_fx_time = 0u;
}
