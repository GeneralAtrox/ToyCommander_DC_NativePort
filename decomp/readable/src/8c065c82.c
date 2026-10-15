#include "game.h"

/* Tears down the sprite pools; nothing else is done here. */
void SpriteSys_Shutdown(void)
{
    SpritePools_Destroy();
}
