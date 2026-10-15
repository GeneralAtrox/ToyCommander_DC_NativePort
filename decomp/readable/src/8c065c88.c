#include "game.h"

/* Resets the sprite subsystem by delegating to the sprite pool reset. */
void SpriteSys_Reset(void)
{
    SpritePools_Reset();
}
