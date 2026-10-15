#include "game.h"

/* Resets every world pool and the systems that sit beside them. */
void World_ResetPools(void)
{
    SlotPool_Reset();
    SpriteSys_Reset();
    World_ResetPoolA();
    World_ResetObjects();
    World_ResetPoolC();
    World_ResetEvents();
}
