#include "game.h"

/* Starts the effect's emitters at a locator: the locator's transform is the emitters' origin. */
void Locator_SpawnEffect(s32 locator_id, s32 effect)
{
    const EffectDef *def;
    Transform *origin;

    if (locator_id == 0 || effect == 0) {
        return;
    }

    def = World_GetEffectDef(effect);
    if (def == NULL) {
        return;
    }

    origin = World_GetLocator(locator_id);
    Effect_Spawn(def, 0, origin, NULL, 0xffffffffu, 0, NULL);
}
