#include "game.h"

/* Frees a sound callback's block; the aligned free handles the offset header. */
void Sound_FreeCallback(void *block)
{
    Mem_FreeAligned(block);
}
