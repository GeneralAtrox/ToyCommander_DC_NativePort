#include "game.h"

/* Explodes at the position of a locator. Locator 0 and radius values that are not above zero (NaN included) do nothing. */
void Locator_Explode(s32 locator_id, s32 damage, f32 radius, f32 force)
{
    Transform *locator;

    if (locator_id == 0) {
        return;
    }
    if (!(radius > 0.0f)) {
        return;
    }
    locator = World_GetLocator(locator_id);
    Explosion_Apply((Entity *)0, &locator->pos, damage, radius, force);
}
