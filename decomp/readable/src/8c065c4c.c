#include "game.h"

/* Resets the sprite state, then creates the sprite pools with the given counts. Returns the pool creation result. */
s32 SpriteSys_Init(s32 count_a, s32 count_b)
{
    SpriteSys_ClearState();
    return SpritePools_Create(count_a, count_b);
}
