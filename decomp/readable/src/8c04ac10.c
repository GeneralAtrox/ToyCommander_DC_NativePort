#include "game.h"

/* Sound server callback: releases all sound channels. */
void Sound_ServerCallback(void)
{
    SoundChan_FreeAll();
}
